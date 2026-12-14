import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;

/** Validates compiled C source decoder/compositor, NOT original proprietary ROM binary. */
public class VerifyCP435BulkSource extends GhidraScript {
    public void run() throws Exception {
        DecompInterface decompiler = new DecompInterface();
        if (!decompiler.openProgram(currentProgram))
            throw new IllegalStateException("CP435 failed to load source decoder binary");
        try {
            String[] names = {"wf89_pose_render", "wf89_sprite_decode",
                "wf89_render_sprites", "wf89_palette_rgb"};
            for (String name : names) {
                Function found = null;
                for (Function f : currentProgram.getFunctionManager().getFunctions(true))
                    if (f.getName().equals(name)) { found = f; break; }
                if (found == null) throw new IllegalStateException("CP435 missing C symbol "+name);
                DecompileResults result = decompiler.decompileFunction(found,60,monitor);
                if (!result.decompileCompleted() || result.getDecompiledFunction()==null)
                    throw new IllegalStateException("CP435 failed to decompile "+name);
            }
        } finally {
            decompiler.dispose();
        }
        println("SWF_CP435_SUPERSTARS_BULK_GHIDRA_PASS");
    }
}