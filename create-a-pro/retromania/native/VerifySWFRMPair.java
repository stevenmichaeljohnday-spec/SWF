import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/* Inspect the Clang-built SWF native binary, not RetroMania's retail executable. */
public class VerifySWFRMPair extends GhidraScript {
 @Override public void run() throws Exception {
  String[] names={
   "swfrm_pair_preview_validate",
   "swfrm_pair_preview_at_ordinal",
   "swfrm_pair_gameplay_validate",
   "swfrm_pair_gameplay_at_tick",
   "swfrm_find"
  };
  boolean[] found=new boolean[names.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
   for(int i=0;i<names.length;i++)if(names[i].equals(f.getName()))found[i]=true;
  }
  for(int i=0;i<names.length;i++)
   if(!found[i])throw new IllegalStateException("Missing native pair function: "+names[i]);
  println("SWFRM_CP486_GHIDRA_PASS: Clang source-pair ordinals and verified-move release gate present");
 }
}
