import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP418Live extends GhidraScript {
    public void run() throws Exception {
        boolean observe=false,pose=false,reset=false;
        for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
            if(f.getName().equals("wf2012_pair_live_observe"))observe=true;
            if(f.getName().equals("wf2012_pair_live_pose"))pose=true;
            if(f.getName().equals("wf2012_pair_live_reset"))reset=true;
        }
        if(!observe||!pose||!reset)throw new IllegalStateException("CP418 native-action paired symbol missing");
        println("SWF_CP418_LIVE_GHIDRA_PASS");
    }
}
