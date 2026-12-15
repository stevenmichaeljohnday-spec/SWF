import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;

/** Structural native binary verification only. Does not claim pair-move semantics. */
public class VerifyCP501OverlayIndex extends GhidraScript {
    @Override
    protected void run() throws Exception {
        boolean main = false, parse = false, verify = false, validate = false;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            String n = f.getName();
            if ("main".equals(n)) main = true;
            if ("parse_line".equals(n)) parse = true;
            if ("verify_line".equals(n)) verify = true;
            if ("validate_file".equals(n)) validate = true;
        }
        if (!(main && parse && verify && validate))
            throw new IllegalStateException("CP501 validator functions missing: " +
                main + "/" + parse + "/" + verify + "/" + validate);
        println("SWF_CP501_GHIDRA_OVERLAY_VALIDATOR_PASS: native structure recovered; donor semantics not verified");
    }
}
