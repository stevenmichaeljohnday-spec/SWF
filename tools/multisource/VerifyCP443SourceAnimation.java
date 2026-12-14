import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Read-only inspection of our compiled CP443 source-animation runtime.
 * Not a decompilation of either commercial game executable. */
public class VerifyCP443SourceAnimation extends GhidraScript {
    public void run() throws Exception {
        boolean load=false, sample=false, pair=false, coverage=false, main=false;
        for (Function f: currentProgram.getFunctionManager().getFunctions(true)) {
            String n=f.getName();
            if ("wf_sa_load".equals(n)) load=true;
            if ("wf_sa_sample_at".equals(n)) sample=true;
            if ("wf_sa_pair_at".equals(n)) pair=true;
            if ("wf_sa_drawable_actor_clip_count".equals(n)) coverage=true;
            if ("main".equals(n)) main=true;
        }
        if (!(load && sample && pair && coverage && main))
            throw new IllegalStateException("CP443 source-clip runtime symbols absent");
        println("SWF_CP443_SOURCE_ANIMATION_GHIDRA_PASS");
    }
}
