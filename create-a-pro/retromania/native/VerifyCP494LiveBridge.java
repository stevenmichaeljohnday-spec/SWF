import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** CP494: compiled native code guard analysis; NOT GameMaker verification.
 * The CI ELF uses a test-only engine.h projection, and does not claim
 * binary compatibility of the private Golden Master engine itself. */
public class VerifyCP494LiveBridge extends GhidraScript {
 @Override public void run() throws Exception {
  String[] expected={
   "swfrm_live_bridge_init",
   "swfrm_live_bridge_observe",
   "swfrm_engine_clock_step",
   "swfrm_effect_step",
   "swfrm_coord_step",
   "swfrm_stage_render_diagnostic"
  };
  boolean[] present=new boolean[expected.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<expected.length;i++)
    if(expected[i].equals(f.getName()))present[i]=true;
  for(int i=0;i<expected.length;i++)
   if(!present[i])throw new IllegalStateException("CP494 symbol absent from compiled ELF: "+expected[i]);
  println("SWFRM_CP494_GHIDRA_PASS: engine-boundary observer + transactional source-sidecar + event-clock functions compiled; production eng_update linkage NOT certified");
 }
}
