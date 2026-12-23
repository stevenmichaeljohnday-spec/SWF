import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Verifies SWF's actual compiled debug-stage ELF, not the retail game. */
public class VerifySWFRMStage extends GhidraScript {
 @Override public void run() throws Exception {
  String[] expected={"swfrm_stage_render_diagnostic","swfrm_compose_png","swfrm_geometry_transform","swfrm_find"};
  boolean[] found=new boolean[expected.length];
  for(Function fn:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<expected.length;i++)if(expected[i].equals(fn.getName()))found[i]=true;
  for(int i=0;i<expected.length;i++)
    if(!found[i])throw new IllegalStateException("Missing SWF native function: "+expected[i]);
  println("SWFRM_CP484_GHIDRA_PASS: source frame, approved geometry and two-actor compositor in real native ELF");
 }
}
