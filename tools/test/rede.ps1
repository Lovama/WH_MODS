# Testes de comportamento da rede que antes ficavam para o dono (docs/TESTES.md), feitos sozinhos:
# janelas abertas pelo próprio shell (Win+E, Win+R, Bloco de Notas), lidas pelo COM e pelo user32, e fechadas
# no fim. Não toca nas janelas que já estavam abertas. Uma linha por teste e um resumo.
#   powershell -NoProfile -File tools/test/rede.ps1 [-Only maisnovo,reabrir,maximizar,animacao,centralizar]
# Abre janelas em primeiro plano e aperta teclas de verdade (SendInput): PC livre, ~40 s.
param([string[]]$Only = @())
[Console]::OutputEncoding = [Text.Encoding]::UTF8
. "$PSScriptRoot\livre.ps1"; if (-not $livre) { exit 1 }
Add-Type @'
using System; using System.Text; using System.Runtime.InteropServices; using System.Collections.Generic;
public static class RT {
 [StructLayout(LayoutKind.Sequential)] public struct KI { public ushort vk; public ushort sc; public uint fl; public uint t; public IntPtr x; }
 [StructLayout(LayoutKind.Explicit, Size=40)] public struct IN { [FieldOffset(0)] public uint type; [FieldOffset(8)] public KI k; }
 [DllImport("user32.dll")] static extern uint SendInput(uint n, IN[] i, int s);
 public static void Key(ushort vk, bool up){ var a = new IN[1]; a[0].type=1; a[0].k.vk=vk; a[0].k.fl = up ? 2u : 0u; if (vk==0x5B) a[0].k.fl |= 1u; SendInput(1, a, 40); }
 public static void Chord(params ushort[] ks){ foreach (var k in ks) { Key(k,false); System.Threading.Thread.Sleep(30); } Array.Reverse(ks); foreach (var k in ks) { Key(k,true); System.Threading.Thread.Sleep(30); } }
 [StructLayout(LayoutKind.Sequential)] public struct RC { public int l,t,r,b; }
 [StructLayout(LayoutKind.Sequential)] public struct MI { public int cb; public RC mon, work; public uint fl; }
 [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RC r);
 [DllImport("user32.dll")] public static extern bool IsZoomed(IntPtr h);
 [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr h);
 [DllImport("user32.dll")] public static extern IntPtr MonitorFromWindow(IntPtr h, uint f);
 [DllImport("user32.dll")] public static extern bool GetMonitorInfo(IntPtr m, ref MI i);
 [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
 [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
 [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
 [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h, out uint p);
 [DllImport("user32.dll")] public static extern bool AttachThreadInput(uint a, uint b, bool f);
 [DllImport("kernel32.dll")] public static extern uint GetCurrentThreadId();
 delegate bool EP(IntPtr h, IntPtr l);
 [DllImport("user32.dll")] static extern bool EnumWindows(EP p, IntPtr l);
 [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int n);
 [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetWindowText(IntPtr h, StringBuilder s, int n);
 public static List<IntPtr> Top(string cls){ var o=new List<IntPtr>(); EnumWindows((h,l)=>{ var sb=new StringBuilder(64); GetClassName(h,sb,64); if (sb.ToString()==cls && IsWindowVisible(h)) o.Add(h); return true; }, IntPtr.Zero); return o; }
 public static string Text(IntPtr h){ var sb=new StringBuilder(256); GetWindowText(h,sb,256); return sb.ToString(); }
 public static void Front(IntPtr h){ uint p; uint fg = GetWindowThreadProcessId(GetForegroundWindow(), out p); uint me = GetCurrentThreadId(); AttachThreadInput(me, fg, true); SetForegroundWindow(h); AttachThreadInput(me, fg, false); }
}
'@
$sh = New-Object -ComObject Shell.Application
$results = @()
function Say($name, $ok, $detail) { $script:results += [pscustomobject]@{ n = $name; ok = $ok }; "{0,-12} {1}  {2}" -f $name, $(if ($ok) { 'OK  ' } else { 'RUIM' }), $detail }
$Only = @($Only -split ',' | Where-Object { $_ })  # Pelo Bash (-File) a lista chega como um texto só.
function Want($name) { -not $Only -or ($Only -contains $name) }
function Shell-Windows { @($sh.Windows() | ForEach-Object { $_ }) }
$pastas = @(Shell-Windows).Count
function New-ExplorerWindow {
  $before = @(Shell-Windows | ForEach-Object { $_.HWND })
  [RT]::Chord(0x5B, 0x45)  # Win+E
  for ($i = 0; $i -lt 60; $i++) {
    Start-Sleep -Milliseconds 100
    $new = Shell-Windows | Where-Object { $before -notcontains $_.HWND } | Select-Object -First 1
    if ($new) { Start-Sleep -Milliseconds 800; return $new }
  }
  return $null
}
function Close-Hwnd($h) { [RT]::PostMessage([IntPtr]$h, 0x10, [IntPtr]::Zero, [IntPtr]::Zero) | Out-Null }
function Go($w, $path) { $w.Navigate2($path); for ($i = 0; $i -lt 30; $i++) { Start-Sleep -Milliseconds 100; try { if ($w.Document.Folder.Self.Path -eq $path) { break } } catch {} }; Start-Sleep -Milliseconds 600 }
$downloads = Join-Path $env:USERPROFILE 'Downloads'
$docs = [Environment]::GetFolderPath('MyDocuments')
$samples = Join-Path $env:LOCALAPPDATA 'lv-amostras'
if (-not (Test-Path $samples)) { $samples = $env:LOCALAPPDATA }

# Explorer GPU lv.8: pasta do mais novo, e de novo depois de ordenar por nome; Centralizar: Explorer maximizado.
if (Want 'maisnovo') {
  $w = New-ExplorerWindow
  if (-not $w) { Say 'maisnovo' $false 'a janela do Win+E não abriu' } else {
    $zoomed = [RT]::IsZoomed([IntPtr]$w.HWND)
    Go $w $downloads; $s1 = $w.Document.SortColumns
    $w.Document.SortColumns = 'prop:System.ItemNameDisplay;'
    Start-Sleep -Milliseconds 400
    Go $w $docs; Go $w $downloads; $s2 = $w.Document.SortColumns
    Close-Hwnd $w.HWND
    $ok1 = $s1 -like '*-System.DateModified*'; $ok2 = $s2 -like '*-System.DateModified*'
    Say 'maisnovo' ($ok1 -and $ok2) "Downloads: $s1 · depois de ordenar por nome e voltar: $s2"
    Say 'maximizar-e' $zoomed "janela do Win+E maximizada: $zoomed"
  }
  Start-Sleep -Milliseconds 800
}

# Explorer GPU lv.9: Ctrl+Shift+T reabre a pasta da janela fechada.
if (Want 'reabrir') {
  $a = New-ExplorerWindow
  if (-not $a) { Say 'reabrir' $false 'a janela do Win+E não abriu' } else {
    Go $a $samples; Close-Hwnd $a.HWND; Start-Sleep -Milliseconds 1500
    $b = New-ExplorerWindow
    $bh = $b.HWND
    [RT]::Front([IntPtr]$bh); Start-Sleep -Milliseconds 400
    [RT]::Chord(0x11, 0x10, 0x54)  # Ctrl+Shift+T
    $found = $null
    for ($i = 0; $i -lt 40 -and -not $found; $i++) {
      Start-Sleep -Milliseconds 100
      $found = Shell-Windows | Where-Object { try { $_.Document.Folder.Self.Path -eq $samples } catch { $false } } | Select-Object -First 1
    }
    $same = $found -and $found.HWND -eq $bh
    Say 'reabrir' ([bool]$found) $(if ($found) { "a pasta voltou " + $(if ($same) { 'numa aba da janela da frente' } else { 'numa janela' }) } else { 'nada voltou em 4 s' })
    # Com duas abas o Explorer GPU pergunta antes de fechar: a aba reaberta sai primeiro, com Ctrl+W.
    if ($same) { [RT]::Front([IntPtr]$bh); Start-Sleep -Milliseconds 300; [RT]::Chord(0x11, 0x57); Start-Sleep -Milliseconds 800 }
    Close-Hwnd $bh; if ($found -and -not $same) { Close-Hwnd $found.HWND }
  }
  Start-Sleep -Milliseconds 800
}

# Centralizar Novas Janelas lv.1: o Paint abre maximizado (não tela cheia). O Bloco de Notas não serve: com uma
# janela dele aberta, ele abre uma aba nela.
if (Want 'maximizar') {
  $before = [RT]::Top('MSPaintApp')
  Start-Process mspaint.exe
  $h = $null
  for ($i = 0; $i -lt 150 -and -not $h; $i++) { Start-Sleep -Milliseconds 100; $h = [RT]::Top('MSPaintApp') | Where-Object { $before -notcontains $_ } | Select-Object -First 1 }
  if (-not $h) { Say 'maximizar' $false 'o Paint não abriu' } else {
    Start-Sleep -Milliseconds 500
    $r = New-Object RT+RC; [RT]::GetWindowRect($h, [ref]$r) | Out-Null
    $mi = New-Object RT+MI; $mi.cb = 40; [RT]::GetMonitorInfo([RT]::MonitorFromWindow($h, 2), [ref]$mi) | Out-Null
    $full = $r.l -le $mi.mon.l -and $r.t -le $mi.mon.t -and $r.r -ge $mi.mon.r -and $r.b -ge $mi.mon.b -and $mi.work.b -lt $mi.mon.b
    Say 'maximizar' ([RT]::IsZoomed($h) -and -not $full) "Paint maximizado: $([RT]::IsZoomed($h)), $($r.l),$($r.t),$($r.r),$($r.b)"
    Close-Hwnd $h
  }
  Start-Sleep -Milliseconds 800
}

# Window Motion lv.9: abrir e fechar uma janela anima (o medidor grava "animação" no lv-quadros.log a cada uma),
# a ~180 fps. Abre e fecha um Paint.
if (Want 'animacao') {
  $qlog = Join-Path $env:LOCALAPPDATA 'lv-quadros.log'
  $since = if (Test-Path $qlog) { (Get-Content $qlog -Encoding UTF8).Count } else { 0 }
  $before = [RT]::Top('MSPaintApp')
  Start-Process mspaint.exe; Start-Sleep -Seconds 3
  [RT]::Top('MSPaintApp') | Where-Object { $before -notcontains $_ } | ForEach-Object { Close-Hwnd $_ }
  Start-Sleep -Seconds 2
  $lines = @(Get-Content $qlog -Encoding UTF8 | Select-Object -Skip $since | Where-Object { $_ -match 'window-motion-lv anima' })
  $fps = @($lines | ForEach-Object { if ($_ -match '\((\d+) fps\)') { [int]$Matches[1] } })
  $ok = $lines.Count -ge 1 -and @($fps | Where-Object { $_ -lt 165 }).Count -eq 0
  Say 'animacao' $ok "$($lines.Count) animação(ões) de janela, fps: $($fps -join ', ')"
}

# Centralizar lv.1: uma janela que não maximiza (Executar) abre como antes, sem maximizar.
if (Want 'centralizar') {
  $before = [RT]::Top('#32770')
  [RT]::Chord(0x5B, 0x52)  # Win+R
  $h = $null
  for ($i = 0; $i -lt 40 -and -not $h; $i++) { Start-Sleep -Milliseconds 100; $h = [RT]::Top('#32770') | Where-Object { $before -notcontains $_ } | Select-Object -First 1 }
  if (-not $h) {
    # O Executar moderno (modern-run-dialog-ui-lv) é outra janela: basta não ter maximizado a da frente.
    $fg = [RT]::GetForegroundWindow()
    Say 'centralizar' (-not [RT]::IsZoomed($fg)) "Executar (janela da frente: '$([RT]::Text($fg))') maximizado: $([RT]::IsZoomed($fg))"
    [RT]::Chord(0x1B)
  } else {
    Start-Sleep -Milliseconds 300
    Say 'centralizar' (-not [RT]::IsZoomed($h)) "Executar ('$([RT]::Text($h))') maximizado: $([RT]::IsZoomed($h))"
    Close-Hwnd $h
  }
}

Start-Sleep -Milliseconds 800
$sobra = @(Shell-Windows).Count - $pastas
if ($sobra) { Say 'limpeza' $false "$sobra pasta(s) deste teste ficaram abertas" }
Stop-Teste
$bad = @($results | Where-Object { -not $_.ok } | ForEach-Object { $_.n })
if ($bad.Count) { "rede: $($results.Count - $bad.Count) de $($results.Count) OK; RUIM: $($bad -join ', ')"; exit 1 }
if (-not $results.Count) { "rede: nenhum teste se chama $($Only -join ', ') → RUIM"; exit 1 }
"rede: todos os $($results.Count) OK"
