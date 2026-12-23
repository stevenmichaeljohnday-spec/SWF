import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP423Video extends GhidraScript {
    public void run() throws Exception {
        for (String name : new String[]{"wf89_sprite_decode",
              "wf89_palette_rgb","wf89_render_sprites"}) {
            boolean found=false;
            for (Function f : currentProgram.getFunctionManager().getFunctions(true))
                if (f.getName().equals(name)) {found=true;break;}
            if (!found) throw new IllegalStateException("CP423 missing compiled renderer: "+name);
        }
        println("SWF_CP423_TECHNOS_VIDEO_GHIDRA_PASS");
    }
}
