"""Os sons do mod Som da partida, sem o mod: compila o trecho dele que os faz, grava cada um num .wav e mede.

  python tools/test/sons.py               uma linha por som: duração, pico, volume (LUFS), graves/agudos, estalos
  python tools/test/sons.py --pagina      também monta a página para ouvir (tools/test/bin/sons/sons.html)

RUIM: estalo no começo ou no fim, pico no teto, volume diferente dos outros, som comprido demais ou com zumbido grave.
O ouvido é do dono: isto só garante que nada está quebrado. Não toca nada e não usa a tela.
"""
import base64
import os
import re
import subprocess
import sys
import wave

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
MOD = os.path.join(HERE, '..', '..', 'mods', 'battle-sound', 'battle-sound-lv.wh.cpp')
OUT = os.path.join(HERE, 'bin', 'sons')
CLANG = r'C:\Program Files\Windhawk\Compiler'
SOUNDS = [('drop', 'Gota', 'duas gotas d’água'), ('glass', 'Vidro', 'dois toques finos de vidro'),
          ('pulse', 'Pulso', 'duas batidas macias e um brilho'), ('rise', 'Subida', 'quatro notas subindo'),
          ('marimba', 'Marimba', 'três barras de madeira'), ('sonar', 'Sonar', 'um sinal que volta duas vezes'),
          ('chord', 'Acorde', 'um acorde quente que abre e fecha'), ('call', 'Clarim', 'duas notas de metal, a chamada')]
MAIN = r'''
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <vector>
%s
int wmain(int argc, wchar_t** argv) {
    for (int i = 2; i < argc; i++) {
        const std::vector<uint8_t> wav = Wav(Make(argv[i]), 100);
        FILE* f = _wfopen((std::wstring(argv[1]) + L"\\" + argv[i] + L".wav").c_str(), L"wb");
        fwrite(wav.data(), 1, wav.size(), f);
        fclose(f);
    }
}
'''


def build():
    os.makedirs(OUT, exist_ok=True)
    with open(MOD, encoding='utf-8') as f:
        part = re.search(r'// ==sons==\n(.*?)// ==/sons==', f.read().replace('\r\n', '\n'), re.S)[1]
    source, exe = os.path.join(OUT, 'sons.cpp'), os.path.join(OUT, 'sons.exe')
    with open(source, 'w', encoding='utf-8') as f:
        f.write(MAIN % part)
    subprocess.run([CLANG + r'\bin\clang++.exe', '-std=c++23', '-O2', '-static', '-municode', '-I', 'include', '-target',
                    'x86_64-w64-mingw32', source, '-o', exe], cwd=CLANG, check=True)
    subprocess.run([exe, OUT] + [s[0] for s in SOUNDS], check=True)


