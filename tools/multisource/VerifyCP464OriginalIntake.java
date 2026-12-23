import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP464OriginalIntake extends GhidraScript {
 public void run() throws Exception {
  boolean gate=false,superstars=false,registry=false;
  int count=0;
  for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
   count++;
   if(f.getName().equals("swf464_validate_original_intake"))gate=true;
   if(f.getName().equals("swf463_load_superstars_registry"))superstars=true;
   if(f.getName().equals("swf463_link_config"))registry=true;
  }
  if(!(gate&&superstars&&registry))throw new IllegalStateException("CP464 expected native reconciliation functions absent");
  println("SWF_CP464_GHIDRA_PASS native 2012 intake, original 1989 registry and cross-source reconciliation functions="+count);
 }
}
