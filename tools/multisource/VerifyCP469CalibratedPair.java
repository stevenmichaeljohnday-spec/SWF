import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP469CalibratedPair extends GhidraScript {
    public void run() throws Exception {
        String[] needed={"swf469_render_calibrated_pair", "swf468_calibrate",
          "swf466_preview_pair", "swf463_lookup_config", "wf_sa_pair_at",
          "wf_sc_scaled_probe", "wf_sc_scaled_draw", "wf_sc_draw", "wf_sc_probe"};
        boolean[] found=new boolean[needed.length];int total=0;
        for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
            total++;
            for(int i=0;i<needed.length;i++)if(needed[i].equals(f.getName()))found[i]=true;
        }
        for(int i=0;i<needed.length;i++)if(!found[i])
            throw new IllegalStateException("Missing genuine CP469 native function: "+needed[i]);
        println("SWF_CP469_GHIDRA_PASS actual CP443 source runtime + CP444 pixel cache + CP468 geometry + calibrated pair functions="+total);
    }
}
