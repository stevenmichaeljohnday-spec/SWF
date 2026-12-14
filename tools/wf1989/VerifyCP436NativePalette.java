import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;

/** CP436 inspect compiled native-bound palette selection and 1989 C decoder.
 * This CI binary is not the protected full native engine nor a 1989 ROM. */
public class VerifyCP436NativePalette extends GhidraScript {
    public void run() throws Exception {
        DecompInterface d = new DecompInterface();
        if (!d.openProgram(currentProgram))
            throw new IllegalStateException("CP436 Ghidra binary import failed");
        try {
            for (String name : new String[]{
                    "wf89_source_bank_index","wf89_pose_render",
                    "wf89_render_sprites","wf89_palette_rgb"}) {
                Function f=null;
                for (Function it : currentProgram.getFunctionManager().getFunctions(true))
                    if (it.getName().equals(name)) { f=it;break; }
                if (f==null) throw new IllegalStateException("CP436 missing: "+name);
                DecompileResults result=d.decompileFunction(f,60,monitor);
                if (!result.decompileCompleted() || result.getDecompiledFunction()==null)
                    throw new IllegalStateException("CP436 cannot decompile: "+name);
            }
        } finally {d.dispose();}
        println("SWF_CP436_NATIVE_SOURCE_MULTIBANK_GHIDRA_PASS");
    }
}
