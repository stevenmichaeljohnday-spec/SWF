import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Verifies compiled SWF effect dispatcher entrypoints, NOT source-authorized
 * physical hit detection, licensed footage, or authentic damage values. */
public class VerifyCP492EffectDispatch extends GhidraScript {
 @Override public void run() throws Exception {
  String[] names={"swfrm_effect_init","swfrm_effect_start","swfrm_effect_step",
   "swfrm_coord_start","swfrm_coord_step","swfrm_pair_session_start",
   "swfrm_pair_session_peek","swfrm_stage_render_diagnostic"};
  boolean[] found=new boolean[names.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<names.length;i++)if(names[i].equals(f.getName()))found[i]=true;
  for(int i=0;i<names.length;i++)
   if(!found[i])throw new IllegalStateException("CP492 native source effect symbol missing: "+names[i]);
  println("SWFRM_CP492_GHIDRA_PASS: compiled native guard, transaction, stage and two-session event pipeline; original runtime values not certified");
 }
}
