import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;

/** Verify compiled observer/engine-adapter entry points in our native C test binary.
 *  This does not decompile WrestleFest 1991, 2012 or RetroMania binaries. */
public class VerifyCP441NativePair extends GhidraScript {
    public void run() throws Exception {
        boolean observer = false, adapter = false, reset = false, active = false, main = false;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            String name = f.getName();
            if ("wf_native_pair_observe".equals(name)) observer = true;
            if ("wf_native_pair_engine_tick".equals(name)) adapter = true;
            if ("wf_native_pair_reset".equals(name)) reset = true;
            if ("wf_native_pair_active".equals(name)) active = true;
            if ("main".equals(name)) main = true;
        }
        if (!observer || !adapter || !reset || !active || !main)
            throw new IllegalStateException("CP441 compiled native observer functions missing");
        println("SWF_CP441_NATIVE_PAIR_GHIDRA_PASS");
    }
}
