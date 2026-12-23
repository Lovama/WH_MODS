// Leitor (lv): a interface. O lado do Windows (arquivo, pasta, janela, vidro) está em lv-leitor.cpp.
'use strict';

const $ = id => document.getElementById(id);
// Guardados antes de qualquer documento entrar na página.
const ui = Object.fromEntries(['bar', 'where', 'files', 'root', 'filter', 'list', 'doc', 'outline', 'toc', 'find', 'q', 'count', 'look',
  'toasts', 'b-files', 'b-back', 'b-open', 'b-find', 'b-look', 'b-outline', 'b-up', 'f-prev', 'f-next', 'f-close'].map(id => [id, $(id)]));
const root = document.documentElement;
const host = window.chrome?.webview;
const send = (cmd, arg = '') => host?.postMessage(cmd + '\n' + arg);
const el = (tag, props = {}, ...kids) => {
  const e = Object.assign(document.createElement(tag), props);
  e.append(...kids);
  return e;
};
const attr = (e, attrs) => { for (const k in attrs) e.setAttribute(k, attrs[k]); return e; };

window.addEventListener('error', e => send('erro', `${e.message} (${(e.filename ?? '').split('/').pop()}:${e.lineno})`));
window.addEventListener('unhandledrejection', e => send('erro', String(e.reason)));

let cfg = structuredClone(DEFAULTS);
let file = null;       // { path, dir, name, text }
let folder = { root: '', files: [], cut: false };
let heads = [];        // Os títulos do documento, para o índice.
const back = [], forward = [];
let pushed = null;     // Onde a última abertura guardou o lugar de antes: se ela falhar, ele sai de lá.

// ---------------------------------------------------------------- lugar da leitura (por arquivo, no localStorage)

const store = {
  get(k, d) { try { return JSON.parse(localStorage.getItem(k)) ?? d; } catch { return d; } },
  set(k, v) { try { localStorage.setItem(k, JSON.stringify(v)); } catch { /* cheio: só não lembra */ } },
};
const top0 = () => ui.bar.offsetHeight + 16;

// O bloco no alto da tela e quanto dele já passou, em px e em fração.
function anchor() {
  if (scrollY <= 0) return null;
  const kids = ui.doc.children, y = top0();
  let a = 0, b = kids.length - 1;
  while (a < b) {  // O último bloco que começa acima da linha de leitura.
    const m = (a + b + 1) >> 1;
    if (kids[m].getBoundingClientRect().top <= y) a = m; else b = m - 1;
  }
  const e = kids[a];
  if (!e) return null;
  const r = e.getBoundingClientRect();
  return { e, line: e._line ?? 0, px: y - r.top, part: r.height ? (y - r.top) / r.height : 0 };
}
function goTo(a, usePx) {
  if (!a) return scrollTo(0, 0);
  let e = a.e?.isConnected ? a.e : null;
  if (!e) for (const k of ui.doc.children) if ((k._line ?? 0) <= a.line) e = k; else break;
  if (!e) return;
  const r = e.getBoundingClientRect();
  scrollTo(0, scrollY + r.top - top0() + (usePx ? a.px : a.part * r.height));
}
function remember() {
  if (!file) return;
  const places = store.get('places', {}), a = anchor(), key = file.path.toLowerCase();
  delete places[key];
  if (a) places[key] = [a.line, +a.part.toFixed(4)];
  const keys = Object.keys(places);
  for (const k of keys.slice(0, Math.max(0, keys.length - 400))) delete places[k];
  store.set('places', places);
}
// Mudar letra, largura ou painéis não pode tirar a frase da frente dos olhos.
function keepPlace(change) {
  const a = file ? anchor() : null;
  change();
  if (a) goTo(a, false);
}

// ---------------------------------------------------------------- o documento

const isEnd = () => scrollY > 0 && innerHeight + scrollY >= root.scrollHeight - 4;

