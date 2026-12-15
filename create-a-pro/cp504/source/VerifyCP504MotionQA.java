import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Structural disassembly check. Does not establish original animation timing or move roles. */
public class VerifyCP504MotionQA extends GhidraScript {
    @Override
    protected void run() throws Exception {
        boolean main=false,parse=false,verify=false,validate=false;
        for(Function f:currentProgram.getFunctionManager().getFunctions(true)) {
            String name=f.getName();
            if("main".equals(name))main=true;
            if("parse_record".equals(name))parse=true;
            if("verify_record".equals(name))verify=true;
            if("validate_file".equals(name))validate=true;
        }
        if(!main||!parse||!verify||!validate)
            throw new IllegalStateException("CP504 missing expected native functions: "+main+" "+parse+" "+verify+" "+validate);
        println("SWF_CP504_GHIDRA_MOTION_QA_PASS: verified compiled C validator structure, no source move timing or roles certified");
    }
}
