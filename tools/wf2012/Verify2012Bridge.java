import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class Verify2012Bridge extends GhidraScript {public void run() throws Exception {for(Function f:currentProgram.getFunctionManager().getFunctions(true)){if(f.getName().equals("wf2012_sprite_get")){println("SWF_2012_BRIDGE_GHIDRA_PASS");return;}}throw new IllegalStateException("2012 bridge function missing from Ghidra");}}
