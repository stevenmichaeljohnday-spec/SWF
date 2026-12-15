import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;

/** Validate the standalone native RNC metadata tool, not original Amiga code. */
public class VerifyOceanRNCScanner extends GhidraScript {
    public void run() throws Exception {
        boolean foundMain = false;
        boolean foundCRC = false;
        for (Function function : currentProgram.getFunctionManager().getFunctions(true)) {
            String name = function.getName();
            if (name.equals("main")) foundMain = true;
            if (name.equals("rnc_crc")) foundCRC = true;
        }
        if (!foundMain || !foundCRC)
            throw new IllegalStateException("Native metadata scanner symbols not recovered");
        println("SWF_OCEAN_AMIGA_GHIDRA_PASS");
    }
}
