import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;

public class VerifyCP433NativeAudit extends GhidraScript {
    public void run() throws Exception {
        DecompInterface d = new DecompInterface();
        if (!d.openProgram(currentProgram))
            throw new IllegalStateException("CP433 native audit binary import failed");
        try {
            for (String name : new String[]{"wf_native_pair_scan", "wf_native_pair_audit_tick"}) {
                Function f = null;
                for (Function it : currentProgram.getFunctionManager().getFunctions(true))
                    if (it.getName().equals(name)) { f = it; break; }
                if (f == null) throw new IllegalStateException("Missing native audit: " + name);
                DecompileResults result = d.decompileFunction(f, 60, monitor);
                if (!result.decompileCompleted() || result.getDecompiledFunction() == null)
                    throw new IllegalStateException("Native pair audit decompilation failed: " + name);
            }
        } finally { d.dispose(); }
        println("SWF_CP433_NATIVE_AUDIT_GHIDRA_PASS");
    }
}
