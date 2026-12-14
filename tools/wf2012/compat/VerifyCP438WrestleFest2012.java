import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;
import java.io.File;
import java.io.PrintWriter;

/** Read-only analysis of the original user-owned iOS Mach-O; never uploads game bytes. */
public class VerifyCP438WrestleFest2012 extends GhidraScript {
  @Override public void run() throws Exception {
    String[] args=getScriptArgs();
    if(args.length!=1) throw new IllegalArgumentException("Expected report file path");
    int count=0, unwind=0, decompiled=0;
    try(PrintWriter out=new PrintWriter(new File(args[0]),"UTF-8")){
      out.println("CP438 Ghidra static ARM32 executable inspection");
      out.println("program="+currentProgram.getName());
      out.println("language="+currentProgram.getLanguageID());
      SymbolIterator it=currentProgram.getSymbolTable().getAllSymbols(true);
      while(it.hasNext()){
        Symbol sym=it.next();
        if(sym.getName().contains("Unwind_SjLj")){
          out.println("unwind_symbol="+sym.getName()+" @ "+sym.getAddress());
          unwind++;
        }
      }
      DecompInterface dec=new DecompInterface();
      try{
        if(!dec.openProgram(currentProgram)) throw new IllegalStateException("Ghidra open failed");
        for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
          count++;
          if(decompiled<12){
            DecompileResults res=dec.decompileFunction(f,15,monitor);
            if(res.decompileCompleted()&&res.getDecompiledFunction()!=null){
              out.println("decompiled="+f.getName()+" @ "+f.getEntryPoint());
              decompiled++;
            }
          }
        }
      } finally {dec.dispose();}
      out.println("functions_discovered="+count);
      out.println("unwind_symbols_discovered="+unwind);
      out.println("functions_decompiled="+decompiled);
      if(count==0) throw new IllegalStateException("Ghidra identified no functions");
    }
    println("SWF_CP438_GHIDRA_ORIGINAL_ARM_INSPECTION_PASS");
  }
}
