// Os temas prontos e a conta do contraste.
//
// De onde vêm as escolhas (pesquisa de 22/12/2026, docs/ai/lv-leitor.md):
// - em fundo escuro, texto amarelado cansou menos e vermelho cansou mais (Sensors 2024, PMC11175232): textos quentes,
//   nenhum texto vermelho, nem nos avisos;
// - contraste do texto perto de 10: bem acima dos 7 do WCAG AAA e metade do preto no branco (21), que ofusca no escuro.
//   O teto é uma escolha nossa, não uma medida de estudo.
const THEMES = [
  { id: 'sepia', name: 'Sépia escura', bg: '#1a1510', fg: '#d6c4a1', h: '#e0cda3', bold: '#e4d3b0', link: '#d9a55c', quote: '#b5a482',
    code: '#cfbd98', codebg: '#241d16', border: '#43382b', mark: '#5c4418', ck: '#d6a35f', cs: '#a8b07c', cc: '#968769', cn: '#cda47f' },
  { id: 'ambar', name: 'Âmbar', bg: '#12100c', fg: '#d2b877', h: '#dcc382', bold: '#dfc88c', link: '#d99a45', quote: '#b09a63',
    code: '#c9b277', codebg: '#1c1912', border: '#3b3423', mark: '#54400f', ck: '#d49a4a', cs: '#a9ab63', cc: '#95865c', cn: '#c99f62' },
  { id: 'oled', name: 'Preto OLED', bg: '#000000', fg: '#b8b4ac', h: '#c9c4b9', bold: '#cbc7be', link: '#c2a064', quote: '#98948b',
    code: '#b3aea3', codebg: '#0d0d0c', border: '#2e2d2a', mark: '#4a3a12', ck: '#bf9a62', cs: '#94a27a', cc: '#7f7b72', cn: '#b3937a' },
  { id: 'cinza', name: 'Cinza-escuro', bg: '#202020', fg: '#d2cfc8', h: '#dedbd3', bold: '#e0ddd6', link: '#d3ae72', quote: '#b0ada6',
    code: '#cbc7bd', codebg: '#292928', border: '#454442', mark: '#5a481f', ck: '#d2a86c', cs: '#a5b48a', cc: '#969288', cn: '#c9a68c' },
  { id: 'azul', name: 'Azul-noite', bg: '#10161f', fg: '#bcc6d4', h: '#cbd4e0', bold: '#ced7e3', link: '#d0ad75', quote: '#98a4b5',
    code: '#b5c0cf', codebg: '#182029', border: '#313c4a', mark: '#4d4322', ck: '#cfa86e', cs: '#94b096', cc: '#7f8b9b', cn: '#c0a58e' },
  { id: 'vidro', name: 'Vidro ao vivo', bg: '#161616', fg: '#d4d2cd', h: '#dfddd7', bold: '#e0ded9', link: '#d3b07a', quote: '#b3b1ab',
    code: '#cdcac3', codebg: '#222222', border: '#4a4946', mark: '#5a481f', ck: '#d2aa70', cs: '#a8b68e', cc: '#9c988f', cn: '#caa990',
    glass: true, veil: 80 },
];
const COLORS = [
  ['bg', 'Fundo'], ['fg', 'Texto'], ['h', 'Títulos'], ['bold', 'Negrito'], ['link', 'Links e destaques'], ['quote', 'Citações'],
  ['border', 'Linhas e tabelas'], ['mark', 'Marca-texto'], ['codebg', 'Fundo do código'], ['code', 'Código'],
  ['ck', 'Código: palavras'], ['cs', 'Código: textos'], ['cn', 'Código: números'], ['cc', 'Código: comentários'],
];
const DEFAULTS = { theme: 'sepia', mine: [], font: '', mono: '', size: 16, lead: 1.65, col: 70, gap: 1, dim: 0, img: 75, pause: true,
  files: false, outline: true };

const luminance = hex => {
  const [r, g, b] = [1, 3, 5].map(i => {
    const c = parseInt(hex.slice(i, i + 2), 16) / 255;
    return c <= .04045 ? c / 12.92 : ((c + .055) / 1.055) ** 2.4;
  });
  return .2126 * r + .7152 * g + .0722 * b;
};
const contrast = (a, b) => {
  const [x, y] = [luminance(a), luminance(b)].sort((m, n) => n - m);
  return (x + .05) / (y + .05);
};
// O que dizer da combinação, do ponto de vista de quem lê no escuro. [ruim?, texto]
function verdict(t) {
  const c = contrast(t.fg, t.bg), n = c.toFixed(1).replace('.', ',');
  const weak = COLORS.filter(([k]) => ['h', 'bold', 'link', 'quote'].includes(k) && contrast(t[k], t.bg) < 4.5)
    .concat(COLORS.filter(([k]) => ['code', 'ck', 'cs', 'cn', 'cc'].includes(k) && contrast(t[k], t.codebg) < 4.5));
  if (luminance(t.bg) > .08) return [true, `Fundo claro demais para um quarto escuro. Contraste ${n}.`];
  if (c < 7) return [true, `Contraste ${n}: baixo, os olhos fazem força. Bom é de 7 a 13.`];
  if (c > 13.5) return [true, `Contraste ${n}: alto, o texto brilha no escuro. Bom é de 7 a 13.`];
  if (weak.length) return [true, `Difícil de ler: ${weak.map(w => w[1].toLowerCase()).join(', ')}.`];
  return [false, `Contraste ${n}: confortável no escuro.`];
}
if (typeof module !== 'undefined') module.exports = { THEMES, COLORS, DEFAULTS, contrast, luminance, verdict };