function showFile(m) {
  const reload = m.reload && file?.path === m.path;
  if (reload && file.text === m.text) return;
  const wasEnd = reload && isEnd(), a = reload ? anchor() : null;
  const at = m.path.lastIndexOf('\\'), dir = m.path.slice(0, at), name = m.path.slice(at + 1);
  const fresh = renderMarkdown(m.text, dir);
  if (!fresh.firstElementChild) fresh.append(el('p', { className: 'note', textContent: 'Este arquivo está vazio.' }));
  ui.doc.classList.remove('empty');
  if (reload) {
    // Só os blocos que mudaram saem da página: a seleção e as imagens do resto ficam como estão.
    const old = [...ui.doc.children], now = [...fresh.children];
    let head = 0, tail = 0;
    while (head < old.length && head < now.length && same(old[head], now[head])) head++;
    while (tail < old.length - head && tail < now.length - head && same(old[old.length - 1 - tail], now[now.length - 1 - tail])) tail++;
    for (let i = 0; i < head; i++) old[i]._line = now[i]._line;
    for (let i = 1; i <= tail; i++) old[old.length - i]._line = now[now.length - i]._line;
    const before = old[old.length - tail] ?? null;
    for (const e of old.slice(head, old.length - tail)) e.remove();
    for (const e of now.slice(head, now.length - tail)) ui.doc.insertBefore(e, before);
  } else {
    if (file) remember();
    ui.doc.replaceChildren(fresh);
  }
  const jump = m.path === pendingJump?.path ? pendingJump : null;
  pendingJump = pushed = null;
  file = { path: m.path, dir, name, text: m.text };
  document.title = name;
  ui.where.replaceChildren(dir + '\\', el('b', { textContent: name }));
  ui.where.title = m.path;
  folded = null;
  buildToc();
  if (reload) {
    if (wasEnd) scrollTo(0, root.scrollHeight);  // Lendo o fim enquanto o Claude escreve: acompanha.
    else goTo(a, true);
    if (!ui.find.hidden && ui.q.value) search(false);
  } else {
    closeFind();
    const p = store.get('places', {})[m.path.toLowerCase()];
    if (!jump?.hash || !goHash(jump.hash)) goTo(jump?.at ?? (p ? { line: p[0], part: p[1] } : null), false);
    const recent = store.get('recent', []).filter(r => r.toLowerCase() !== m.path.toLowerCase());
    store.set('recent', [m.path, ...recent].slice(0, 12));
    if (document.activeElement !== ui.filter) document.body.focus({ preventScroll: true });
  }
  ui['b-back'].hidden = !back.length;
  markFile();
  layout();
}
// Iguais por dentro, sem contar o que só a tela mudou (uma imagem clicada, um bloco aberto).
const same = (a, b) => a.isEqualNode(b);

