import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP480SpriteMap extends GhidraScript {
 public void run() throws Exception {
  String[] names={"swf479_parse_form","swf479_find_chunk","swf480_parse_legacy",
   "swf480_frame_page","swf480_map_free"};boolean[] found=new boolean[names.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<names.length;i++)if(names[i].equals(f.getName()))found[i]=true;
  for(int i=0;i<names.length;i++)if(!found[i])throw new IllegalStateException("missing "+names[i]);
  println("SWF_CP480_GHIDRA_PASS local sprite map parser symbols only");
 }
}
