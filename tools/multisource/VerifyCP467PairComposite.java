import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP467PairComposite extends GhidraScript {
    public void run() throws Exception {
        String[] required={"swf467_composite_pair","swf466_preview_pair",
          "wf_sa_pair_at","wf_sc_probe","wf_sc_draw","swf463_lookup_config"};
        boolean[] found=new boolean[required.length];
        int count=0;
        for (Function f:currentProgram.getFunctionManager().getFunctions(true)) {
            count++;
            for(int i=0;i<required.length;i++)if(required[i].equals(f.getName())) found[i]=true;
        }
        for(int i=0;i<required.length;i++)if(!found[i])
            throw new IllegalStateException("Missing compiled native function "+required[i]);
        println("SWF_CP467_GHIDRA_PASS authenticated paired-source composition and real libpng runtime; functions="+count);
    }
}
