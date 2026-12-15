import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP471RingSource extends GhidraScript {
 public void run() throws Exception {
  String[] expected={
   "swf471_native_savage_capture",
   "swf471_preview_source_on_native_ring",
   "swf468_calibrate",
   "swf468_map_rect",
   "swf468_resize_argb_preview",
   "swf_geometry_valid"
  };
  boolean[] found=new boolean[expected.length];int total=0;
  for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
   total++;
   for(int i=0;i<expected.length;i++)
    if(expected[i].equals(f.getName()))found[i]=true;
  }
  for(int i=0;i<expected.length;i++)if(!found[i])
   throw new IllegalStateException("Missing compiled CP471 function: "+expected[i]);
  println("SWF_CP471_GHIDRA_PASS source-built calibrated diagnostic functions="+total);
 }
}
