import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Ghidra native renderer structural verification, not donor runtime equivalence. */
public class VerifyCP499NativeScene extends GhidraScript {
    @Override public void run() throws Exception {
        boolean main = false, draw = false, over = false, get32 = false;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if ("main".equals(f.getName())) main = true;
            if ("draw".equals(f.getName())) draw = true;
            if ("over".equals(f.getName())) over = true;
            if ("get32".equals(f.getName())) get32 = true;
        }
        if (!(main && draw && over && get32))
            throw new IllegalStateException("Native source-pixel scene symbols incomplete: "
                + main + "/" + draw + "/" + over + "/" + get32);
        println("SWF_CP499_GHIDRA_NATIVE_SCENE_PASS: renderer functions recovered (not donor runtime certification)");
    }
}
