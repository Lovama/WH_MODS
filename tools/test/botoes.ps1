# Os botões da barra e onde estão (a barra precisa estar na tela). Usado por avisos.py.
Add-Type -AssemblyName UIAutomationClient,UIAutomationTypes
Add-Type 'using System;using System.Runtime.InteropServices;public class W{[DllImport("user32.dll",CharSet=CharSet.Unicode)]public static extern IntPtr FindWindowW(string a,string b);}'
$A=[System.Windows.Automation.AutomationElement]; $t=$A::FromHandle([W]::FindWindowW('Shell_TrayWnd',$null))
$w=[System.Windows.Automation.TreeWalker]::RawViewWalker; $script:n=0
function Go($e,$d){ if($d -gt 9 -or $script:n -gt 300){return}; $c=$w.GetFirstChild($e); while($c){ $script:n++; $i=$c.Current; if($i.AutomationId -like 'Appid*'){ ('  '*$d)+$i.ClassName+' | '+$i.AutomationId+' | '+$i.BoundingRectangle }; Go $c ($d+1); $c=$w.GetNextSibling($c) } }
Go $t 0; "nos: $script:n"
