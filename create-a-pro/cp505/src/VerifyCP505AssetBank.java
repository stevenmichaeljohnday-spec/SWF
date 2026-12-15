import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/* Structural review only. Proves compiled C asset APIs exist; not move roles or gameplay behaviour. */
public class VerifyCP505AssetBank extends GhidraScript {
    @Override protected void run() throws Exception {
        String[] expected = {
            "main", "bank_load", "unpack_frame", "swf505_asset_open",
            "swf505_asset_query", "swf505_asset_frame", "swf505_asset_close"
        };
        for (String name : expected) {
            boolean found = false;
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                if (name.equals(f.getName())) { found = true; break; }
            }
            if (!found) throw new IllegalStateException("Missing compiled native donor bank symbol: " + name);
        }
        println("SWF505_GHIDRA_DONOR_BANK_API_PASS: source-artwork reader symbols recovered; move semantics not certified");
    }
}
