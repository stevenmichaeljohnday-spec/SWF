import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Source-only C factory inspection; does not inspect proprietary game binaries. */
public class VerifyCP442BulkFactory extends GhidraScript {
    public void run() throws Exception {
        boolean validate=false, ready=false, count=false, main=false;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            String name=f.getName();
            if ("wf_bulk_validate".equals(name)) validate=true;
            if ("wf_bulk_native_ready".equals(name)) ready=true;
            if ("wf_bulk_count".equals(name)) count=true;
            if ("main".equals(name)) main=true;
        }
        if (!validate || !ready || !count || !main)
            throw new IllegalStateException("CP442 bulk factory symbols missing from native build");
        println("SWF_CP442_BULK_FACTORY_GHIDRA_PASS");
    }
}
