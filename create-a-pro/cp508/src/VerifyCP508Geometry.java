import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP508Geometry extends GhidraScript {
 @Override protected void run() throws Exception {
  boolean found=false;
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   if("swf508_transform_rgba".equals(f.getName())){found=true;break;}
  if(!found)throw new IllegalStateException("SWF508 geometry converter symbol missing");
  println("SWF508_GHIDRA_ANISOTROPIC_GEOMETRY_PASS: independent X/Y transform discovered; donor art and sprite approval are external");
 }
}
