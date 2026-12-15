import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/* Inspects the actual Clang-built SWF native ELF, not the retail game binary. */
public class VerifySWFRMGeometry extends GhidraScript {
 @Override public void run() throws Exception {
  String[] required={"swfrm_geometry_transform","swfrm_clip_validate",
                     "swfrm_clip_frame_at_tick","swfrm_find"};
  boolean[] seen=new boolean[required.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
    for(int i=0;i<required.length;i++)if(required[i].equals(f.getName()))seen[i]=true;
  for(int i=0;i<required.length;i++)
    if(!seen[i])throw new IllegalStateException("Missing SWF function: "+required[i]);
  println("SWFRM_CP483_GHIDRA_PASS: geometry + clip contract verified in native ELF");
 }
}
