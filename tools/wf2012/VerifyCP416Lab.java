import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP416Lab extends GhidraScript {
    public void run() throws Exception {
        boolean init=false,select=false,bind=false;
        for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
            if(f.getName().equals("wf2012_lab_init"))init=true;
            if(f.getName().equals("wf2012_native_select"))select=true;
            if(f.getName().equals("wf2012_bind_routes"))bind=true;
        }
        if(!init || !select || !bind)
            throw new IllegalStateException("CP416 required functions missing: "+init+","+select+","+bind);
        println("SWF_CP416_LAB_GHIDRA_PASS");
    }
}
