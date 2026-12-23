import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifySmoke extends GhidraScript {
    public void run() throws Exception {
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (f.getName().equals("swf_pose_scale")) {
                println("SWF_GHIDRA_SMOKE_PASS");
                return;
            }
        }
        throw new IllegalStateException("Expected compiled function not recovered");
    }
}
