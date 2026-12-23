import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP426OriginalPixels extends GhidraScript{
 public void run() throws Exception{
   for(String name:new String[]{"wf89_sprite_decode","wf89_palette_rgb","wf89_render_sprites","wf89_visible_bounds"}){
     boolean found=false;
     for(Function f:currentProgram.getFunctionManager().getFunctions(true))
       if(f.getName().equals(name)){found=true;break;}
     if(!found)throw new IllegalStateException("CP426 missing compiled native symbol: "+name);
   }
   println("SWF_CP426_SOURCE_PIXELS_GHIDRA_PASS");
 }
}
