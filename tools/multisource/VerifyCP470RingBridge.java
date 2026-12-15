import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP470RingBridge extends GhidraScript {
    public void run() throws Exception {
        String[] needed={"swf470_render_ring_overlay","swf469_render_calibrated_pair",
          "swf468_calibrate","swf466_preview_pair","wf_sc_scaled_draw"};
        boolean[] found=new boolean[needed.length];int total=0;
        for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
            total++;
            for(int i=0;i<needed.length;i++)if(needed[i].equals(f.getName()))found[i]=true;
        }
        for(int i=0;i<needed.length;i++)if(!found[i])
            throw new IllegalStateException("Missing CP470 compiled native function: "+needed[i]);
        println("SWF_CP470_GHIDRA_PASS compiled bridge and calibrated pair functions="+total);
    }
}
