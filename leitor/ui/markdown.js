// Do texto do .md para os elementos da página. renderMarkdown(texto, pasta) -> DocumentFragment, um filho por bloco,
// cada um com `_line` (a linha do arquivo onde começa: é por ela que o lugar da leitura é guardado).
//
// O .md pode vir de qualquer um: tudo passa pelo DOMPurify. Cores e estilos escritos no arquivo saem (um fundo branco
// não entra na página), e todo id ganha "d-" para nunca ser confundido com um da interface.

const ALERTS = { note: 'Nota', tip: 'Dica', important: 'Importante', warning: 'Aviso', caution: 'Cuidado' };

const slugger = () => {
  const seen = new Map();
  return text => {
    const base = text.trim().toLowerCase().replace(/[^\p{L}\p{M}\p{N}\p{Pc}\- ]/gu, '').replace(/ /g, '-') || 'secao';
    const n = seen.get(base) ?? 0;
    seen.set(base, n + 1);
    return n ? `${base}-${n}` : base;
  };
};

const md = markdownit({
  html: true, linkify: true, typographer: false,
  highlight(code, lang) {
    // Blocos enormes ficam sem cor: colorir 1 MB prende a página.
    if (!lang || code.length > 200000 || !hljs.getLanguage(lang)) return '';
    try { return hljs.highlight(code, { language: lang, ignoreIllegals: true }).value; } catch { return ''; }
  },
});
md.linkify.set({ fuzzyLink: false, fuzzyEmail: false });  // "PLANO.md" num texto não é um site da Moldávia.

// Tarefas ([ ] e [x]) e avisos do GitHub (> [!NOTE]).
md.core.ruler.after('inline', 'lv', state => {
  const t = state.tokens;
  for (let i = 0; i < t.length; i++) {
    if (t[i].type !== 'inline') continue;
    const first = t[i].children[0];
    if (!first || first.type !== 'text') continue;
    if (i > 1 && t[i - 2].type === 'list_item_open') {
      const m = /^\[([ xX])\](?=\s|$)\s?/.exec(first.content);
      if (m) {
        first.content = first.content.slice(m[0].length);
        const box = new state.Token('lv_task', '', 0);
        box.meta = m[1] !== ' ';
        t[i].children.unshift(box);
        t[i - 2].attrJoin('class', 'task-item');
      }
    }
    if (i > 1 && t[i - 2].type === 'blockquote_open') {
      const m = /^\[!(note|tip|important|warning|caution)\]\s*$/i.exec(first.content);
      const next = t[i].children[1];
      if (m && (!next || next.type === 'softbreak' || next.type === 'hardbreak')) {
        const kind = m[1].toLowerCase();
        t[i - 2].attrJoin('class', `alert alert-${kind}`);
        const title = new state.Token('html_block', '', 0);
        title.content = `<p class="alert-title">${ALERTS[kind]}</p>`;
        t[i].children.splice(0, next ? 2 : 1);
        t.splice(i - 1, 0, title);
        i++;
      }
    }
  }
});
md.renderer.rules.lv_task = (t, i) =>
  `<span class="task${t[i].meta ? ' task-on' : ''}" role="img" aria-label="${t[i].meta ? 'feito' : 'por fazer'}">${t[i].meta ? '\uE73A' : '\uE739'}</span>`;

