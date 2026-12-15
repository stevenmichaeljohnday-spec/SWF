import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Checks compiled native code presence; does not authenticate source state timing. */
public class VerifyCP490PairSession extends GhidraScript {
 @Override public void run() throws Exception {
  String[] required={
   "swfrm_pair_session_start",
   "swfrm_pair_session_peek",
   "swfrm_pair_session_advance",
   "swfrm_pair_session_render_next",
   "swfrm_clip_validate",
   "swfrm_stage_render_diagnostic",
   "swfrm_find"
  };
  boolean[] found=new boolean[required.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<required.length;i++)if(required[i].equals(f.getName()))found[i]=true;
  for(int i=0;i<required.length;i++)
   if(!found[i])throw new IllegalStateException("Missing CP490 native session function: "+required[i]);
  println("SWFRM_CP490_GHIDRA_PASS: native actor sessions and diagnostic stage bridge present in ELF; source runtime timing still uncertified");
 }
}
