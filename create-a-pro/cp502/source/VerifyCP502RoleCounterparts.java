import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Structural audit of native C verifier; NOT recovered donor execution semantics. */
public class VerifyCP502RoleCounterparts extends GhidraScript {
    @Override
    protected void run() throws Exception {
        boolean main = false, parse = false, validate = false, reject = false;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            String name = f.getName();
            if ("main".equals(name)) main = true;
            if ("parse_unsigned".equals(name)) parse = true;
            if ("validate_catalogue".equals(name)) validate = true;
            if ("reject".equals(name)) reject = true;
        }
        if (!main || !parse || !validate || !reject)
            throw new IllegalStateException("CP502 native structure incomplete: " +
                main + "/" + parse + "/" + validate + "/" + reject);
        println("SWF_CP502_GHIDRA_NAME_ROLE_VALIDATOR_PASS: structure recovered, donor pairing semantics not verified");
    }
}
