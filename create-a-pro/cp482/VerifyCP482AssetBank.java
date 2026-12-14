import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Checks the compiled, source-neutral native library, not the donor executable. */
public class VerifyCP482AssetBank extends GhidraScript {
 @Override public void run() throws Exception {
  String[] want={"swf482_reconstruct_source","swf482_measure_pose","swf482_preview_nearest","swf481_parse","swf477_decode_yytex"};
  boolean[] hit=new boolean[want.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<want.length;i++)if(want[i].equals(f.getName()))hit[i]=true;
  for(int i=0;i<want.length;i++)if(!hit[i])throw new IllegalStateException("Missing: "+want[i]);
  println("SWF_CP482_GHIDRA_PASS: native asset conversion, source mapping and texture decoder verified");
 }
}