def loudness(x, rate):
    """O 0,4 s mais alto, em LUFS (a curva do ouvido da BS.1770, a 48 kHz)."""
    def biquad(v, b, a):
        y, z1, z2 = np.empty_like(v), 0.0, 0.0
        for i, q in enumerate(v):
            y[i] = b[0] * q + z1
            z1, z2 = b[1] * q - a[0] * y[i] + z2, b[2] * q - a[1] * y[i]
        return y
    power = 0
    for side in x.T:
        y = biquad(side, (1.53512485958697, -2.69169618940638, 1.19839281085285), (-1.69065929318241, 0.73248077421585))
        power = power + biquad(y, (1, -2, 1), (-1.99004745483398, 0.99007225036621)) ** 2
    total = np.concatenate([[0], np.cumsum(power)])
    n = int(rate * .4)
    return -0.691 + 10 * np.log10(np.max(total[n:] - total[:-n]) / n) if len(total) > n else -100


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    build()
    bad, page = [], []
    for key, name, what in SOUNDS:
        path = os.path.join(OUT, key + '.wav')
        with wave.open(path) as f:
            rate, x = f.getframerate(), np.frombuffer(f.readframes(f.getnframes()), '<i2').reshape(-1, 2) / 32768
        heard = np.nonzero(np.abs(x).max(1) > .01)[0]
        peak, lufs = np.abs(x).max(), loudness(x, rate)
        spectrum, freq = np.abs(np.fft.rfft(x.mean(1))) ** 2, np.fft.rfftfreq(len(x), 1 / rate)
        share = lambda a, b: spectrum[(freq >= a) & (freq < b)].sum() / spectrum.sum() * 100
        jump = np.abs(np.diff(x, axis=0)).max()
        side = np.sqrt((x[:, 0] ** 2).mean() / (x[:, 1] ** 2).mean())
        wrong = [w for w, is_bad in (('pico no teto', peak > .95), ('volume diferente', abs(lufs + 16) > 1.5),
                                     ('comprido', len(x) / rate > 4), ('graves demais', share(0, 120) > 5),
                                     ('começa ou acaba com estalo', max(np.abs(x[:20]).max(), np.abs(x[-20:]).max()) > .002),
                                     ('parte sem som', np.abs(x.mean(0)).max() > .002), ('torto', not .7 < side < 1.43)) if is_bad]
        print(f'{name:8} ouve-se {(heard[-1] - heard[0]) / rate:4.2f} s de {len(x) / rate:4.2f}  pico {20 * np.log10(peak):6.1f} dB  '
              f'{lufs:6.1f} LUFS  <300 Hz {share(0, 300):3.0f}%  300-2k {share(300, 2000):3.0f}%  2-6k {share(2000, 6000):3.0f}%  '
              f'>6k {share(6000, 24000):4.1f}%  salto {jump:.2f}  esq/dir {side:.2f}  → ' + (', '.join(wrong) or 'OK'))
        bad += [name] if wrong else []
        with open(path, 'rb') as f:
            page.append((name, what, base64.b64encode(f.read()).decode()))
    print('sons: todos OK' if not bad else 'sons: RUIM em ' + ', '.join(bad))
    if '--pagina' in sys.argv:
        rows = ''.join(f'<button onclick="t(this)"><i>▶</i><b>{n}</b><span>{w}</span><audio preload="auto" src="data:audio/wav;base64,{d}">'
                       '</audio></button>' for n, w, d in page)
        target = os.path.join(OUT, 'sons.html')
        with open(target, 'w', encoding='utf-8') as f:
            f.write(PAGE.replace('@@', rows))
        print(target)
    return bool(bad)


PAGE = '''<!doctype html><html lang="pt-BR"><meta charset="utf-8"><title>Sons da partida</title>
<meta name="viewport" content="width=device-width,initial-scale=1"><style>
:root{color-scheme:dark}body{margin:0;background:#1f1f1f;color:#f3f3f3;font:14px "Segoe UI Variable Text","Segoe UI",sans-serif;padding:24px}
main{max-width:460px;margin:auto}h1{font-size:20px;font-weight:600;margin:0 0 4px}p{color:#a8a8a8;margin:0 0 16px}
button{display:grid;grid-template-columns:28px 90px 1fr;align-items:center;width:100%;height:44px;margin:0 0 6px;padding:0 12px;border:1px solid
#353535;border-radius:8px;background:#2b2b2b;color:inherit;font:inherit;text-align:left;cursor:pointer}button:hover{background:#333}
button:focus-visible{outline:2px solid #fff}button.on{border-color:#7ab8ff}i{font-style:normal;font-size:12px;color:#7ab8ff}b{font-weight:600}
span{color:#a8a8a8}</style><main><h1>Sons da partida</h1><p>Clique para ouvir. Escolha pelo nome nas configurações do mod “Som da partida (lv)”.</p>@@</main>
<script>function t(b){document.querySelectorAll('button').forEach(o=>{const a=o.querySelector('audio');a.pause();a.currentTime=0;o.classList.remove('on')});
const a=b.querySelector('audio');a.volume=.6;b.classList.add('on');a.onended=()=>b.classList.remove('on');a.play()}</script></html>'''

if __name__ == '__main__':
    sys.exit(main())
