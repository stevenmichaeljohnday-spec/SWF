import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;

/** CP430 binary analysis: original-format RAM reader and provisional tracker. */
public class VerifyCP430ReviewQueue extends GhidraScript {
    public void run() throws Exception {
        DecompInterface di = new DecompInterface();
        if (!di.openProgram(currentProgram))
            throw new IllegalStateException("Ghidra could not initialise CP430 decompiler");
        try {
            for (String symbol : new String[] {
                    "read_words", "wf89_tracker_frame", "wf89_sprite_decode", "main"
            }) {
                Function fn = null;
                for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                    if (symbol.equals(f.getName())) { fn = f; break; }
                }
                if (fn == null)
                    throw new IllegalStateException("Missing CP430 native function: " + symbol);
                DecompileResults result = di.decompileFunction(fn, 60, monitor);
                if (!result.decompileCompleted() || result.getDecompiledFunction() == null)
                    throw new IllegalStateException("CP430 decompiler failure: " + symbol);
            }
        } finally {
            di.dispose();
        }
        println("SWF_CP430_REVIEW_GATE_GHIDRA_PASS");
    }
}
