import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;

/** Verifies native asset-validator function recovery, not RetroMania semantics. */
public class VerifyCP498AssetValidator extends GhidraScript {
    @Override
    public void run() throws Exception {
        boolean main = false;
        boolean get32 = false;
        boolean le32 = false;
        boolean nameValid = false;
        for (Function function : currentProgram.getFunctionManager().getFunctions(true)) {
            String n = function.getName();
            if ("main".equals(n)) main = true;
            if ("get32".equals(n)) get32 = true;
            if ("le32".equals(n)) le32 = true;
            if ("name_valid".equals(n)) nameValid = true;
        }
        if (!(main && get32 && le32 && nameValid))
            throw new IllegalStateException("CP498 asset validator symbols incomplete: "
                + main + "/" + get32 + "/" + le32 + "/" + nameValid);
        println("SWF_CP498_GHIDRA_ASSET_VALIDATOR_PASS (native symbol structure, not donor semantics)");
    }
}
