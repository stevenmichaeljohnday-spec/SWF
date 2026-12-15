import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Checks the native C/Clang 32x64 indexed-pixel extractor.
 * NOT original 68000 game frame-table verification. */
public class VerifyWM91StandingSource extends GhidraScript {
    @Override public void run() throws Exception {
        boolean hasPixel=false,hasMain=false;
        for (Function fn : currentProgram.getFunctionManager().getFunctions(true)){
            if(fn.getName().equals("pixel")) hasPixel=true;
            if(fn.getName().equals("main")) hasMain=true;
        }
        if(!hasPixel||!hasMain) throw new IllegalStateException(
            "Incomplete C11 source pixel extraction functions");
        println("SWF_WM91_GHIDRA_STANDING_C_SOURCE_PASS");
    }
}
