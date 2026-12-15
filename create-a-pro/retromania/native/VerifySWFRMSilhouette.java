import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Inspect the Clang-built SWF native executable, never a RetroMania vendor binary. */
public class VerifySWFRMSilhouette extends GhidraScript {
 @Override public void run() throws Exception {
  String[] required={
   "swfrm_measure_source_silhouettes",
   "swfrm_geometry_transform",
   "swfrm_compose_png",
   "swfrm_find",
   "swfrm_stage_render_diagnostic"
  };
  boolean[] found=new boolean[required.length];
  for(Function function:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<required.length;i++)
    if(required[i].equals(function.getName()))found[i]=true;
  for(int i=0;i<required.length;i++)
   if(!found[i])throw new IllegalStateException("Missing native function: "+required[i]);
  println("SWFRM_CP485_GHIDRA_PASS: source silhouettes, native renderer, geometry and source lookups present");
 }
}
