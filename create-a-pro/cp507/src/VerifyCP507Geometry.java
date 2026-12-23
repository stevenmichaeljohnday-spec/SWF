import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP507Geometry extends GhidraScript {
 @Override protected void run() throws Exception {
  boolean found=false;
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   if("swf507_transform_rgba".equals(f.getName())) {found=true;break;}
  if(!found)throw new IllegalStateException("SWF507 geometry converter missing");
  println("SWF507_GHIDRA_GEOMETRY_PASS: compiled deterministic geometry symbol recovered; artistic approval not implied");
 }
}
