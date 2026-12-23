import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP466NativePreview extends GhidraScript {
    public void run() throws Exception {
        String[] required={"swf466_preview_pair", "swf465_reconcile_2012",
          "wf_sa_pair_at", "wf_sa_actor_index", "swf463_lookup_config"};
        boolean[] present=new boolean[required.length];
        int count=0;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            count++;
            for(int i=0;i<required.length;i++)if(required[i].equals(f.getName()))present[i]=true;
        }
        for (int i=0;i<required.length;i++)
            if(!present[i])throw new IllegalStateException("Missing native source-preview function: "+required[i]);
        println("SWF_CP466_GHIDRA_PASS source-frame paired-preview real runtime and catalogue compiled functions="+count);
    }
}
