# A pergunta "Fechar N abas?" do Explorer GPU, fora da tela: abre uma pasta, uma 2a aba, manda fechar (WM_SYSCOMMAND: um WM_CLOSE postado
# o Explorer trata como fechar a aba) e segura a pergunta aberta; no fim responde "Fechar abas".
#   powershell -NoProfile -File tools/test/abas.ps1 [-Segura <s>]   com -Segura 100, instalar o mod nesse tempo: a pergunta tem de sumir sozinha
param([int]$Segura = 2)
$t = $PSScriptRoot
Add-Type -TypeDefinition (((Get-Content "$t\janelas-fundo.ps1" -Raw -Encoding UTF8) -split 'Add-Type @"\r?\n')[1] -split '\r?\n"@')[0]
Add-Type @"
using System;using System.Runtime.InteropServices;using System.Text;using System.Collections.Generic;
public class AB{public delegate bool P(IntPtr h,IntPtr l);[DllImport("user32")]static extern bool EnumChildWindows(IntPtr a,P p,IntPtr l);[DllImport("user32",CharSet=CharSet.Unicode)]static extern int GetClassNameW(IntPtr h,StringBuilder s,int n);
[DllImport("user32")]public static extern bool IsWindow(IntPtr h);
[DllImport("user32")]static extern bool EnumWindows(P p,IntPtr l);[DllImport("user32")]static extern IntPtr GetWindow(IntPtr h,uint c);[DllImport("user32")]static extern bool IsWindowVisible(IntPtr h);[DllImport("user32",CharSet=CharSet.Unicode)]static extern int GetWindowTextW(IntPtr h,StringBuilder s,int n);[DllImport("user32")]static extern uint GetWindowThreadProcessId(IntPtr h,out uint p);
public static string Owned(IntPtr f){var o="";uint me;GetWindowThreadProcessId(f,out me);EnumWindows((h,l)=>{uint p;GetWindowThreadProcessId(h,out p);if(IsWindowVisible(h)&&(p==me)&&(GetWindow(h,4)==f||h==f)){var s=new StringBuilder(99);GetClassNameW(h,s,99);var t=new StringBuilder(99);GetWindowTextW(h,t,99);o+=" ["+s+"|"+t+"]";}return true;},IntPtr.Zero);return o;}
public static string Kids(IntPtr f){var d=new SortedDictionary<string,int>();EnumChildWindows(f,(h,l)=>{var s=new StringBuilder(99);GetClassNameW(h,s,99);int k;d.TryGetValue(s.ToString(),out k);d[s.ToString()]=k+1;return true;},IntPtr.Zero);return string.Join(", ",d);}
[DllImport("user32",CharSet=CharSet.Unicode)]static extern IntPtr FindWindowExW(IntPtr a,IntPtr b,string c,string t);[DllImport("user32")]static extern bool PostMessageW(IntPtr h,uint m,IntPtr w,IntPtr l);
public static void All(IntPtr f){IntPtr q=FindWindowExW(f,IntPtr.Zero,"ExplorerGpuLvCloseSheet",null);if(q!=IntPtr.Zero){PostMessageW(q,0x100,(IntPtr)0x25,(IntPtr)1);PostMessageW(q,0x100,(IntPtr)0x0D,(IntPtr)1);}}
public static int N(IntPtr f,string c){int n=0;EnumChildWindows(f,(h,l)=>{var s=new StringBuilder(99);GetClassNameW(h,s,99);if(s.ToString()==c)n++;return true;},IntPtr.Zero);return n;}}
"@
if ([JF]::Idle() -lt 60 -and -not $env:LV_TESTE_JA) { 'abas: o PC está em uso; tente com ele parado há 1 min'; exit 1 }
$sh = New-Object -ComObject Shell.Application; $app = $sh.Windows().Item([uint32]8).Document.Application
$front = [JF]::GetForegroundWindow(); $before = @($sh.Windows() | ForEach-Object { $_.HWND })
$app.ShellExecute('C:\Windows\Media', '', '', 'explore', 7); $new = $null
for ($i = 0; $i -lt 60 -and -not $new; $i++) { Start-Sleep -Milliseconds 100; $new = $sh.Windows() | Where-Object { $before -notcontains $_.HWND } | Select-Object -First 1 }
$h = [IntPtr]$new.HWND; Start-Sleep -Milliseconds 300; [JF]::Away($h, 1200, 700); [JF]::SwitchToThisWindow($front, $true); Start-Sleep -Milliseconds 1200
[JF]::PostMessage($h, 0x111, [IntPtr]0xA21B, [IntPtr]::Zero) | Out-Null; Start-Sleep -Milliseconds 1800
"abas: $([AB]::N($h, 'ShellTabWindowClass'))"
[JF]::PostMessage($h, 0x112, [IntPtr]0xF060, [IntPtr]::Zero) | Out-Null
$c = [Diagnostics.Stopwatch]::StartNew(); $seen = -1
while ($c.ElapsedMilliseconds -lt 3000) { $k = [AB]::N($h, 'ExplorerGpuLvCloseSheet'); $alive = [AB]::IsWindow($h); if ("$k$alive" -ne $seen) { "  $($c.ElapsedMilliseconds) ms: pergunta $k, janela $alive"; $seen = "$k$alive" }; if ($k) { break }; Start-Sleep -Milliseconds 20 }
"donas: $([AB]::Owned($h))"
$w = [Diagnostics.Stopwatch]::StartNew(); while ($w.Elapsed.TotalSeconds -lt $Segura -and [AB]::N($h, 'ExplorerGpuLvCloseSheet')) { Start-Sleep -Milliseconds 100 }
"a pergunta ficou {0:n1} s; a janela continua: {1}" -f $w.Elapsed.TotalSeconds, [AB]::IsWindow($h)
Start-Sleep 2; $e = Get-Process explorer | Sort-Object StartTime | Select-Object -First 1; "explorer $($e.Id)"
if ([AB]::IsWindow($h)) { [JF]::PostMessage($h, 0x112, [IntPtr]0xF060, [IntPtr]::Zero) | Out-Null; Start-Sleep -Milliseconds 700
"fechar de novo: pergunta $([AB]::N($h, 'ExplorerGpuLvCloseSheet'))"; [AB]::All($h); Start-Sleep -Milliseconds 900; "janela ainda aberta: $([AB]::IsWindow($h))" }
