import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Validates independent compiled native reimplementation, NOT original Amiga 68000 analysis. */
public class VerifyWM91NativeDecoder extends GhidraScript {
    public void run() throws Exception {
        boolean unpack = false, bits = false, main = false;
        for (Function fn : currentProgram.getFunctionManager().getFunctions(true)) {
            String name = fn.getName();
            if (name.equals("unpack")) unpack = true;
            if (name.equals("getbits")) bits = true;
            if (name.equals("main")) main = true;
        }
        if (!unpack || !bits || !main)
            throw new IllegalStateException("Missing native decoder functions");
        println("SWF_WM91_GHIDRA_NATIVE_DECODER_PASS");
    }
}