// Notas de rodapé: [^1] no texto e "[^1]: ..." numa linha.
md.block.ruler.before('reference', 'lv_fn', (state, start, end, silent) => {
  const from = state.bMarks[start] + state.tShift[start], text = state.src.slice(from, state.eMarks[start]);
  const m = /^\[\^([^\]\s]+)\]:[ \t]*/.exec(text);
  if (!m || state.sCount[start] - state.blkIndent >= 4) return false;
  if (silent) return true;
  const lines = [text.slice(m[0].length)];
  let next = start + 1;
  // As linhas seguintes com recuo, ou coladas nesta, continuam a nota.
  while (next < end) {
    const line = state.src.slice(state.bMarks[next] + state.tShift[next], state.eMarks[next]);
    if (!line.trim() || /^\[\^[^\]\s]+\]:/.test(line)) break;
    lines.push(line);
    next++;
  }
  (state.env.notes ??= new Map()).set(':' + m[1], lines.join('\n'));
  state.line = next;
  return true;
}, { alt: ['paragraph'] });
md.inline.ruler.before('link', 'lv_fnref', (state, silent) => {
  if (state.src[state.pos] !== '[' || state.src[state.pos + 1] !== '^') return false;
  const m = /^\[\^([^\]\s]+)\]/.exec(state.src.slice(state.pos, state.pos + 80));
  if (!m || !state.env.notes?.has(':' + m[1])) return false;
  if (!silent) {
    const used = state.env.used ??= [];
    let n = used.indexOf(m[1]);
    const again = n >= 0;
    if (!again) n = used.push(m[1]) - 1;
    const token = state.push('html_inline', '', 0);
    token.content = `<sup><a href="#fn-${n + 1}"${again ? '' : ` id="fnref-${n + 1}"`}>${n + 1}</a></sup>`;
  }
  state.pos += m[0].length;
  return true;
});

// O alinhamento das colunas vem como style; vira align (o style sai na limpeza).
for (const cell of ['th_open', 'td_open']) {
  md.renderer.rules[cell] = (t, i, o, e, self) => {
    const at = t[i].attrIndex('style');
    if (at >= 0) t[i].attrs[at] = ['align', t[i].attrs[at][1].replace('text-align:', '')];
    return self.renderToken(t, i, o);
  };
}
// A linha de cada bloco de fora, nos elementos.
md.core.ruler.push('lv_lines', state => {
  for (const t of state.tokens) if (t.level === 0 && t.map && t.nesting >= 0) t.attrSet('data-line', String(t.map[0]));
});
const fence = md.renderer.rules.fence, codeBlock = md.renderer.rules.code_block;
const withLine = rule => (t, i, o, e, self) => {
  const line = t[i].attrGet('data-line');
  if (line !== null) t[i].attrs = t[i].attrs.filter(a => a[0] !== 'data-line');
  const html = rule(t, i, o, e, self);
  return line === null ? html : html.replace('<pre', `<pre data-line="${line}"`);
};
md.renderer.rules.fence = withLine(fence);
md.renderer.rules.code_block = withLine(codeBlock);

const CLEAN = {
  RETURN_DOM_FRAGMENT: true, USE_PROFILES: { html: true },
  FORBID_TAGS: ['style', 'form', 'input', 'button', 'textarea', 'select', 'option', 'dialog', 'audio', 'video', 'font', 'marquee'],
  FORBID_ATTR: ['style', 'bgcolor', 'background', 'color', 'srcset', 'sizes', 'autofocus', 'tabindex', 'contenteditable', 'popover',
    'popovertarget', 'accesskey', 'draggable', 'name', 'target'],
};
DOMPurify.addHook('afterSanitizeAttributes', el => {
  if (el.id) el.id = 'd-' + el.id;
  if (el.hasAttribute?.('class')) {
    const keep = [...el.classList].filter(c => /^(hljs-|language-|alert|task|title_|function_|class_|inherited__)/.test(c));
    if (keep.length) el.className = keep.join(' '); else el.removeAttribute('class');
  }
});

