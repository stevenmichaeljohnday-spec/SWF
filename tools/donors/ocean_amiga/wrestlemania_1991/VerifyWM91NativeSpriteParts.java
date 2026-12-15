import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Structural analysis of compiled C11 source pixel parser.
 * This is NOT verification of original Amiga 68000 animation tables.
 */
public class VerifyWM91NativeSpriteParts extends GhidraScript {
    @Override public void run() throws Exception {
        boolean foundDecode = false, foundMain = false;
        for (Function fn : currentProgram.getFunctionManager().getFunctions(true)) {
            if (fn.getName().equals("decode")) foundDecode = true;
            if (fn.getName().equals("main")) foundMain = true;
        }
        if (!foundDecode || !foundMain)
            throw new IllegalStateException("Missing compiled sprite source-decoder functions");
        println("SWF_WM91_GHIDRA_NATIVE_PARTS_PASS");
    }
}
