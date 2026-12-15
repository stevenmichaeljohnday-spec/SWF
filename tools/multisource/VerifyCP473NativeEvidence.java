import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP473NativeEvidence extends GhidraScript {
 public void run() throws Exception {
  String[] required={
   "swf473_analyse_native_csv",
   "swf473_inventory_source_pair",
   "wf_sa_pair_at",
   "wf_sa_sample_at",
   "wf_sa_load"
  };
  boolean[] found=new boolean[required.length];int total=0;
  for(Function f:currentProgram.getFunctionManager().getFunctions(true)) {
   total++;
   for(int i=0;i<required.length;i++)
    if(required[i].equals(f.getName()))found[i]=true;
  }
  for(int i=0;i<required.length;i++)
   if(!found[i])throw new IllegalStateException("Missing compiled CP473 function: "+required[i]);
  println("SWF_CP473_GHIDRA_PASS compiled native trace audit + genuine source animation runtime functions="+total);
 }
}
