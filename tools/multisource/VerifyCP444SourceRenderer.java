import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Read-only verification of our OWN compiled source-art compositor binary.
 * This is not a donor executable decompilation or move-timing certificate. */
public class VerifyCP444SourceRenderer extends GhidraScript {
    public void run() throws Exception {
        boolean draw=false, probe=false, rawDraw=false, nativePreview=false, shouldReplace=false,
                sample=false, main=false;
        for (Function function : currentProgram.getFunctionManager().getFunctions(true)) {
            String name=function.getName();
            if (name.equals("wf_sc_draw"))draw=true;
            if (name.equals("wf_sc_probe"))probe=true;
            if (name.equals("wf_sc_raw_draw"))rawDraw=true;
            if (name.equals("wf_source_native_preview_draw"))nativePreview=true;
            if (name.equals("wf_source_native_preview_should_replace"))shouldReplace=true;
            if (name.equals("wf_sa_sample_at"))sample=true;
            if (name.equals("main"))main=true;
        }
        if (!(draw&&probe&&rawDraw&&nativePreview&&shouldReplace&&sample&&main))
            throw new IllegalStateException("CP444 native bulk source renderer symbols missing");
        println("SWF_CP444_SOURCE_RENDERER_GHIDRA_PASS");
    }
}
