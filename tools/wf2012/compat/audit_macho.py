#!/usr/bin/env python3
"""Read-only LLVM Mach-O dependency report for private 2012 app and bundled libs."""
import subprocess,json,pathlib,hashlib,sys
if len(sys.argv)!=4: raise SystemExit("usage: audit_macho.py APP LIBSTDCXX LIBGCC")
files=dict(app=sys.argv[1],libstdcxx=sys.argv[2],libgcc=sys.argv[3])
out={"architecture":"armv7","files":{}}
names=["__Unwind_SjLj_Register","__Unwind_SjLj_Unregister","__Unwind_SjLj_Resume","__Unwind_SjLj_RaiseException"]
for key,path in files.items():
 p=pathlib.Path(path)
 syms=subprocess.check_output(["llvm-objdump","--macho","--syms","--arch=armv7",str(p)],text=True)
 dylibs=subprocess.check_output(["llvm-objdump","--macho","--dylibs-used","--arch=armv7",str(p)],text=True)
 imports=[];exports=[]
 for name in names:
  for line in syms.splitlines():
   fields=line.split()
   if fields and fields[-1]==name:
    (imports if "*UND*" in fields else exports).append(name)
 out["files"][key]={"sha256":hashlib.sha256(p.read_bytes()).hexdigest(),"bytes":p.stat().st_size,
       "imports":imports,"exports":exports,
       "dependencies":[line.strip().split(" (compatibility")[0] for line in dylibs.splitlines()[1:] if line.strip()]}
assert "__Unwind_SjLj_Register" in out["files"]["app"]["imports"]
assert "__Unwind_SjLj_Register" in out["files"]["libgcc"]["exports"]
assert "/usr/lib/libgcc_s.1.dylib" not in out["files"]["app"]["dependencies"]
assert "/usr/lib/libgcc_s.1.dylib" in out["files"]["libstdcxx"]["dependencies"]
print(json.dumps(out,indent=2))
