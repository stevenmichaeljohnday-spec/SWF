import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Structural audit of the native sidecar; NOT source move authentication. */
public final class VerifyCP511RuntimeGate extends GhidraScript {
    @Override public void run() throws Exception {
        String[] expected = {
            "swf511_registry_load", "swf511_registry_free",
            "swf511_find", "swf511_prepare_pair"
        };
        for (String symbol : expected) {
            boolean present=false;
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                if (symbol.equals(f.getName())) {present=true;break;}
            }
            if (!present) throw new IllegalStateException("Missing native function: "+symbol);
        }
        println("SWF_CP511_GHIDRA_STRUCTURE_PASS: 4 native registry/route symbols found; no donor role or game timing certified");
    }
}
