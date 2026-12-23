import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Only validates the Clang-built SWF native opt-in combat observation ELF. */
public class VerifyCP496NativeCombatTap extends GhidraScript {
 @Override public void run() throws Exception {
  String[] symbols={
    "swfrm_native_changes", "swfrm_native_tap_open",
    "swfrm_native_tap_observe", "swfrm_native_tap_close",
    "swfrm_host_tick", "swfrm_host_attach"
  };
  boolean[] found=new boolean[symbols.length];
  for(Function fn:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<symbols.length;i++)if(fn.getName().equals(symbols[i]))found[i]=true;
  for(int i=0;i<symbols.length;i++)
   if(!found[i])throw new IllegalStateException("CP496 missing native function: "+symbols[i]);
  println("SWFRM_CP496_GHIDRA_PASS: original-native-structure gameplay delta recorder and opt-in engine observer linked in Clang ELF");
 }
}
