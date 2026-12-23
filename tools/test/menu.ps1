# O menu de contexto numa pasta de teste, sem mouse nem teclado: a janela fica fora do monitor (-4200, 200) e o menu recebe as
# teclas por mensagem (ele aparece na beira da tela por um instante). Só começa com o PC parado há 1 min.
#   powershell -NoProfile -File tools/test/menu.ps1 [-Vezes 5]        tempo até o menu aparecer (fundo, arquivo, pasta, vários)
#   ... -Segura <s>    deixa um menu aberto até ele fechar sozinho, no máximo s segundos: instalar o mod nesse tempo (P-062)
#   ... -Protegida     "Novo > Pasta" numa pasta que recusa: a janela do Windows avisa (e é fechada)
param([int]$Vezes = 5, [int]$Segura, [switch]$Protegida)
[Console]::OutputEncoding = [Text.Encoding]::UTF8
Add-Type -TypeDefinition (((Get-Content "$PSScriptRoot\janelas-fundo.ps1" -Raw -Encoding UTF8) -split 'Add-Type @"\r?\n')[1] -split '\r?\n"@')[0]
Add-Type @'
using System; using System.Collections.Generic; using System.Runtime.InteropServices; using System.Text;
public static class MM {
 delegate bool Each(IntPtr h, IntPtr l);
 [DllImport("user32.dll")] static extern bool EnumWindows(Each f, IntPtr l);
 [DllImport("user32.dll")] static extern bool EnumChildWindows(IntPtr p, Each f, IntPtr l);
 [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int n);
 [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetWindowText(IntPtr h, StringBuilder s, int n);
 [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
 [DllImport("user32.dll")] public static extern bool PostMessageW(IntPtr h, uint m, IntPtr w, IntPtr l);
 public static string Class(IntPtr h){ var s = new StringBuilder(80); GetClassName(h, s, 80); return s.ToString(); }
 public static string Text(IntPtr h){ var s = new StringBuilder(200); GetWindowText(h, s, 200); return s.ToString(); }
 [StructLayout(LayoutKind.Sequential)] struct RC { public int l, t, r, b; }
 [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out RC r);
 [DllImport("user32.dll")] static extern IntPtr GetWindow(IntPtr h, uint c);
 public static int Height(IntPtr h){ RC r; GetWindowRect(h, out r); return r.b - r.t; }
 // A janela que o Windows abre quando a pasta recusa: uma caixa, ou a da cópia de arquivos.
 public static IntPtr Dialog(){ var d = Tops("#32770"); d.AddRange(Tops("OperationStatusWindow")); return d.Count > 0 ? d[0] : IntPtr.Zero; }
 public static List<IntPtr> Tops(string cls){ var r = new List<IntPtr>(); EnumWindows((h, l) => { if (IsWindowVisible(h) && Class(h) == cls) r.Add(h); return true; }, IntPtr.Zero); return r; }
 public static IntPtr Child(IntPtr p, string cls){ IntPtr r = IntPtr.Zero; EnumChildWindows(p, (h, l) => { if (r == IntPtr.Zero && Class(h) == cls) r = h; return r == IntPtr.Zero; }, IntPtr.Zero); return r; }
}
'@
if ([JF]::Idle() -lt 60 -and -not $env:LV_TESTE_JA) { 'menu: o PC está em uso; tente com ele parado há 1 min'; exit 1 }
python "$PSScriptRoot\tela.py" acordar
$dir = "$env:TEMP\lv-menu"
if ($Protegida) {
$dir = "$env:TEMP\lv-menu-fechada"  # Uma pasta que recusa arquivos novos (com o UAC desligado, Arquivos de Programas aceita).
New-Item -ItemType Directory $dir -Force | Out-Null; icacls $dir /deny "${env:USERNAME}:(WD,AD)" | Out-Null
} else {
Remove-Item $dir -Recurse -Force -ErrorAction SilentlyContinue; New-Item -ItemType Directory "$dir\pasta" | Out-Null
foreach ($i in 1..5) { [IO.File]::WriteAllText("$dir\texto $i.txt", 'x') }
}
$sh = New-Object -ComObject Shell.Application; $app = $sh.Windows().Item([uint32]8).Document.Application
$front = [JF]::GetForegroundWindow(); $before = @($sh.Windows() | ForEach-Object { $_.HWND })
$app.ShellExecute($dir, '', '', 'explore', 7); $new = $null
for ($t = 0; $t -lt 60 -and -not $new; $t++) { Start-Sleep -Milliseconds 100; $new = $sh.Windows() | Where-Object { $before -notcontains $_.HWND } | Select-Object -First 1 }
if (-not $new) { 'a janela não abriu'; exit 1 }
$h = [IntPtr]$new.HWND; Start-Sleep -Milliseconds 300
[JF]::Away($h, 1200, 700); [JF]::SwitchToThisWindow($front, $true); Start-Sleep -Milliseconds 1500
$view = [MM]::Child($h, 'SHELLDLL_DefView'); $bad = 0
function Open {
  $w = [Diagnostics.Stopwatch]::StartNew()
  [MM]::PostMessageW($view, 0x7B, $view, [IntPtr]-1) | Out-Null
  while ($w.ElapsedMilliseconds -lt 5000) { $p = [MM]::Tops('ContextMenuLvPopup'); if ($p.Count) { return @($p[0], $w.ElapsedMilliseconds) }; Start-Sleep -Milliseconds 1 }
  return @([IntPtr]::Zero, -1)
}
function Key([IntPtr]$to, [int]$vk) { [MM]::PostMessageW($to, 0x100, [IntPtr]$vk, [IntPtr]1) | Out-Null }
function Cancel([IntPtr]$box) {  # Esta janela do Windows não fecha por mensagem: só pelo botão.
  Add-Type -AssemblyName UIAutomationClient, UIAutomationTypes
  $A = [Windows.Automation.AutomationElement]; $button = New-Object Windows.Automation.PropertyCondition($A::ControlTypeProperty, [Windows.Automation.ControlType]::Button)
  $A::FromHandle($box).FindAll('Descendants', $button) | Where-Object { $_.Current.Name -match '^Cancel' } | ForEach-Object { $_.GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke() }
}
function Gone { foreach ($i in 1..100) { if (-not [MM]::Tops('ContextMenuLvPopup').Count) { return $true }; Start-Sleep -Milliseconds 20 }; return $false }
try {
  $doc = $new.Document
  if ($Protegida) {
    $m = Open; Start-Sleep -Milliseconds 400; $made = $false
    # O submenu Novo é o de 353 px (10 linhas e um separador, a 100%): a seta para a direita só abre submenus.
    foreach ($i in 1..30) {
      Key $m[0] 0x28; Start-Sleep -Milliseconds 60; Key $m[0] 0x27; Start-Sleep -Milliseconds 220
      $n = [MM]::Tops('ContextMenuLvPopup'); if (-not $n.Count) { break }
      if ($n.Count -eq 1) { continue }
      if ([MM]::Height($n[0]) -eq 353) { Key $m[0] 0x0D; $made = $true; break }
      Key $m[0] 0x25; Start-Sleep -Milliseconds 220
    }
    if (-not $made) { 'não achei o Novo'; $bad++; Key $m[0] 0x1B }
    else {
      for ($t = 0; $t -lt 40 -and -not ($ask = [MM]::Dialog()).ToInt64(); $t++) { Start-Sleep -Milliseconds 100 }
      if ($ask.ToInt64()) { "o Windows perguntou: '$([MM]::Text($ask))' ($([MM]::Class($ask)))"; Cancel $ask } else { 'nenhum pedido na tela'; $bad++ }
      Start-Sleep -Milliseconds 1200
      if ([MM]::Dialog().ToInt64()) { 'o pedido não fechou'; $bad++ }
      if (Test-Path "$dir\Nova pasta") { 'criou a pasta sem pedir'; $bad++ }
    }
    Gone | Out-Null
  } elseif ($Segura) {
    $m = Open; Start-Sleep -Milliseconds 500; "menu aberto: $($m[0]) em $($m[1]) ms"
    $pid0 = (Get-Process explorer | Sort-Object StartTime | Select-Object -First 1).Id
    for ($t = 0; $t -lt $Segura * 10 -and [MM]::Tops('ContextMenuLvPopup').Count; $t++) { Start-Sleep -Milliseconds 100 }
    "ficou aberto $($t / 10) s"; Start-Sleep 5
    $left = [MM]::Tops('ContextMenuLvPopup').Count; $same = [bool](Get-Process -Id $pid0 -ErrorAction SilentlyContinue)
    if ($left) { $bad++ }; if (-not $same) { $bad++ }
    "menus na tela depois: $left · o mesmo Explorer: $same"
    $m = Open; "e abre de novo em $($m[1]) ms"; if ($m[1] -lt 0) { $bad++ }; Key $m[0] 0x1B; Gone | Out-Null
  } else {
    $items = @($doc.Folder.Items()); $file = $items | Where-Object { -not $_.IsFolder } | Select-Object -First 1
    $folder = $items | Where-Object { $_.IsFolder } | Select-Object -First 1
    foreach ($case in 'fundo', 'arquivo', 'pasta', 'vários') {
      $ms = foreach ($i in 1..$Vezes) {
        if ($case -eq 'fundo') { foreach ($x in $items) { $doc.SelectItem($x, 0) } }
        elseif ($case -eq 'arquivo') { $doc.SelectItem($file, 29) }
        elseif ($case -eq 'pasta') { $doc.SelectItem($folder, 29) }
        else { foreach ($x in $items) { $doc.SelectItem($x, 1) } }
        Start-Sleep -Milliseconds 150
        $m = Open; $m[1]; Start-Sleep -Milliseconds 250; Key $m[0] 0x1B
        if (-not (Gone)) { $bad++; "não fechou" }
        Start-Sleep -Milliseconds 150
      }
      if ($ms -contains -1) { $bad++ }
      '{0,-8} {1} ms' -f $case, ($ms -join ' ')
    }
  }
} finally {
  $new.Quit()
  if ($Protegida) { icacls $dir /remove:d $env:USERNAME | Out-Null; Remove-Item $dir -Recurse -Force }
}
if ($bad) { "menu → RUIM ($bad)"; exit 1 } else { 'menu → OK' }
