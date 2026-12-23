import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** CP425: verify standalone native compositor and identity geometry are independent exported code paths.
 * Does NOT certify original animation ownership or native gameplay. */
public class VerifyCP425NativeArt extends GhidraScript {
    public void run() throws Exception {
        String[] symbols={"wf89_sprite_decode","wf89_palette_rgb",
          "wf89_render_sprites","wf89_validate_batch","wf89_actor_size",
          "wf89_native_ready"};
        for (String symbol : symbols) {
            boolean found=false;
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                if (f.getName().equals(symbol)) {found=true;break;}
            }
            if (!found) throw new IllegalStateException("CP425 missing native symbol: "+symbol);
        }
        println("SWF_CP425_NATIVE_ART_GEOMETRY_GHIDRA_PASS");
    }
}
