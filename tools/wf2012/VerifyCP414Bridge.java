import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class VerifyCP414Bridge extends GhidraScript {
    public void run() throws Exception {
        boolean nativeRoute=false, routeBinding=false, actorLookup=false;
        for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
            switch(f.getName()) {
                case "wf2012_native_select": nativeRoute=true; break;
                case "wf2012_bind_routes": routeBinding=true; break;
                case "actor_candidate": actorLookup=true; break;
                default: break;
            }
        }
        if(!nativeRoute || !routeBinding || !actorLookup)
            throw new IllegalStateException("CP414 missing function(s): route="+nativeRoute+" bind="+routeBinding+" actor="+actorLookup);
        println("SWF_CP414_BRIDGE_GHIDRA_PASS");
    }
}
