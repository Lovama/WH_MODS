# Os volumes por programa: saída, estado (1 = tocando), pid, nome, %, mudo (0 ou 1). Usado por avisos.py.
Add-Type -TypeDefinition @"
using System;using System.Collections.Generic;using System.Runtime.InteropServices;
public class Au{
[ComImport,Guid("A95664D2-9614-4F35-A746-DE8DB63617E6"),InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]public interface E{[PreserveSig]int EnumAudioEndpoints(int f,int m,out Cl c);[PreserveSig]int GetDefault(int f,int r,out D d);}
[ComImport,Guid("0BD7A1BE-7A1A-44DB-8397-CC5392387B5E"),InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]public interface Cl{int GetCount(out uint n);int Item(uint i,out D d);}
[ComImport,Guid("D666063F-1587-4E43-81F1-B948E807363F"),InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]public interface D{int Activate([MarshalAs(UnmanagedType.LPStruct)]Guid g,int c,IntPtr p,[MarshalAs(UnmanagedType.IUnknown)]out object o);int Props(int a,out IntPtr p);int GetId([MarshalAs(UnmanagedType.LPWStr)]out string s);}
[ComImport,Guid("77AA99A0-1BD6-484F-8BC7-2C654C9A9B6F"),InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]public interface M{int a();int b();int GetSessionEnumerator(out S s);}
[ComImport,Guid("E2F5BB11-0570-40CA-ACDD-3AA01277DEE8"),InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]public interface S{int GetCount(out int n);int GetSession(int i,[MarshalAs(UnmanagedType.IUnknown)]out object c);}
[ComImport,Guid("bfb7ff88-7239-4fc9-8fa2-07c950be9c6d"),InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]public interface C2{int GetState(out int s);int b([MarshalAs(UnmanagedType.LPWStr)]out string n);int c();int d();int e();int f();int g();int h();int i();int GetId([MarshalAs(UnmanagedType.LPWStr)]out string s);int GetInst([MarshalAs(UnmanagedType.LPWStr)]out string s);int GetPid(out uint p);}
[ComImport,Guid("87CE5498-68D6-44E5-9215-6DA47EF883D8"),InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]public interface V{int Set(float v,IntPtr c);int Get(out float v);int SetM(int m,IntPtr c);int GetM(out int m);}
public static List<string> L(){var r=new List<string>();var e=(E)Activator.CreateInstance(Type.GetTypeFromCLSID(new Guid("BCDE0395-E52F-467C-8E3D-C4579291692E")));Cl c;e.EnumAudioEndpoints(0,1,out c);uint n;c.GetCount(out n);for(uint i=0;i<n;i++){D d;c.Item(i,out d);object o;d.Activate(typeof(M).GUID,23,IntPtr.Zero,out o);S s;((M)o).GetSessionEnumerator(out s);int k;s.GetCount(out k);for(int j=0;j<k;j++){object q;s.GetSession(j,out q);var z=(C2)q;int st;uint p;z.GetState(out st);z.GetPid(out p);float v;((V)q).Get(out v);int mu;((V)q).GetM(out mu);string nm="";try{nm=System.Diagnostics.Process.GetProcessById((int)p).ProcessName;}catch{}r.Add("saida "+i+" estado "+st+" pid "+p+" "+nm+" "+(v*100).ToString("0")+" mudo "+mu);}}return r;}}
"@
[Au]::L()
