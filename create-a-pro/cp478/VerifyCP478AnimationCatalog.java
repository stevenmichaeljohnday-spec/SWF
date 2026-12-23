import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** This inspects OUR native SWF source bridge, not the RetroMania executable. */
public class VerifyCP478AnimationCatalog extends GhidraScript {
 public void run() throws Exception {
  String[] required={
   "swf478_validate_clip","swf478_sample_clip","swf478_validate_move_bridge",
   "swf477_decode_yytex","swf477_extract_rect","swf476_transform",
   "swf_move_event_validate"
  };
  boolean[] found=new boolean[required.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
   for(int i=0;i<required.length;i++)
    if(required[i].equals(f.getName()))found[i]=true;
  }
  for(int i=0;i<required.length;i++)
   if(!found[i])throw new IllegalStateException("CP478 missing function: "+required[i]);
  println("SWF_CP478_GHIDRA_PASS native four-source catalog and canonical CP448 phase bridge");
 }
}
