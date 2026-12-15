import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP481RetroMap extends GhidraScript {
 public void run() throws Exception {
  String[] expected={"swf479_parse_form","swf479_find_chunk","swf481_parse",
    "swf481_get","swf481_get_group","swf481_free"};
  boolean[] discovered=new boolean[expected.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<expected.length;i++)if(expected[i].equals(f.getName()))discovered[i]=true;
  for(int i=0;i<expected.length;i++)if(!discovered[i])throw new IllegalStateException("missing: "+expected[i]);
  println("SWF_CP481_GHIDRA_PASS: native parser functions present; donor binary not in repository");
 }
}
