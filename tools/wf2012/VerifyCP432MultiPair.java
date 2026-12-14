import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;

public class VerifyCP432MultiPair extends GhidraScript {
    public void run() throws Exception {
        DecompInterface d = new DecompInterface();
        if (!d.openProgram(currentProgram))
            throw new IllegalStateException("CP432 decompiler could not open native lab binary");
        try {
            for (String name : new String[]{
                    "wf2012_pair_live_reset",
                    "wf2012_pair_live_observe",
                    "wf2012_pair_live_pose", "occupied", "valid"
            }) {
                Function found = null;
                for (Function f : currentProgram.getFunctionManager().getFunctions(true))
                    if (f.getName().equals(name)) { found = f; break; }
                if (found == null)
                    throw new IllegalStateException("CP432 missing native function " + name);
                DecompileResults r = d.decompileFunction(found, 60, monitor);
                if (!r.decompileCompleted() || r.getDecompiledFunction() == null)
                    throw new IllegalStateException("CP432 decompilation failed for " + name);
            }
        } finally { d.dispose(); }
        println("SWF_CP432_MULTI_PAIR_GHIDRA_PASS");
    }
}
