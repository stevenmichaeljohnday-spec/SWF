import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Checks actual Clang-built SWF native functions, not RetroMania's retail executable. */
public class VerifySWFRMNative extends GhidraScript {
 @Override public void run() throws Exception {
  String[] required={"swfrm_open","swfrm_close","swfrm_find","swfrm_compose_png"};
  boolean[] found=new boolean[required.length];
  for(Function fn:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<required.length;i++)if(required[i].equals(fn.getName()))found[i]=true;
  for(int i=0;i<required.length;i++)if(!found[i])throw new IllegalStateException("Missing native function: "+required[i]);
  println("SWFRM_GHIDRA_PASS: native source lookup and original-canvas reconstruction present");
 }
}
