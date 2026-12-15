import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP509AuthoredRate extends GhidraScript {
 @Override protected void run() throws Exception {
  boolean found=false;
  for (Function f:currentProgram.getFunctionManager().getFunctions(true))
   if("swf509_sample_default".equals(f.getName())) {found=true;break;}
  if(!found) throw new IllegalStateException("SWF509 native default-rate sampler missing");
  println("SWF509_GHIDRA_AUTHORED_SOURCE_DEFAULT_PASS: compiled rate sampler found; runtime overrides and paired synchronization NOT certified");
 }
}
