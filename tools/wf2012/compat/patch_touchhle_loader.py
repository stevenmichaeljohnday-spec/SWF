#!/usr/bin/env python3
"""CP438: enable transitive loading of original guest Mach-O libraries.

Pinned upstream touchHLE commit: ca1de89c578e79746f33c1332e28efd106c334ba.
This changes emulator loader only; the game and bundled dylibs remain unmodified.
"""
from pathlib import Path
import sys
src=Path(sys.argv[1] if len(sys.argv)>1 else "src/environment.rs")
s=src.read_text()
changes=[
(
"""        let mut dylibs = Vec::new();
        for dylib in &executable.dynamic_libraries {
            // There are some Free Software libraries bundled with touchHLE and""",
"""        // Follow dependencies of bundled Mach-O libraries transitively.
        // libstdc++ may require libgcc even when the game does not list it.
        let mut dylibs = Vec::new();
        let mut pending_dylibs: VecDeque<String> = executable.dynamic_libraries.iter().cloned().collect();
        let mut seen_dylibs = HashSet::new();
        while let Some(dylib) = pending_dylibs.pop_front() {
            if !seen_dylibs.insert(dylib.clone()) { continue; }
            if seen_dylibs.len() > 256 { return Err("Excessive Mach-O dependency count".into()); }
            // There are some Free Software libraries bundled with touchHLE and"""
),
(
"                    fs::GuestPath::new(dylib),",
"                    fs::GuestPath::new(&dylib),"
),
(
"            let dylib_path = fs::GuestPath::new(dylib);",
"            let dylib_path = fs::GuestPath::new(&dylib);"
),
(
"""                dylibs.push(dylib);
            // Otherwise, look for it in our host implementations.""",
"""                pending_dylibs.extend(dylib.dynamic_libraries.iter().cloned());
                dylibs.push(dylib);
            // Otherwise, look for it in our host implementations."""
),
(
"                .any(|d| d.path == dylib || d.aliases.contains(&dylib.as_str()))",
"                .any(|d| d.path == dylib.as_str() || d.aliases.contains(&dylib.as_str()))"
),
(
"""            let Some(&dylib_index) = node_to_index.get(dependency) else {
                continue;
            };
            node_dependents""",
"""            let Some(&dylib_index) = node_to_index.get(dependency) else {
                continue;
            };
            if dylib_index == bin_index { continue; }
            node_dependents"""
)
]
for old,new in changes:
    assert s.count(old)==1, "Upstream changed or already patched: "+old[:75]
    s=s.replace(old,new,1)
src.write_text(s)
print("SWF_CP438_TRANSITIVE_DYLIB_PATCH_APPLIED")
