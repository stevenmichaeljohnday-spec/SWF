import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Verifies symbol recovery in the CP498 native validator, NOT donor GameMaker semantics. */
public class VerifyCP498LayerValidator extends GhidraScript {
 @Override public void run() throws Exception {
  boolean foundMain=false, foundU32=false;
  for(Function f:currentProgram.getFunctionManager().getFunctions(true)) {
   if("main".equals(f.getName()))foundMain=true;
   if("u32".equals(f.getName()))foundU32=true;
  }
  if(!foundMain || !foundU32)
    throw new IllegalStateException("Missing CP498 functions: main="+foundMain+" u32="+foundU32);
  println("SWF_CP498_GHIDRA_PASS: native layer validator symbols recovered (not donor format certification)");
 }
}
