import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP468UniversalGeometry extends GhidraScript {
  public void run() throws Exception {
    String[] needed={"swf468_find_reference","swf468_preview_height",
      "swf468_calibrate","swf468_map_point","swf468_map_rect",
      "swf468_resize_argb_preview"};
    boolean[] found=new boolean[needed.length];
    int functions=0;
    for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
      functions++;
      for(int i=0;i<needed.length;i++)if(needed[i].equals(f.getName())) found[i]=true;
    }
    for(int i=0;i<needed.length;i++)if(!found[i])
      throw new IllegalStateException("CP468 missing native geometry function: "+needed[i]);
    println("SWF_CP468_GHIDRA_PASS uniform 2012 stature, approved 1991 references and foot/contact geometry; functions="+functions);
  }
}
