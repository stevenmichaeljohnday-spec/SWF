import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP463Reconciliation extends GhidraScript {
    public void run() throws Exception {
        boolean identity = false, asset = false, source = false;
        int functions = 0;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            functions++;
            String n = f.getName();
            if (n.equals("swf463_link_config")) identity = true;
            if (n.equals("swf463_ingest_asset")) asset = true;
            if (n.equals("swf463_load_superstars_registry")) source = true;
        }
        if (!(identity && asset && source)) {
            throw new IllegalStateException("CP463 expected native symbols not recovered");
        }
        println("SWF_CP463_GHIDRA_PASS compiled registry, asset intake and original 1989 bridge functions="+functions);
    }
}
