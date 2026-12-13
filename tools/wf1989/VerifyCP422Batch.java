import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP422Batch extends GhidraScript {
    public void run() throws Exception {
        for (String name : new String[]{"wf89_validate_batch","wf89_actor_size","wf89_native_ready"}) {
            boolean found=false;
            for (Function f : currentProgram.getFunctionManager().getFunctions(true))
                if (f.getName().equals(name)) {found=true;break;}
            if (!found) throw new IllegalStateException("CP422 missing compiled symbol: "+name);
        }
        println("SWF_CP422_SUPERSTARS_GHIDRA_PASS");
    }
}
