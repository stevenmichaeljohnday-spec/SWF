import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP417Pair extends GhidraScript {
    public void run() throws Exception {
        boolean pose=false,sync=false;
        for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
            if(f.getName().equals("wf2012_pair_preview_pose"))pose=true;
            if(f.getName().equals("wf2012_pair_victim_index"))sync=true;
        }
        if(!pose||!sync)throw new IllegalStateException("CP417 paired animation functions missing");
        println("SWF_CP417_PAIR_GHIDRA_PASS");
    }
}
