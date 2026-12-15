import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;

/** Binary function presence only: NOT a verification of RetroMania role synchronisation. */
public class VerifyCP503PixelEvidence extends GhidraScript {
    @Override
    protected void run() throws Exception {
        boolean main=false, parse=false, verify=false, validate=false;
        for(Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            String name=f.getName();
            if("main".equals(name))main=true;
            if("parse_line".equals(name))parse=true;
            if("verify_line".equals(name))verify=true;
            if("validate_file".equals(name))validate=true;
        }
        if(!(main&&parse&&verify&&validate))throw new IllegalStateException(
            "CP503 C validator symbol check failed: "+main+"/"+parse+"/"+verify+"/"+validate);
        println("SWF_CP503_GHIDRA_SOURCE_PIXEL_AUDIT_PASS: native validator symbols recovered; donor role and timing semantics are not certified");
    }
}
