import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;

public class VerifyCP428Tracker extends GhidraScript {
    public void run() throws Exception {
        DecompInterface decompiler = new DecompInterface();
        if (!decompiler.openProgram(currentProgram))
            throw new IllegalStateException("Ghidra decompiler cannot open CP428 binary");
        try {
            for (String name : new String[] {
                    "wf89_tracker_init", "wf89_tracker_frame", "wf89_sprite_decode"
            }) {
                Function target = null;
                for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                    if (name.equals(f.getName())) { target = f; break; }
                }
                if (target == null)
                    throw new IllegalStateException("CP428 missing native function " + name);
                DecompileResults result = decompiler.decompileFunction(target, 60, monitor);
                if (!result.decompileCompleted() || result.getDecompiledFunction() == null)
                    throw new IllegalStateException("CP428 decompilation failed for " + name);
            }
        } finally {
            decompiler.dispose();
        }
        println("SWF_CP428_TRACKER_GHIDRA_PASS");
    }
}
