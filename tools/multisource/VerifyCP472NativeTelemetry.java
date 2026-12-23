import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP472NativeTelemetry extends GhidraScript {
 public void run() throws Exception {
  String[] required={
   "swf472_audit_pair","swf472_audit_timing",
   "swf472_native_trace_frame","swf472_native_trace_header",
   "swf472_optional_native_trace","swf468_map_point",
   "swf468_calibrate","swf_geometry_valid"
  };
  boolean[] found=new boolean[required.length];
  int total=0;
  for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
   total++;
   for(int i=0;i<required.length;i++)
    if(required[i].equals(f.getName()))found[i]=true;
  }
  for(int i=0;i<required.length;i++)
   if(!found[i])throw new IllegalStateException("Missing compiled CP472 function: "+required[i]);
  println("SWF_CP472_GHIDRA_PASS source-built reference-geometry and isolated native telemetry fixture functions="+total);
 }
}
