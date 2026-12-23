import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;

/** CP431 verifies the actual compiled source-only compositor, not gameplay. */
public class VerifyCP431Pose extends GhidraScript {
    public void run() throws Exception {
        DecompInterface d = new DecompInterface();
        if (!d.openProgram(currentProgram))
            throw new IllegalStateException("CP431 Ghidra decompiler initialization failed");
        try {
            for (String name : new String[] {
                    "wf89_pose_render", "wf89_render_sprites",
                    "wf89_sprite_decode", "wf89_palette_rgb"
            }) {
                Function found = null;
                for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                    if (f.getName().equals(name)) { found = f; break; }
                }
                if (found == null)
                    throw new IllegalStateException("CP431 missing compiled function: " + name);
                DecompileResults r = d.decompileFunction(found, 60, monitor);
                if (!r.decompileCompleted() || r.getDecompiledFunction() == null)
                    throw new IllegalStateException("CP431 could not decompile: " + name);
            }
        } finally {
            d.dispose();
        }
        println("SWF_CP431_NATIVE_SOURCE_POSE_GHIDRA_PASS");
    }
}
