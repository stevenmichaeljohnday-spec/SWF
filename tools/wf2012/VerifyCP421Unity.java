import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP421Unity extends GhidraScript {
    public void run() throws Exception {
        String[] required={"wf_unity_lookup","wf_unity_validate","wf_unity_prepare_clip",
                           "wf_unity_certified","wf_pair_sample_native",
                           "wf2012_pair_live_pose","wf2012_pair_live_observe"};
        for(String name:required){
            boolean found=false;
            for(Function f:currentProgram.getFunctionManager().getFunctions(true))
                if(f.getName().equals(name)){found=true;break;}
            if(!found)throw new IllegalStateException("CP421 required compiled symbol missing: "+name);
        }
        println("SWF_CP421_SOURCE_UNITY_GHIDRA_PASS");
    }
}
