import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP420Timeline extends GhidraScript {
    public void run() throws Exception {
        String[] required={"wf_pair_timeline_validate","wf_pair_find_clip", "wf_pair_sample_native", "wf2012_pair_live_pose", "wf2012_pair_live_observe"};
        for(String name:required){
            boolean exists=false;
            for(Function f:currentProgram.getFunctionManager().getFunctions(true))
                if(f.getName().equals(name)){exists=true;break;}
            if(!exists)throw new IllegalStateException("CP420 expected compiled native symbol missing: "+name);
        }
        println("SWF_CP420_TIMELINE_GHIDRA_PASS");
    }
}
