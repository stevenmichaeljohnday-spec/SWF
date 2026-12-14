import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/* Inspect our native SWF tool, NOT the proprietary RetroMania executable. */
public class VerifyCP479FormInspector extends GhidraScript {
 public void run() throws Exception {
  String[] required={"swf479_parse_form","swf479_find_chunk","swf479_has_sprite_directory","swf479_free"};
  boolean[] found=new boolean[required.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<required.length;i++)if(required[i].equals(f.getName()))found[i]=true;
  for(int i=0;i<required.length;i++)if(!found[i])throw new IllegalStateException("Missing CP479 native function: "+required[i]);
  println("SWF_CP479_GHIDRA_PASS bounded GameMaker FORM chunk inspector");
 }
}
