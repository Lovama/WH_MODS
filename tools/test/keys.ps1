# keys.ps1 "win+v" "down" "enter" ... (SendInput)
param([string[]]$Seq, [int]$Gap = 250)
. "$PSScriptRoot\livre.ps1"; if (-not $livre) { exit 1 }
Add-Type @'
using System; using System.Runtime.InteropServices;
public static class KK {
 [StructLayout(LayoutKind.Sequential)] public struct KI { public ushort vk; public ushort sc; public uint fl; public uint t; public IntPtr x; }
 [StructLayout(LayoutKind.Explicit, Size=40)] public struct IN { [FieldOffset(0)] public uint type; [FieldOffset(8)] public KI k; }
 [DllImport("user32.dll")] public static extern uint SendInput(uint n, IN[] i, int s);
 public static void Key(ushort vk, bool up){ var a = new IN[1]; a[0].type=1; a[0].k.vk=vk; a[0].k.fl = up ? 2u : 0u; if (vk==0x5B||vk==0x25||vk==0x26||vk==0x27||vk==0x28||vk==0x2E) a[0].k.fl |= 1u; SendInput(1, a, 40); }
 [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
 [DllImport("user32.dll", CharSet=CharSet.Unicode)] public static extern int GetWindowText(IntPtr h, System.Text.StringBuilder s, int n);
 [DllImport("user32.dll", CharSet=CharSet.Unicode)] public static extern int GetClassName(IntPtr h, System.Text.StringBuilder s, int n);
}
'@
$map = @{ win=0x5B; ctrl=0x11; shift=0x10; alt=0x12; v=0x56; p=0x50; z=0x5A; down=0x28; up=0x26; enter=0x0D; esc=0x1B; del=0x2E; escape=0x1B; tab=0x09; space=0x20; left=0x25; right=0x27; apps=0x5D }
# Trava (P-018: um teste desligou o PC do dono): com o cartão Desligar na frente, só com %LOCALAPPDATA%\lv-power-dry
# mexido há menos de 1 minuto (o cartão então só registra no log).
function Assert-NotPower {
  $h = [KK]::GetForegroundWindow(); $c = New-Object Text.StringBuilder 64; $n = New-Object Text.StringBuilder 64
  [KK]::GetClassName($h, $c, 64) | Out-Null; [KK]::GetWindowText($h, $n, 64) | Out-Null
  if ("$c" -ne "LvConvertTool" -or "$n" -ne "Desligar") { return }
  $dry = Get-Item "$env:LOCALAPPDATA\lv-power-dry" -ErrorAction SilentlyContinue
  if (-not $dry -or $dry.LastWriteTime -lt (Get-Date).AddMinutes(-1)) { throw "cartao Desligar de verdade na frente: nenhuma tecla enviada (P-018)" }
}
foreach ($s in $Seq) {
  if ($s -like "sleep:*") { Start-Sleep -Milliseconds ([int]$s.Substring(6)); continue }
  if ($s -eq "fg") { $sb = New-Object System.Text.StringBuilder 64; [KK]::GetClassName([KK]::GetForegroundWindow(), $sb, 64) | Out-Null; "primeiro plano: $sb"; continue }
  Assert-NotPower
  $ks = $s.Split('+') | ForEach-Object { if ($map.ContainsKey($_)) { [uint16]$map[$_] } elseif ($_ -match '^[a-z0-9]$') { [uint16][char]$_.ToUpper() } elseif ($_ -match '^f([1-9]|1[0-2])$') { [uint16](0x6F + [int]$_.Substring(1)) } else { throw "tecla desconhecida: $_" } }
  foreach ($k in $ks) { [KK]::Key($k, $false); Start-Sleep -Milliseconds 30 }
  [array]::Reverse($ks); foreach ($k in $ks) { [KK]::Key($k, $true); Start-Sleep -Milliseconds 30 }
  Start-Sleep -Milliseconds $Gap
}
Stop-Teste
