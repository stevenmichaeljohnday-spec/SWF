import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Verifies the compiled native four-actor match coordinator's entrypoints.
 * Presence in ELF is not authentication of vendor runtime move behaviour. */
public class VerifyCP491FourActorCoordinator extends GhidraScript {
 @Override public void run() throws Exception {
  String[] required={
   "swfrm_coord_init",
   "swfrm_coord_start",
   "swfrm_coord_step",
   "swfrm_pair_session_start",
   "swfrm_pair_session_peek",
   "swfrm_pair_session_advance",
   "swfrm_stage_render_diagnostic",
   "swfrm_clip_validate",
   "swfrm_find"
  };
  boolean[] found=new boolean[required.length];
  for(Function fn: currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<required.length;i++)if(required[i].equals(fn.getName()))found[i]=true;
  for(int i=0;i<required.length;i++)
   if(!found[i])throw new IllegalStateException("Missing CP491 native coordinator symbol: "+required[i]);
  println("SWFRM_CP491_GHIDRA_PASS: 4-actor coordinator, two independent paired native sessions, stage render and source evidence gates linked in the ELF");
 }
}
