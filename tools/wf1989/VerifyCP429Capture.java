import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;

public class VerifyCP429Capture extends GhidraScript {
    public void run() throws Exception {
        DecompInterface di = new DecompInterface();
        if (!di.openProgram(currentProgram))
            throw new IllegalStateException("CP429 Ghidra decompiler could not initialise");
        try {
            for (String required : new String[] {"read_words", "wf89_tracker_frame", "wf89_sprite_decode", "main"}) {
                Function found = null;
                for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                    if (required.equals(f.getName())) { found = f; break; }
                }
                if (found == null) throw new IllegalStateException("Missing CP429 symbol: " + required);
                DecompileResults result = di.decompileFunction(found, 60, monitor);
                if (!result.decompileCompleted() || result.getDecompiledFunction() == null)
                    throw new IllegalStateException("CP429 decompilation failed: " + required);
            }
        } finally { di.dispose(); }
        println("SWF_CP429_SOURCE_SEQUENCE_GHIDRA_PASS");
    }
}