let pendingJump = null;
function openPath(path, hash = '') {
  if (file && path.toLowerCase() === file.path.toLowerCase()) return void (hash && goHash(hash));
  if (file) { back.push({ path: file.path, at: anchor() }); forward.length = 0; pushed = back; }
  pendingJump = hash ? { path, hash } : null;
  send('open', path);
}
function travel(from, to) {
  const n = from.pop();
  if (!n) return;
  if (file) { to.push({ path: file.path, at: anchor() }); pushed = to; }
  pendingJump = { path: n.path, at: n.at && { ...n.at, e: null } };
  send('open', n.path);
}
function goHash(hash) {
  let id = hash.replace(/^#/, '');
  try { id = decodeURIComponent(id); } catch { /* fica como veio */ }
  const e = $('d-' + id) ?? $('d-' + id.toLowerCase());
  if (!e || !ui.doc.contains(e)) return false;
  for (let d = e.closest('details'); d; d = d.parentElement.closest('details')) d.open = true;
  scrollTo(0, scrollY + e.getBoundingClientRect().top - top0());
  return true;
}

function showEmpty() {
  file = null;
  heads = [];
  const recent = store.get('recent', []);
  const open = el('button', { className: 'button', textContent: 'Abrir arquivo', onclick: () => send('dialog') });
  ui.doc.classList.add('empty');
  ui.doc.replaceChildren(el('h1', { textContent: 'Leitor' }),
    el('p', { textContent: 'Abra um .md ou solte um em cima desta janela.' }), el('p', {}, open));
  if (recent.length) {
    ui.doc.append(el('div', {}, el('p', { textContent: 'Abertos há pouco' }), ...recent.map(p => {
      const at = p.lastIndexOf('\\');
      return el('button', { className: 'row', title: p, onclick: () => openPath(p) }, p.slice(at + 1), el('small', { textContent: p.slice(0, at) }));
    })));
  }
  ui.where.textContent = '';
  ui.toc.replaceChildren();
  layout();
}

ui.doc.addEventListener('click', e => {
  const link = e.target.closest('a[href]');
  if (link) {
    e.preventDefault();
    const href = link.getAttribute('href');
    if (href[0] === '#') {
      const from = { path: file.path, at: anchor() };
      if (goHash(href)) { back.push(from); forward.length = 0; ui['b-back'].hidden = false; }
    } else if (/^(https?|mailto):/i.test(href)) send('web', link.href);
    else if (file) {
      const path = resolvePath(file.dir, href);
      if (!path) toast('Não sei abrir este link: ' + href);
      else if (/\.(md|markdown|mdown|mkdn?|mdwn)$/i.test(path)) openPath(path, /#.+$/.exec(href)?.[0]);
      else send('reveal', path);
    }
  } else if (e.target.tagName === 'IMG') e.target.classList.toggle('full');  // Ver a imagem com o brilho original.
});
ui.doc.addEventListener('auxclick', e => {
  if (e.button !== 1) return;
  const href = e.target.closest('a[href]')?.getAttribute('href');
  if (!href) return;
  e.preventDefault();
  if (/^(https?|mailto):/i.test(href)) send('web', href);
  else {
    const path = file && href[0] !== '#' && resolvePath(file.dir, href);
    if (path && /\.(md|markdown|mdown|mkdn?|mdwn)$/i.test(path)) send('new', path);
  }
});

// ---------------------------------------------------------------- índice

function buildToc() {
  heads = [...ui.doc.querySelectorAll('h1,h2,h3,h4')];
  const min = Math.min(...heads.map(h => +h.tagName[1]), 6);
  ui.toc.replaceChildren(...heads.map((h, i) => {
    const b = el('button', { className: 'row', textContent: h.textContent, title: h.textContent });
    b.style.paddingLeft = 8 + (h.tagName[1] - min) * 12 + 'px';
    b.dataset.i = i;
    return b;
  }));
  if (!heads.length) ui.toc.append(el('div', { className: 'note', textContent: 'Este arquivo não tem títulos.' }));
  tocNow = -1;
  followToc();
}
ui.toc.addEventListener('click', e => {
  const b = e.target.closest('.row');
  if (!b) return;
  const h = heads[b.dataset.i];
  for (let d = h.closest('details'); d; d = d.parentElement.closest('details')) d.open = true;
  scrollTo(0, scrollY + h.getBoundingClientRect().top - top0());
  if (floating()) toggle('outline', false);
});
let tocNow = -1;
function followToc() {
  if (!cfg.outline || !heads.length) return;
  let a = -1, b = heads.length - 1;
  const y = top0() + 8;
  while (a < b) {
    const m = (a + b + 1) >> 1;
    if (heads[m].getBoundingClientRect().top <= y) a = m; else b = m - 1;
  }
  if (isEnd() && heads.at(-1).getBoundingClientRect().top < innerHeight) a = heads.length - 1;
  if (a === tocNow) return;
  ui.toc.children[tocNow]?.removeAttribute('aria-current');
  tocNow = a;
  const row = ui.toc.children[a];
  if (!row) return;
  row.setAttribute('aria-current', 'true');
  const t = ui.toc, top = row.offsetTop - t.offsetTop;
  if (top < t.scrollTop || top + row.offsetHeight > t.scrollTop + t.clientHeight) t.scrollTop = top - t.clientHeight / 2;
}
let scrollFrame = 0, placeTimer = 0;
addEventListener('scroll', () => {
  scrollFrame ||= requestAnimationFrame(() => { scrollFrame = 0; followToc(); });
  clearTimeout(placeTimer);
  placeTimer = setTimeout(remember, 400);
}, { passive: true });
addEventListener('pagehide', remember);

// ---------------------------------------------------------------- arquivos da pasta

const closed = new Set();
function buildList() {
  const want = fold(ui.filter.value.trim()), groups = new Map();
  for (const f of folder.files) {
    if (want && !fold(f).includes(want)) continue;
    const at = f.lastIndexOf('\\'), g = f.slice(0, at + 1);
    if (!groups.has(g)) groups.set(g, []);
    groups.get(g).push(f);
  }
  const sort = (a, b) => a.localeCompare(b, 'pt-BR', { numeric: true, sensitivity: 'base' });
  const rows = [];
  for (const g of [...groups.keys()].sort(sort)) {
    const isClosed = !want && closed.has(g);
    if (g) rows.push(attr(el('button', { className: 'row folder', textContent: g.slice(0, -1), title: g.slice(0, -1) }),
      { 'data-folder': g, 'aria-expanded': !isClosed }));
    if (isClosed) continue;
    for (const f of groups.get(g).sort(sort)) rows.push(attr(el('button', { className: g ? 'row in' : 'row', textContent: f.slice(g.length), title: f }), { 'data-file': f }));
  }
  if (!rows.length) rows.push(el('div', { className: 'note', textContent: want ? 'Nenhum arquivo com esse nome.' : 'Nenhum .md nesta pasta.' }));
  if (folder.cut) rows.push(el('div', { className: 'note', textContent: 'A pasta é grande: a lista está incompleta.' }));
  const at = ui.list.scrollTop;
  ui.list.replaceChildren(...rows);
  ui.list.scrollTop = at;
  markFile();
}
const rootPath = () => folder.root.replace(/\\$/, '') + '\\';
function markFile() {
  const now = file?.path.toLowerCase();
  for (const r of ui.list.children) {
    if (!r.dataset.file) continue;
    if (now === (rootPath() + r.dataset.file).toLowerCase()) {
      if (r.getAttribute('aria-current')) continue;
      r.setAttribute('aria-current', 'true');
      r.scrollIntoView({ block: 'nearest' });
    } else r.removeAttribute('aria-current');
  }
}
ui.list.addEventListener('click', e => {
  const r = e.target.closest('.row');
  if (!r) return;
  if (r.dataset.folder !== undefined) {
    if (!closed.delete(r.dataset.folder)) closed.add(r.dataset.folder);
    buildList();
  } else {
    openPath(rootPath() + r.dataset.file);
    if (floating()) toggle('files', false);
  }
});
ui.filter.addEventListener('input', buildList);
ui.filter.addEventListener('keydown', e => {
  if (e.key === 'Enter') ui.list.querySelector('[data-file]')?.click();
  else if (e.key === 'Escape') { ui.filter.value = ''; buildList(); document.body.focus({ preventScroll: true }); e.stopPropagation(); }
});

// ---------------------------------------------------------------- painéis e largura

const SIDE = 264;
let columnPx = 620;
const floating = () => root.classList.contains('over');
function layout() {
  const w = root.clientWidth, left = cfg.files, right = cfg.outline && !!file;
  let pl = left ? SIDE : 0, pr = right ? SIDE : 0;
  // Cabendo, os dois lados ficam iguais: abrir um painel não empurra o texto.
  if ((left || right) && w - 2 * SIDE >= columnPx + 40) pl = pr = SIDE;
  const over = w - pl - pr < 380;
  if (over) pl = pr = 0;
  root.classList.toggle('over', over);
  root.style.setProperty('--pl', pl + 'px');
  root.style.setProperty('--pr', pr + 'px');
  for (const [id, on] of [['files', left], ['outline', right]]) {
    ui[id].classList.toggle('open', on);
    ui[id].inert = !on;
    ui['b-' + id].setAttribute('aria-pressed', on);
  }
}
function toggle(id, on = !cfg[id]) {
  cfg[id] = on;
  // Numa janela estreita os painéis ficam por cima do texto: um de cada vez.
  if (on && root.clientWidth - 2 * SIDE < 380) cfg[id === 'files' ? 'outline' : 'files'] = false;
  keepPlace(layout);
  if (id === 'outline') { tocNow = -1; followToc(); }
  save();
}
let lastWidth = innerWidth;
addEventListener('resize', () => {
  if (innerWidth !== lastWidth) {
    lastWidth = innerWidth;
    layout();
  }
});

// ---------------------------------------------------------------- busca

let folded = null, found = [], foundAt = -1;
const foldChar = c => c < '\x80' ? c.toLowerCase() : (c.normalize('NFD')[0] ?? c).toLowerCase()[0] ?? c;
const fold = s => { let o = ''; for (let i = 0; i < s.length; i++) o += foldChar(s[i]); return o; };
const INLINE = new Set(['A', 'ABBR', 'B', 'CODE', 'DEL', 'EM', 'I', 'INS', 'KBD', 'MARK', 'S', 'SMALL', 'SPAN', 'STRONG', 'SUB', 'SUP', 'U', 'Q', 'CITE']);
const blockOf = n => { let p = n.parentNode; while (INLINE.has(p.tagName)) p = p.parentNode; return p; };
// O texto inteiro sem acentos e sem maiúsculas, e onde cada pedaço está. A troca é letra por letra: as posições valem.
function foldDoc() {
  if (folded) return folded;
  const nodes = [], starts = [];
  let text = '', last = null;
  const walk = document.createTreeWalker(ui.doc, NodeFilter.SHOW_TEXT);
  for (let n; (n = walk.nextNode());) {
    const block = blockOf(n);
    if (last && block !== last) text += '\0';
    last = block;
    nodes.push(n);
    starts.push(text.length);
    text += fold(n.data).replace(/[\n\t\xa0]/g, ' ');
  }
  return folded = { text, nodes, starts };
}
function search(jump = true) {
  CSS.highlights.delete('find');
  CSS.highlights.delete('find-now');
  found = [];
  foundAt = -1;
  const want = fold(ui.q.value).replace(/[\n\t\xa0]/g, ' ');
  if (!want.trim() || !file) { ui.count.textContent = ''; return; }
  const { text, nodes, starts } = foldDoc();
  let i = 0;
  const at = pos => { while (i + 1 < starts.length && starts[i + 1] <= pos) i++; return i; };
  for (let p = text.indexOf(want); p >= 0 && found.length < 5000; p = text.indexOf(want, p + want.length)) {
    const r = document.createRange(), a = at(p);
    r.setStart(nodes[a], p - starts[a]);
    const b = at(p + want.length - 1);
    r.setEnd(nodes[b], p + want.length - starts[b]);
    found.push(r);
  }
  if (!found.length) { ui.count.textContent = 'Nada'; return; }
  CSS.highlights.set('find', new Highlight(...found));
  // Começa pelo primeiro que está à vista ou abaixo.
  let n = found.findIndex(r => r.getBoundingClientRect().bottom >= top0());
  if (n < 0) n = 0;
  step(0, n, jump);
}
function step(by, to = foundAt + by, jump = true) {
  if (!found.length) return;
  foundAt = (to + found.length) % found.length;
  const r = found[foundAt], h = new Highlight(r);
  h.priority = 1;
  CSS.highlights.set('find-now', h);
  ui.count.textContent = `${foundAt + 1} de ${found.length}${found.length === 5000 ? '+' : ''}`;
  if (!jump) return;
  for (let d = r.startContainer.parentElement.closest('details'); d; d = d.parentElement.closest('details')) d.open = true;
  const b = r.getBoundingClientRect();
  if (b.top < top0() + 40 || b.bottom > innerHeight - 60) scrollTo(0, scrollY + b.top - innerHeight * .35);
  const box = r.startContainer.parentElement.closest('pre, .table');
  if (box) {
    const c = box.getBoundingClientRect();
    if (b.left < c.left || b.right > c.right) box.scrollLeft += b.left - c.left - c.width / 3;
  }
}
function openFind() {
  const s = String(getSelection());
  ui.find.hidden = false;
  if (s && s.length < 100 && !s.includes('\n')) ui.q.value = s;
  ui.q.focus();
  ui.q.select();
  search(false);
}
function closeFind() {
  if (ui.find.hidden) return;
  ui.find.hidden = true;
  CSS.highlights.delete('find');
  CSS.highlights.delete('find-now');
  found = [];
  document.body.focus({ preventScroll: true });
}
ui.q.addEventListener('input', () => search());
ui.q.addEventListener('keydown', e => { if (e.key === 'Enter') { e.preventDefault(); step(e.shiftKey ? -1 : 1); } });
ui['f-prev'].onclick = () => step(-1);
ui['f-next'].onclick = () => step(1);
ui['f-close'].onclick = closeFind;

// ---------------------------------------------------------------- aparência

const allThemes = () => [...THEMES, ...cfg.mine];
const theme = () => allThemes().find(t => t.id === cfg.theme) ?? THEMES[0];
const mix = (hex, k) => '#' + [1, 3, 5].map(i => Math.round(parseInt(hex.slice(i, i + 2), 16) * k).toString(16).padStart(2, '0')).join('');

function applyTheme() {
  const t = theme(), s = root.style;
  for (const [k] of COLORS) s.setProperty('--' + k, t[k]);
  s.setProperty('--panel-solid', `color-mix(in srgb, ${t.fg} 5%, ${t.bg})`);
  s.setProperty('--back', t.glass ? `color-mix(in srgb, ${t.bg} ${t.veil}%, transparent)` : t.bg);
  root.classList.toggle('glass', !!t.glass);
  s.setProperty('--dim', cfg.dim / 100);
  s.setProperty('--img', cfg.img / 100);
  send('look', mix(t.bg, 1 - cfg.dim / 100).slice(1) + (t.glass ? ' 1' : ' 0'));
}
const quote = f => `"${f.replace(/["\\]/g, '')}"`;
function applyText() {
  const s = root.style;
  s.setProperty('--size', cfg.size + 'px');
  s.setProperty('--lead', cfg.lead);
  s.setProperty('--gap', cfg.gap + 'em');
  const font = (cfg.font ? quote(cfg.font) + ', ' : '') + '"Segoe UI Variable Text", "Segoe UI", sans-serif';
  s.setProperty('--font', font);
  s.setProperty('--mono', (cfg.mono ? quote(cfg.mono) + ', ' : '') + 'Consolas, "Cascadia Mono", monospace');
  // A largura é em letras de verdade: a média de um texto em português nesta fonte.
  const sample = 'O vento da noite passou devagar pela janela e a casa inteira ficou quieta, como se esperasse alguém voltar.';
  const c = document.createElement('canvas').getContext('2d');
  c.font = `${cfg.size}px ${font}`;
  columnPx = Math.round(c.measureText(sample).width / sample.length * cfg.col);
  s.setProperty('--col', columnPx + 'px');
  layout();
}
let saveTimer = 0;
function save() {
  clearTimeout(saveTimer);
  saveTimer = setTimeout(saveNow, 250);
}
function saveNow() {
  if (!saveTimer) return;
  clearTimeout(saveTimer);
  saveTimer = 0;
  send('config', JSON.stringify(cfg));
}
addEventListener('blur', saveNow);
addEventListener('pagehide', saveNow);

function loadConfig(text) {
  let c = {};
  try { c = JSON.parse(text || '{}') ?? {}; } catch { toast('As preferências estavam estragadas: voltei ao padrão.'); }
  const next = structuredClone(DEFAULTS), hex = v => /^#[0-9a-f]{6}$/i.test(v);
  for (const k in DEFAULTS) if (k !== 'mine' && typeof c[k] === typeof DEFAULTS[k]) next[k] = c[k];
  // Um tema de versão antiga, ou mexido à mão, ganha as cores que faltarem.
  next.mine = (Array.isArray(c.mine) ? c.mine : []).filter(t => t && typeof t.id === 'string').map(t => {
    const o = { ...THEMES[0], ...t, name: String(t.name ?? 'Meu tema').slice(0, 40) };
    for (const [k] of COLORS) if (!hex(o[k])) o[k] = THEMES[0][k];
    o.glass = !!o.glass;
    o.veil = Math.min(100, Math.max(60, +o.veil || 80));
    return o;
  });
  cfg = next;
  keepPlace(() => { applyTheme(); applyText(); });
  pause.restart();
  if (ui.look.classList.contains('open')) buildLook();
}

let fonts = null;
function setTheme(id) {
  cfg.theme = id;
  applyTheme();
  save();
  buildLook();
}
// Mexer num tema pronto cria uma cópia: os prontos nunca se perdem.
function editable() {
  const t = theme();
  if (cfg.mine.includes(t)) return t;
  const names = new Set(allThemes().map(x => x.name));
  let name = `${t.name} (meu)`;
  for (let i = 2; names.has(name); i++) name = `${t.name} (meu ${i})`;
  const mine = { ...t, id: 'm' + Date.now().toString(36), name };
  cfg.mine.push(mine);
  cfg.theme = mine.id;
  return mine;
}
function slider(label, key, min, max, step, show, apply) {
  const id = 's-' + key, out = el('output', { textContent: show(cfg[key]) });
  const input = attr(el('input', { type: 'range', id, oninput() { cfg[key] = +input.value; out.textContent = show(cfg[key]); apply(); save(); } }),
    { min, max, step });
  input.value = cfg[key];
  return el('div', { className: 'set' }, el('label', { htmlFor: id, textContent: label }), input, out);
}
const num = (v, d = 0) => v.toFixed(d).replace('.', ',');

function buildLook() {
  const t = theme(), mine = cfg.mine.includes(t), at = ui.look.scrollTop;
  const focus = ui.look.contains(document.activeElement) ? document.activeElement.id : '';
  const tiles = el('div', { className: 'tiles' }, ...allThemes().map(x => {
    const b = el('button', { className: 'tile', id: 't-' + x.id, title: x.name, onclick: () => setTheme(x.id) }, el('b', { textContent: 'Aa' }), el('span', { textContent: x.name }));
    b.style.background = x.bg;
    b.style.color = x.fg;
    b.firstChild.style.color = x.link;
    return attr(b, { 'aria-pressed': x === t });
  }));
  const note = el('div');
  const judge = tt => { const [bad, text] = verdict(tt); note.className = bad ? 'verdict bad' : 'verdict'; note.textContent = text; };
  judge(t);
  const colors = COLORS.map(([k, label]) => {
    const input = el('input', { type: 'color', id: 'c-' + k, value: t[k] });
    input.oninput = () => {
      const e = editable();
      e[k] = input.value;
      applyTheme();
      judge(e);
      save();
    };
    // O seletor de cor fica aberto enquanto se escolhe: a lista de temas só é refeita quando ele fecha.
    input.onchange = () => buildLook();
    return el('div', { className: 'set' }, el('label', { htmlFor: input.id, textContent: label }), input);
  });
  const pick = (key, label, mono) => {
    const s = el('select', { id: 'f-' + key }, el('option', { value: '', textContent: mono ? 'Consolas (padrão)' : 'Segoe UI (padrão)' }));
    for (const [name, isMono] of fonts ?? []) if (!mono || isMono) s.append(el('option', { value: name, textContent: name }));
    if (cfg[key] && ![...s.options].some(o => o.value === cfg[key])) s.append(el('option', { value: cfg[key], textContent: cfg[key] }));
    s.value = cfg[key];
    s.onchange = () => { cfg[key] = s.value; keepPlace(applyText); save(); };
    return el('div', { className: 'set' }, el('label', { htmlFor: s.id, textContent: label }), s);
  };
  const text = () => keepPlace(applyText);
  const pauseBox = el('input', { type: 'checkbox', id: 's-pause', checked: cfg.pause, onchange() { cfg.pause = pauseBox.checked; pause.restart(); save(); } });
  const parts = [
    attr(el('button', { className: 'icon close', title: 'Fechar (Esc)', textContent: '\uE8BB', onclick: () => openLook(false) }), { 'aria-label': 'Fechar' }),
    el('h2', { textContent: 'Tema' }), tiles,
  ];
  if (mine) {
    const name = attr(el('input', { type: 'text', id: 'name', value: t.name, maxLength: 40 }), { 'aria-label': 'Nome do tema' });
    name.oninput = () => { t.name = name.value.trim() || 'Meu tema'; $('t-' + t.id).lastChild.textContent = t.name; save(); };
    parts.push(el('div', { className: 'set' }, name));
  }
  const actions = el('div', { className: 'actions' }, el('button', { className: 'button', textContent: mine ? 'Duplicar' : 'Criar o meu a partir deste', onclick() {
    const copy = { ...t, id: 'm' + Date.now().toString(36), name: mine ? `${t.name} 2`.slice(0, 40) : `${t.name} (meu)` };
    cfg.mine.push(copy);
    setTheme(copy.id);
    $('name').select();
  } }));
  if (mine) actions.append(el('button', { className: 'button', textContent: 'Apagar', onclick() {
    const i = cfg.mine.indexOf(t);
    cfg.mine.splice(i, 1);
    setTheme('sepia');
    toast(`Tema "${t.name}" apagado.`, 'Desfazer', () => { cfg.mine.splice(i, 0, t); setTheme(t.id); });
  } }));
  parts.push(actions,
    el('h2', { textContent: 'Conforto dos olhos' }),
    slider('Escurecer mais', 'dim', 0, 60, 5, v => v + '%', applyTheme),
    slider('Brilho das imagens', 'img', 30, 100, 5, v => v + '%', applyTheme),
    el('div', { className: 'set' }, el('label', { htmlFor: 's-pause', textContent: 'Lembrar da pausa a cada 20 minutos' }), pauseBox),
    el('p', { className: 'hint', textContent: 'Um pouco de luz no quarto cansa menos que a tela sozinha no escuro. Clicar numa imagem mostra o brilho original.' }),
    el('h2', { textContent: 'Texto' }), pick('font', 'Fonte do texto', false), pick('mono', 'Fonte do código', true),
    slider('Tamanho', 'size', 12, 28, 1, v => v + ' px', text),
    slider('Espaço entre linhas', 'lead', 1.3, 2.2, .05, v => num(v, 2), text),
    slider('Letras por linha', 'col', 45, 110, 1, v => String(v), text),
    slider('Espaço entre parágrafos', 'gap', .4, 2, .1, v => num(v, 1), text),
    el('p', { className: 'hint', textContent: 'Fonte e tamanho valem para todos os temas. Linhas de 60 a 75 letras são as mais fáceis de seguir.' }),
    el('h2', { textContent: 'Cores deste tema' }));
  if (!mine) parts.push(el('p', { className: 'hint', textContent: 'Mudar uma cor cria uma cópia sua; o tema pronto fica como está.' }));
  parts.push(note);
  if (t.glass) {
    const veil = slider('Vidro mais escuro', 'veil', 60, 100, 1, v => v + '%', () => {});
    const input = veil.querySelector('input'), out = veil.querySelector('output');
    input.value = t.veil;
    out.textContent = t.veil + '%';
    input.oninput = () => { editable().veil = +input.value; out.textContent = input.value + '%'; applyTheme(); save(); };
    input.onchange = () => buildLook();
    parts.push(veil);
  }
  parts.push(...colors);
  ui.look.replaceChildren(...parts);
  ui.look.scrollTop = at;
  if (focus) $(focus)?.focus({ preventScroll: true });
  if (!fonts) { fonts = []; send('fonts'); }
}
function openLook(on = !ui.look.classList.contains('open')) {
  if (on) buildLook();
  ui.look.classList.toggle('open', on);
  ui.look.inert = !on;
  ui['b-look'].setAttribute('aria-pressed', on);
  if (!on) document.body.focus({ preventScroll: true });
}

// ---------------------------------------------------------------- avisos e a pausa

function toast(text, action, run, ms = 8000) {
  const t = el('div', { className: 'toast' }, el('span', { textContent: text }));
  const end = () => { clearTimeout(timer); t.remove(); };
  const timer = setTimeout(end, ms);
  t.append(el('button', { textContent: action ?? 'Fechar', onclick() { end(); run?.(); } }));
  ui.toasts.append(t);
  while (ui.toasts.children.length > 3) ui.toasts.firstChild.remove();
  return end;
}
// Conta só o tempo com a janela na frente; dois minutos longe já foram uma pausa. Um timer só, nada fica perguntando.
const pause = {
  every: 20 * 60000, used: 0, since: 0, left: 0, timer: 0,
  start() {
    if (this.timer || !cfg.pause || !document.hasFocus()) return;
    if (this.left && Date.now() - this.left > 120000) this.used = 0;
    this.since = Date.now();
    this.timer = setTimeout(() => {
      this.stop();
      this.used = 0;
      toast('Pausa: olhe para algo longe (6 metros ou mais) por 20 segundos e pisque algumas vezes.', 'Certo', null, 20000);
      this.start();
    }, Math.max(1000, this.every - this.used));
  },
  stop() {
    if (!this.timer) return;
    clearTimeout(this.timer);
    this.timer = 0;
    this.left = Date.now();
    this.used += this.left - this.since;
  },
  restart() { this.stop(); this.used = 0; this.start(); },
};
addEventListener('focus', () => pause.start());
addEventListener('blur', () => pause.stop());

// ---------------------------------------------------------------- teclado e botões

function zoom(by) {
  const size = by ? Math.min(28, Math.max(12, cfg.size + by)) : DEFAULTS.size;
  if (size === cfg.size) return;
  cfg.size = size;
  keepPlace(applyText);
  if (ui.look.classList.contains('open')) buildLook();
  save();
}
addEventListener('keydown', e => {
  const k = e.key.toLowerCase(), done = fn => { e.preventDefault(); fn(); };
  if (e.key === 'Escape') {
    if (!ui.find.hidden) done(closeFind);
    else if (ui.look.classList.contains('open')) done(() => openLook(false));
  } else if (e.key === 'F3') done(() => ui.find.hidden ? openFind() : step(e.shiftKey ? -1 : 1));
  else if (e.altKey && !e.ctrlKey && e.key === 'ArrowLeft') done(() => travel(back, forward));
  else if (e.altKey && !e.ctrlKey && e.key === 'ArrowRight') done(() => travel(forward, back));
  else if (e.ctrlKey && !e.altKey) {
    const act = { f: openFind, o: () => send('dialog'), b: () => toggle('files'), i: () => toggle('outline'), ',': () => openLook(),
      '+': () => zoom(1), '=': () => zoom(1), '-': () => zoom(-1), 0: () => zoom(0), w: () => send('close') }[k];
    if (act) done(act);
  }
});
addEventListener('wheel', e => { if (e.ctrlKey && e.deltaY) zoom(e.deltaY < 0 ? 1 : -1); }, { passive: true });
addEventListener('mouseup', e => { if (e.button === 3) travel(back, forward); else if (e.button === 4) travel(forward, back); });
ui['b-files'].onclick = () => toggle('files');
ui['b-outline'].onclick = () => toggle('outline');
ui['b-back'].onclick = () => travel(back, forward);
ui['b-open'].onclick = () => send('dialog');
ui['b-find'].onclick = () => ui.find.hidden ? openFind() : closeFind();
ui['b-look'].onclick = () => openLook();
ui['b-up'].onclick = () => send('up');

// ---------------------------------------------------------------- o que chega do Windows

host?.addEventListener('message', ({ data: m }) => {
  if (m.t === 'file') showFile(m);
  else if (m.t === 'config') loadConfig(m.data);
  else if (m.t === 'list') {
    const moved = folder.root !== m.root;
    folder = m;
    ui.root.textContent = m.root.replace(/\\$/, '').split('\\').pop();
    ui.root.title = m.root;
    if (moved) {
      closed.clear();
      // Uma pasta cheia abre com as de dentro fechadas, menos a do arquivo aberto.
      if (m.files.length > 80) for (const f of m.files) {
        const g = f.slice(0, f.lastIndexOf('\\') + 1);
        if (g && !file?.path.toLowerCase().startsWith((rootPath() + g).toLowerCase())) closed.add(g);
      }
    }
    buildList();
  } else if (m.t === 'empty') showEmpty();
  else if (m.t === 'toast') toast(m.text);
  else if (m.t === 'failed') {
    pushed?.pop();
    pendingJump = pushed = null;
    ui['b-back'].hidden = !back.length;
  }
  else if (m.t === 'fonts') { fonts = m.fonts; if (ui.look.classList.contains('open')) buildLook(); }
});
send('ready');