const isAbsolute = p => /^[a-z]:[\\/]/i.test(p) || /^[\\/]{2}/.test(p);
const decode = s => { try { return decodeURIComponent(s); } catch { return s; } };
// Um caminho escrito no .md, a partir da pasta dele. null: não é um arquivo daqui.
function resolvePath(dir, href) {
  let p = href;
  if (/^file:/i.test(p)) p = p.replace(/^file:\/*/i, '');
  else if (/^[a-z][a-z0-9+.-]+:/i.test(p)) return null;
  p = decode(p.replace(/[?#].*$/, '')).replace(/\//g, '\\');
  if (!p) return null;
  if (/^\\[a-z]:\\/i.test(p)) p = p.slice(1);
  if (isAbsolute(p)) return p;
  const drive = /^([a-z]:|\\\\[^\\]+\\[^\\]+)/i.exec(dir)?.[0] ?? '';
  const parts = p[0] === '\\' ? [] : dir.slice(drive.length).split('\\').filter(Boolean);
  for (const s of p.split('\\')) {
    if (s === '..') parts.pop();
    else if (s && s !== '.') parts.push(s);
  }
  return drive + '\\' + parts.join('\\');
}
const imageUrl = path => 'https://doc.example/' + path.split('\\').map(encodeURIComponent).join('/').replace(/^([a-z])%3A/i, '$1:');

function renderMarkdown(text, dir) {
  const env = {};
  let front = null, skip = 0;
  const m = /^---[ \t]*\r?\n([\s\S]*?)\r?\n(?:---|\.\.\.)[ \t]*(?:\r?\n|$)/.exec(text);
  if (m && /^[\w-]+[ \t]*:/m.test(m[1])) {  // Um cabeçalho de verdade, não uma linha horizontal.
    front = m[1];
    skip = m[0].split('\n').length - 1;
    text = text.slice(m[0].length);
  }
  let html = md.render(text, env);
  // Uma nota pode citar outra: a lista cresce enquanto anda.
  if (env.used) {
    let items = '';
    for (let i = 0; i < env.used.length; i++)
      items += `<li id="fn-${i + 1}">${md.renderInline(env.notes.get(':' + env.used[i]), env)} <a href="#fnref-${i + 1}" aria-label="Voltar ao texto">↩</a></li>`;
    html += `<section class="task-notes"><ol>${items}</ol></section>`;
  }
  const out = DOMPurify.sanitize(html, CLEAN);

  // Texto solto entre blocos (HTML escrito no arquivo) também precisa de um elemento para ficar na coluna.
  for (const n of [...out.childNodes]) {
    if (n.nodeType === 3 && !n.data.trim()) n.remove();
    else if (n.nodeType === 3 || (n.nodeType === 1 && /^(A|IMG|SPAN|B|I|EM|STRONG|CODE|SUP|SUB|KBD|BR|PICTURE)$/.test(n.tagName))) {
      const prev = n.previousSibling;
      if (prev?._loose) prev.append(n);
      else {
        const p = document.createElement('p');
        p._loose = true;
        n.replaceWith(p);
        p.append(n);
      }
    } else if (n.nodeType !== 1) n.remove();
  }
  out.querySelector('.task-notes')?.setAttribute('class', 'fn');
  const slug = slugger();
  for (const h of out.querySelectorAll('h1,h2,h3,h4,h5,h6')) if (!h.id) h.id = 'd-' + slug(h.textContent);
  for (const t of out.querySelectorAll('table')) {
    const box = document.createElement('div');
    box.className = 'table';
    if (t.dataset.line) box.dataset.line = t.dataset.line;
    delete t.dataset.line;
    t.replaceWith(box);
    box.append(t);
  }
  for (const img of out.querySelectorAll('img')) {
    const src = img.getAttribute('src') ?? '';
    if (!/^(https:|data:image\/)/i.test(src)) {
      const path = /^http:/i.test(src) ? null : resolvePath(dir, src);
      if (path) img.src = imageUrl(path);
      else if (/^http:/i.test(src)) img.src = src.replace(/^http:/i, 'https:');
      else img.removeAttribute('src');
    }
    img.decoding = 'async';
  }
  for (const s of out.querySelectorAll('picture > source')) s.remove();
  let last = 0;
  for (const el of out.children) {
    el._line = last = el.dataset.line ? +el.dataset.line + skip : last;
    delete el.dataset.line;
  }
  for (const el of out.querySelectorAll('[data-line]')) el.removeAttribute('data-line');
  if (front !== null) {
    const box = document.createElement('details'), title = document.createElement('summary'), pre = document.createElement('pre');
    box.className = 'fm';
    box._line = 0;
    title.textContent = 'Dados do arquivo';
    const code = pre.appendChild(document.createElement('code'));
    code.innerHTML = hljs.highlight(front, { language: 'yaml', ignoreIllegals: true }).value;
    box.append(title, pre);
    out.prepend(box);
  }
  return out;
}
