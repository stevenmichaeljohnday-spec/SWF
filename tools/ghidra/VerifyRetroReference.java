import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Read-only verification of our own reference-tool binary, not donor game code. */
public class VerifyRetroReference extends GhidraScript {
    public void run() throws Exception {
        boolean decode = false, guard = false, main = false;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (f.getName().equals("decode")) decode = true;
            if (f.getName().equals("signed_bits")) guard = true;
            if (f.getName().equals("main")) main = true;
        }
        if (!decode || !guard || !main)
            throw new IllegalStateException("CP419 reference decoder functions missing");
        println("SWF_CP419_RETROMANIA_GHIDRA_PASS");
    }
}
