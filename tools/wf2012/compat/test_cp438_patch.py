#!/usr/bin/env python3
"""Small fixture-only patch contract; upstream compilation tested separately."""
import pathlib, tempfile, subprocess, sys
root=pathlib.Path(__file__).parent
fixture='''            let Some(&dylib_index) = node_to_index.get(dependency) else {
                continue;
            };
            node_dependents
'''
fixture+='''        let mut dylibs = Vec::new();
        for dylib in &executable.dynamic_libraries {
            // There are some Free Software libraries bundled with touchHLE and
'''
fixture+='''            let dylib_path = fs::GuestPath::new(dylib);
'''
fixture+='''                    fs::GuestPath::new(dylib),
'''
fixture+='''                dylibs.push(dylib);
            // Otherwise, look for it in our host implementations.
'''
fixture+='''                .any(|d| d.path == dylib || d.aliases.contains(&dylib.as_str()))
'''
with tempfile.TemporaryDirectory() as tmp:
 f=pathlib.Path(tmp)/"environment.rs";f.write_text(fixture)
 r=subprocess.run([sys.executable,str(root/"patch_touchhle_loader.py"),str(f)],capture_output=True,text=True)
 assert r.returncode==0,(r.stdout,r.stderr)
 s=f.read_text()
 for marker in ["pending_dylibs.extend(dylib.dynamic_libraries.iter().cloned())",
                "if dylib_index == bin_index", "seen_dylibs.len() > 256",
                "fs::GuestPath::new(&dylib)"]:
  assert marker in s,marker
 r=subprocess.run([sys.executable,str(root/"patch_touchhle_loader.py"),str(f)],capture_output=True)
 assert r.returncode!=0, "patch must reject repeat application"
print("SWF_CP438_LOADER_PATCH_FIXTURE_PASS")
