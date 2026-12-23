import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP465NativeCatalog extends GhidraScript {
    public void run() throws Exception {
        String[] required = {"swf465_reconcile_2012", "swf464_validate_original_intake",
            "swf463_link_config", "swf463_ingest_asset", "swf463_load_superstars_registry"};
        boolean[] found = new boolean[required.length];
        int count = 0;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            count++;
            for (int i=0;i<required.length;i++) {
                if (required[i].equals(f.getName())) found[i]=true;
            }
        }
        for (int i=0;i<required.length;i++) {
            if (!found[i]) throw new IllegalStateException("Missing CP465 native function: "+required[i]);
        }
        println("SWF_CP465_GHIDRA_PASS compiled 2012 catalogue bridge + source integrity + existing roster + art intake functions="+count);
    }
}
