import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import java.util.HashSet;
import java.util.Set;
public class VerifyCP512Environment extends GhidraScript {
 public void run() throws Exception {
  Set<String> required = new HashSet<>(Set.of("swf_anchor","swf_apron_climb_ready","swf_apron_native_rope","swf_apron_point_at","swf_apron_rail_x","swf_camera_update","swf_camera_update_config","swf_corner_anchor","swf_project","swf_universal_law"));
  for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
   if (required.contains(f.getName()) && !f.isExternal() && !f.isThunk() && f.getBody().getNumAddresses()>0) {
    println("Verified "+f.getName()+" "+f.getEntryPoint());
    required.remove(f.getName());
   }
  }
  if (!required.isEmpty()) throw new Exception("Missing native bodies: "+required);
  println("SWF_CP512_GHIDRA_STRUCTURE_PASS");
 }
}
