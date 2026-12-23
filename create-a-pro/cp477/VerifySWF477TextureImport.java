import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/* Analyzes our native C importer, not the closed RetroMania executable. */
public class VerifySWF477TextureImport extends GhidraScript {
 public void run() throws Exception {
  String[] required={"swf477_decode_yytex","swf477_extract_rect","swf477_import_frame","swf476_transform","swf477_fnv64"};
  boolean[] found=new boolean[required.length];int count=0;
  for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
   count++;
   for(int i=0;i<required.length;i++)if(required[i].equals(f.getName()))found[i]=true;
  }
  for(int i=0;i<required.length;i++)if(!found[i])throw new IllegalStateException("Missing native symbol: "+required[i]);
  println("SWF_CP477_GHIDRA_PASS native importer functions="+count);
 }
}
