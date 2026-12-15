import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Inspects the Clang-compiled sprite pixel verifier; NEVER claims to reverse engineer AJPW ROM. */
public class VerifyAJPWSourcePixelVerifier extends GhidraScript {
  @Override public void run() throws Exception {
    String[] names = {"main", "read_rgba", "release_image", "parse_pos"};
    boolean[] found = new boolean[names.length];
    int total = 0;
    for (Function func : currentProgram.getFunctionManager().getFunctions(true)) {
      total++;
      for (int i=0;i<names.length;i++) {
        if (names[i].equals(func.getName())) found[i] = true;
      }
    }
    for (int i=0;i<names.length;i++) {
      if (!found[i]) throw new IllegalStateException("Missing AJPW native verifier function: "+names[i]);
    }
    println("SWF_AJPW_GHIDRA_PASS native_pixel_verifier_functions="+total);
  }
}
