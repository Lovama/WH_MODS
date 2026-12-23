// Testes do Leitor (lv), pelo protocolo de depuração do próprio motor: sem mouse nem teclado de verdade. A janela dele
// aparece e pega a frente (os fps só valem assim): PC livre, com a trava de sempre (LV_TESTE_JA=1 com o ok do dono).
//   node tools/test/leitor.mjs                 tudo, uma linha por conferência
//   node tools/test/leitor.mjs --fotos <pasta> também grava uma foto de cada tema
//   node tools/test/leitor.mjs --exe <exe>     outro .exe (padrão: o instalado)
// Usa um perfil próprio: as preferências do dono não são tocadas.
import { spawn, execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';

const args = process.argv.slice(2), opt = n => { const i = args.indexOf(n); return i < 0 ? null : args[i + 1]; };
const repo = path.resolve(import.meta.dirname, '../..');
const exe = opt('--exe') ?? path.join(process.env.LOCALAPPDATA, 'Programs/lv-leitor/lv-leitor.exe');
const shots = opt('--fotos');
export const sleep = ms => new Promise(r => setTimeout(r, ms));
let bad = 0;
const began = performance.now();
const check = (name, ok, extra = '') => { if (!ok) bad++; console.log(`${ok ? 'OK  ' : 'RUIM'} ${name}${extra !== '' ? ': ' + extra : ''}`); };

if (!process.env.LV_TESTE_JA) {
  const state = execFileSync('python', [path.join(repo, 'tools/test/tela.py')], { encoding: 'utf8', env: { ...process.env, PYTHONIOENCODING: 'utf-8' } });
  if (!/livre para testes/.test(state)) { console.log('O dono está no PC: ' + state.trim()); process.exit(2); }
}

const work = fs.mkdtempSync(path.join(os.tmpdir(), 'lv-leitor-'));
const profile = path.join(work, 'perfil'), docs = path.join(work, 'docs com espaço');
fs.mkdirSync(path.join(docs, 'sub'), { recursive: true });
const port = 9300 + Math.floor(Math.random() * 500);
const start = (...a) => spawn(exe, ['--perfil', profile, '--depurar', String(port), ...a], { stdio: 'ignore' });

async function connect(match = () => true) {
  for (let i = 0; i < 100; i++) {
    try {
      const t = (await (await fetch(`http://127.0.0.1:${port}/json`)).json()).filter(t => t.type === 'page' && t.url.includes('leitor.example') && match(t))[0];
      if (t) return await attach(t);
    } catch { /* ainda abrindo */ }
    await sleep(50);
  }
  throw new Error('o Leitor não abriu');
}
async function attach(t) {
  const ws = new WebSocket(t.webSocketDebuggerUrl), wait = new Map();
  await new Promise((r, j) => { ws.onopen = r; ws.onerror = j; });
  let id = 0;
  const errors = [];
  ws.onmessage = e => {
    const m = JSON.parse(e.data);
    if (m.id) { wait.get(m.id)?.(m); wait.delete(m.id); }
    else if (m.method === 'Runtime.exceptionThrown') errors.push(m.params.exceptionDetails.exception?.description ?? m.params.exceptionDetails.text);
    else if (m.method === 'Log.entryAdded' && m.params.entry.level === 'error') errors.push(m.params.entry.text + ' ' + (m.params.entry.url ?? ''));
  };
  const cmd = (method, params = {}) => new Promise(r => { wait.set(++id, r); ws.send(JSON.stringify({ id, method, params })); });
  await cmd('Runtime.enable'); await cmd('Log.enable');
  const p = {
    id: t.id, errors, cmd, close: () => ws.close(),
    async js(code) {
      const { result: r, error } = await cmd('Runtime.evaluate', { expression: code, awaitPromise: true, returnByValue: true });
      if (error || r.exceptionDetails) throw new Error(code.slice(0, 80) + ' → ' + (error?.message ?? r.exceptionDetails.exception?.description));
      return r.result.value;
    },
    async until(code, ms = 5000) {
      for (const end = Date.now() + ms; Date.now() < end; await sleep(25)) if (await p.js(`!!(${code})`)) return true;
      return false;
    },
    async key(key, mod = 0, code = 0) {
      const base = { key, modifiers: mod, windowsVirtualKeyCode: code || key.toUpperCase().charCodeAt(0) };
      await cmd('Input.dispatchKeyEvent', { type: 'rawKeyDown', ...base }); await cmd('Input.dispatchKeyEvent', { type: 'keyUp', ...base });
    },
    async shot(file) {
      const { result } = await cmd('Page.captureScreenshot', { format: 'png' });
      fs.writeFileSync(file, Buffer.from(result.data, 'base64'));
    },
  };
  return p;
}

// ---------------------------------------------------------------- os documentos de teste
const png = Buffer.from('iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mP8/5+hHgAHggJ/PchI7wAAAABJRU5ErkJggg==', 'base64');
fs.writeFileSync(path.join(docs, 'sub', 'ação 1.png'), png);
fs.writeFileSync(path.join(docs, 'sub', 'outro.md'), '# Outro\n\nVolta: [início](../teste.md#seção-dois)\n\n' + 'Linha de texto.\n\n'.repeat(200));
const sample = `---
titulo: Teste
---
# Título com \`código\`

Texto com **negrito**, *itálico*, ~~riscado~~, https://example.com e nota[^1]. Veja PLANO.md.

- [ ] por fazer
- [x] feito

> [!WARNING]
> Cuidado com isto.

| Nome | Valor |
|:--|--:|
| a | 1 |

\`\`\`js
const x = "texto"; // comentário
\`\`\`

![foto](sub/a%C3%A7%C3%A3o%201.png)

[Outro](sub/outro.md) e [âncora](#seção-dois)

## Seção dois

Ação e coração. AÇÃO no fim de uma pala**vra partida**.

<div style="position:fixed;inset:0;background:#fff" class="toast" id="dim" onclick="alert(1)">html</div>
<script>window.hacked = 1</script>
<img src="x" onerror="window.hacked = 1"><img alt="rede" src="//localhost/${path.join(docs, 'sub', 'ação 1.png').replace(':', '$').replaceAll('\\', '/')}">

[^1]: A **nota**.
`;
const doc = path.join(docs, 'teste.md');
fs.writeFileSync(doc, sample + '\nParágrafo do fim.\n\n'.repeat(120));

let page, first;
try {
  const t0 = performance.now();
  first = start(doc);
  page = await connect();
  await page.until(`document.querySelector('#doc h1')`);
  console.log(`     abriu e desenhou em ${Math.round(performance.now() - t0)} ms (perfil novo, com a depuração)`);

  // ---- o texto
  const q = s => page.js(`document.querySelector(${JSON.stringify('#doc ' + s)})?.textContent ?? null`);
  check('título', await q('h1') === 'Título com código', await q('h1'));
  check('negrito, itálico, riscado', await page.js(`['strong','em','s'].every(t => document.querySelector('#doc p ' + t))`));
  check('link solto, e PLANO.md não vira site', await page.js(`document.querySelectorAll('#doc p a[href^="https://example.com"]').length === 1 && !document.querySelector('#doc a[href*="PLANO"]')`));
  check('tarefas', await page.js(`document.querySelectorAll('#doc .task').length === 2 && document.querySelectorAll('#doc .task-on').length === 1`));
  check('aviso do GitHub', (await q('.alert-warning'))?.includes('Aviso') && !(await q('.alert-warning')).includes('[!'));
  check('tabela alinhada', await page.js(`getComputedStyle(document.querySelector('#doc td:nth-child(2)')).textAlign === 'right'`));
  check('código colorido', await page.js(`!!document.querySelector('#doc .hljs-string') && getComputedStyle(document.querySelector('#doc .hljs-string')).color !== getComputedStyle(document.querySelector('#doc pre')).color`));
  check('nota de rodapé', (await q('.fn li'))?.startsWith('A nota.'));
  check('cabeçalho do arquivo', (await q('.fm'))?.includes('titulo: Teste'));
  check('imagem local com acento e espaço', await page.until(`document.querySelector('#doc img[alt=foto]').naturalWidth === 1`));

  // ---- segurança
  await sleep(300);
  check('script e onerror não rodam', await page.js(`window.hacked === undefined`));
  check('estilo, classe e id do arquivo não mexem na interface', await page.js(`(() => { const d = [...document.querySelectorAll('#doc div')].find(d => d.textContent === 'html'); return !!d && getComputedStyle(d).position === 'static' && !d.className && d.id === 'd-dim' && !d.onclick; })()`));
  const unc = String.raw`\\localhost`+ '\\' + path.join(docs, 'sub', 'ação 1.png').replace(':', '$');
  check('imagem pela rede é recusada', await page.js(`(() => { const i = document.querySelector('#doc img[alt=rede]'); return i.complete && /localhost/.test(i.src) && !i.naturalWidth; })()`), fs.existsSync(unc) ? 'o arquivo existe nesse caminho' : 'SEM PROVA: o caminho de rede não existe aqui');

  // ---- lista, índice, links
  check('lista da pasta', await page.until(`document.querySelectorAll('#list [data-file]').length === 2`));
  check('índice', await page.js(`[...document.querySelectorAll('#toc .row')].map(r => r.textContent).join('|')`) === 'Título com código|Seção dois');
  await page.js(`document.querySelector('#doc a[href*="outro"]').click()`);
  check('link para outro .md', await page.until(`document.querySelector('#doc h1')?.textContent === 'Outro'`));
  await page.js(`document.querySelector('#doc a').click()`);
  check('link com âncora', await page.until(`document.title === 'teste.md' && Math.abs(document.getElementById('d-seção-dois').getBoundingClientRect().top - 56) < 3`));
  await page.key('ArrowLeft', 1, 37);
  check('Alt+← volta', await page.until(`document.title === 'outro.md'`));
  await page.js(`scrollTo(0, 3000)`); await sleep(600);
  const place = await page.js(`anchor().line`);
  await page.key('ArrowLeft', 1, 37); await page.until(`document.title === 'teste.md'`);
  await page.js(`[...document.querySelectorAll('#list [data-file]')].find(r => r.title.includes('outro')).click()`);
  await page.until(`document.title === 'outro.md'`);
  check('volta onde parou', await page.js(`anchor()?.line`) === place, `linha ${place}`);
  await page.js(`openPath(${JSON.stringify(doc)})`); await page.until(`document.title === 'teste.md'`);

  // ---- busca
  await page.key('f', 2);
  await page.js(`(() => { const q = document.getElementById('q'); q.value = 'acao'; q.dispatchEvent(new Event('input')); })()`);
  check('busca sem acento', await page.js(`document.getElementById('count').textContent`) === '1 de 3', await page.js(`document.getElementById('count').textContent`));
  await page.js(`(() => { const q = document.getElementById('q'); q.value = 'palavra partida'; q.dispatchEvent(new Event('input')); })()`);
  check('busca através do negrito', await page.js(`found.length`) === 1);
  await page.key('Escape', 0, 27);
  check('Esc fecha a busca', await page.js(`document.getElementById('find').hidden && !CSS.highlights.size`));

  // ---- atualizar sozinho
  await page.js(`scrollTo(0, 1500)`); await sleep(100);
  await page.js(`window.mark = anchor().e; window.markTop = mark.getBoundingClientRect().top`);
  let now = fs.readFileSync(doc, 'utf8').replace('# Título com `código`', '# Título novo\n\nLinha a mais no começo.\n\nE outra.');
  let t1 = performance.now();
  fs.writeFileSync(doc, now);
  check('muda na tela quando o arquivo muda', await page.until(`document.querySelector('#doc h1').textContent === 'Título novo'`), `${Math.round(performance.now() - t1)} ms`);
  check('a leitura não sai do lugar', await page.js(`mark.isConnected && Math.abs(mark.getBoundingClientRect().top - markTop) < 1.5`));
  await page.js(`scrollTo(0, document.documentElement.scrollHeight)`); await sleep(100);
  for (let i = 0; i < 20; i++) { fs.appendFileSync(doc, `\n\nEscrevendo ${i}.`); await sleep(30); }
  check('no fim, acompanha o que está sendo escrito', await page.until(`document.querySelector('#doc').textContent.includes('Escrevendo 19.') && isEnd()`));
  now = fs.readFileSync(doc, 'utf8');
  fs.writeFileSync(doc + '.tmp', now + '\n\nTrocado por outro.'); fs.renameSync(doc + '.tmp', doc);
  check('gravação por troca de arquivo', await page.until(`document.querySelector('#doc').textContent.includes('Trocado por outro.')`));
  fs.writeFileSync(path.join(docs, 'novo.md'), 'oi');
  check('arquivo novo entra na lista', await page.until(`document.querySelectorAll('#list [data-file]').length === 3`));
  fs.renameSync(doc, doc + '.x');
  check('arquivo apagado: avisa e guarda o texto', await page.until(`/movido ou apagado/.test(document.getElementById('toasts').textContent) && !!document.querySelector('#doc h1')`));
  fs.renameSync(doc + '.x', doc); await sleep(400);

  // ---- aparência
  await page.key(',', 2, 188);
  check('painel de aparência', await page.until(`document.querySelector('#look.open') && document.querySelectorAll('#look .tile').length === 6`));
  check('fontes do Windows', await page.until(`document.querySelectorAll('#f-font option').length > 50 && document.querySelectorAll('#f-mono option').length > 1`), await page.js(`document.querySelectorAll('#f-font option').length + ' e ' + document.querySelectorAll('#f-mono option').length`));
  await page.js(`(() => { const c = document.getElementById('c-bg'); c.value = '#ffffff'; c.dispatchEvent(new Event('input')); })()`);
  check('mudar cor cria uma cópia e avisa do fundo claro', await page.js(`cfg.mine.length === 1 && cfg.theme === cfg.mine[0].id && THEMES[0].bg === '#1a1510' && /claro demais/.test(document.querySelector('.verdict.bad')?.textContent)`));
  await page.js(`document.getElementById('c-bg').dispatchEvent(new Event('change'))`);
  await page.js(`[...document.querySelectorAll('#look button')].find(b => b.textContent === 'Apagar').click()`);
  check('apagar tema tem volta', await page.js(`cfg.mine.length === 0 && ([...document.querySelectorAll('.toast button')].at(-1).click(), cfg.mine.length === 1)`));
  await page.js(`setTheme('sepia'); cfg.font = 'Georgia'; cfg.size = 19; applyText(); save()`);
  await sleep(500);
  const saved = JSON.parse(fs.readFileSync(path.join(profile, 'config.json'), 'utf8'));
  check('preferências no disco', saved.font === 'Georgia' && saved.size === 19 && saved.mine.length === 1);
  const chars = await page.js(`(() => { const p = document.createElement('p'); p.textContent = 'O vento da noite passou devagar pela janela e a casa inteira ficou quieta, como se esperasse alguém voltar. '.repeat(12); document.getElementById('doc').append(p); const r = document.createRange(); r.selectNodeContents(p); const n = p.textContent.length / (p.getBoundingClientRect().height / parseFloat(getComputedStyle(p).lineHeight)); p.remove(); return n; })()`);
  check('largura em letras', chars > 60 && chars < 76, `${chars.toFixed(0)} por linha (pedido: 70)`);
  await page.key('Escape', 0, 27);

  // ---- segunda janela, processo único
  const second = start(path.join(docs, 'novo.md'));
  const code = await new Promise(r => second.on('exit', r));
  const other = await connect(t => t.id !== page.id);
  check('outro arquivo abre outra janela no mesmo processo', code === 0 && await other.until(`document.title === 'novo.md'`));
  await other.js(`setTheme('oled')`);
  check('o tema muda em todas as janelas', await page.until(`cfg.theme === 'oled'`));
  await other.js(`send('close')`).catch(() => {});
  other.close();

  // ---- o ritmo: rolagem de verdade (a roda do motor), com o relógio da página
  await page.js(`setTheme('sepia')`);
  const big = path.join(docs, 'grande.md');
  fs.writeFileSync(big, fs.readFileSync(path.join(repo, 'docs/HISTORICO.md'), 'utf8'));
  await page.js(`openPath(${JSON.stringify(big)})`); await page.until(`document.title === 'grande.md'`); await sleep(500);
  const front = await page.js(`document.hasFocus()`);
  for (const id of ['sepia', 'vidro']) {
    await page.js(`setTheme('${id}'); scrollTo(0, 0)`); await sleep(500);
    await page.js(`window.times = []; window.moved = 0; window.lastY = 0; window.meter = true; (function f(t) { times.push(t); if (scrollY !== lastY) { moved++; lastY = scrollY; } if (meter) requestAnimationFrame(f); })(performance.now()); 0`);
    await new Promise(r => spawn('python', [path.join(repo, 'tools/test/leitor_tela.py'), '--roda', String(first.pid)], { stdio: 'inherit' }).on('exit', r));
    await sleep(200);
    const r = await page.js(`(() => { meter = false; const g = times.slice(5).map((t, i) => t - times[i + 4]).filter(x => x > 0); g.sort((a, b) => a - b); return { n: g.length, mid: g[g.length >> 1], avg: g.reduce((a, b) => a + b) / g.length, worst: g.at(-1), late: g.filter(x => x > 8.4).length, moved }; })()`);
    check(`rolagem, ${id}`, 1000 / r.avg > 170 && r.late < r.n * .03 && r.moved > 200, `${(1000 / r.avg).toFixed(0)} fps, pior ${r.worst.toFixed(1)} ms, ${r.late} de ${r.n} atrasados, ${r.moved} em movimento${front ? '' : ' (SEM O FOCO: não vale)'}`);
  }
  const panel = await page.js(`new Promise(end => { const t = []; openLook(true); requestAnimationFrame(function f(n) { t.push([n, new DOMMatrix(getComputedStyle(ui.look).transform).e]); if (t.length < 60) requestAnimationFrame(f); else end(t); }); })`);
  const run = panel.filter(([, x]) => x > 0 && x < 32), xs = run.map(r => r[1]);
  check('painel: quadro a quadro, sem passar do ponto', run.length > 28 && xs.every((x, i) => !i || x <= xs[i - 1]), `${run.length} quadros em ${(run.at(-1)[0] - run[0][0]).toFixed(0)} ms`);
  await page.js(`openLook(false)`);

  // ---- todos os .md do projeto, um atrás do outro: algum erro, algum bloco de fora da coluna?
  const all = execFileSync('git', ['ls-files', '-z', '*.md'], { cwd: repo, encoding: 'utf8' }).split('\0').filter(Boolean);
  let wide = [], slow = 0, slowest = '';
  for (const f of all) {
    const text = fs.readFileSync(path.join(repo, f), 'utf8'), full = path.join(repo, f);
    const r = await page.js(`(() => { const t = performance.now(); showFile({ path: ${JSON.stringify(full)}, text: ${JSON.stringify(text)} }); document.body.offsetHeight; return { ms: performance.now() - t, over: document.documentElement.scrollWidth > document.documentElement.clientWidth, n: ui.doc.children.length }; })()`);
    if (r.over || !r.n) wide.push(f);
    if (r.ms > slow) { slow = r.ms; slowest = f; }
  }
  check(`os ${all.length} .md do projeto`, !wide.length, wide.length ? 'passam da largura: ' + wide.join(', ') : `o mais demorado: ${slow.toFixed(0)} ms (${slowest})`);
  if (shots) {
    fs.mkdirSync(shots, { recursive: true });
    await page.js(`cfg.font = ''; cfg.size = 16; applyText(); toggle('files', true); openPath(${JSON.stringify(doc)})`); await page.until(`document.title === 'teste.md'`);
    for (const id of ['sepia', 'ambar', 'oled', 'cinza', 'azul', 'vidro']) { await page.js(`setTheme('${id}'); scrollTo(0, 0)`); await sleep(300); await page.shot(path.join(shots, id + '.png')); }
    await page.js(`setTheme('sepia'); openLook(true)`); await sleep(400); await page.shot(path.join(shots, 'aparencia.png'));
  }
  check('nenhum erro na página', !page.errors.filter(e => !/404/.test(e)).length, page.errors.filter(e => !/404/.test(e)).join(' | '));

  // ---- fechar
  await page.js(`send('close')`).catch(() => {});
  const gone = await Promise.race([new Promise(r => first.on('exit', r)), sleep(5000).then(() => 'preso')]);
  check('fecha e o processo sai', gone === 0, gone);
} catch (e) {
  check('teste inteiro', false, e.stack);
} finally {
  page?.close();
  if (first && first.exitCode === null) first.kill();
}
await sleep(800); // O motor solta os arquivos um instante depois.
try { fs.rmSync(work, { recursive: true, force: true }); } catch { }
console.log((bad ? `RUIM: ${bad}` : 'OK: tudo') + ` (${Math.round((performance.now() - began) / 1000)} s)`);
process.exitCode = bad ? 1 : 0;
