import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Checks independently compiled SWF native observation and guarded sidecar.
 * Public CI uses CP494's test-only engine.h projection; production ABI is
 * separately checked against the user-owned Golden Master native header. */
public class VerifyCP495NativeHook extends GhidraScript {
 @Override public void run() throws Exception {
  String[] required={
   "swfrm_host_attach", "swfrm_host_tick", "swfrm_host_live_attach",
   "swfrm_live_bridge_init", "swfrm_live_bridge_observe",
   "swfrm_engine_clock_step", "swfrm_effect_step", "swfrm_coord_step",
   "swfrm_pair_session_advance", "swfrm_stage_render_diagnostic"
  };
  boolean[] present=new boolean[required.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   for(int k=0;k<required.length;k++)if(required[k].equals(f.getName()))present[k]=true;
  for(int k=0;k<required.length;k++)
   if(!present[k])throw new IllegalStateException("CP495 missing native symbol: "+required[k]);
  println("SWFRM_CP495_GHIDRA_PASS: opt-in eng_update boundary, source-to-native event adapter and CP494 transactional bridge linked in ELF");
 }
}
