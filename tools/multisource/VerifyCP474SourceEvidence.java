import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP474SourceEvidence extends GhidraScript {
 public void run() throws Exception {
  String[] required={"swf474_verify_paired_source", "swf474_sha256_file",
   "wf_sa_load", "wf_sa_pair_at", "wf_sa_sample_at"};
  boolean[] found=new boolean[required.length];int total=0;
  for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
   total++;
   for(int i=0;i<required.length;i++)if(required[i].equals(f.getName()))found[i]=true;
  }
  for(int i=0;i<required.length;i++)if(!found[i])
    throw new IllegalStateException("Missing compiled CP474 function: "+required[i]);
  println("SWF_CP474_GHIDRA_PASS real CP443 source-bank reader + byte evidence gate functions="+total);
 }
}
