import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;

/** CP434: inspect actual compiled C source-reference compositor and palette
 * decoder, NOT an original 1989 executable or the protected 1991 full engine. */
public class VerifyCP434AndreSource extends GhidraScript {
    public void run() throws Exception {
        DecompInterface d = new DecompInterface();
        if (!d.openProgram(currentProgram))
            throw new IllegalStateException("CP434 Ghidra could not open compiled binary");
        try {
            for (String name : new String[]{
                    "wf89_pose_render","wf89_sprite_decode",
                    "wf89_render_sprites","wf89_palette_rgb"}) {
                Function f=null;
                for (Function it:currentProgram.getFunctionManager().getFunctions(true))
                    if (it.getName().equals(name)) { f=it;break; }
                if (f==null)throw new IllegalStateException("Missing source pipeline function "+name);
                DecompileResults r=d.decompileFunction(f,60,monitor);
                if (!r.decompileCompleted() || r.getDecompiledFunction()==null)
                    throw new IllegalStateException("Decompilation failure "+name);
            }
        } finally {d.dispose();}
        println("SWF_CP434_ANDRE_SOURCE_REFERENCE_GHIDRA_PASS");
    }
}
