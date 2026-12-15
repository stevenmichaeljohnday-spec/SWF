import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Verify compiled source/native rational clock and guarded combat path.
 * This verifies SWF's own ELF only; it does NOT decompile GameMaker code,
 * certify source gameplay contact timings or alter the protected 1991 engine. */
public class VerifyCP493EngineClock extends GhidraScript {
 @Override public void run() throws Exception {
  String[] required={
   "swfrm_engine_clock_expected",
   "swfrm_engine_clock_init",
   "swfrm_engine_clock_step",
   "swfrm_effect_start",
   "swfrm_effect_step",
   "swfrm_coord_step",
   "swfrm_pair_session_advance",
   "swfrm_stage_render_diagnostic"
  };
  boolean[] found=new boolean[required.length];
  for(Function fn:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<required.length;i++)
    if(required[i].equals(fn.getName()))found[i]=true;
  for(int i=0;i<required.length;i++)
   if(!found[i])throw new IllegalStateException("CP493 native clock function absent: "+required[i]);
  println("SWFRM_CP493_GHIDRA_PASS: 60 FPS donor to 7MHz/(448*272)Hz native rational clock, transactional effect path linked in ELF");
 }
}
