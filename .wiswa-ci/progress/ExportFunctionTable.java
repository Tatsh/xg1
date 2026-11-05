import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;

public class ExportFunctionTable extends GhidraScript {
  @Override
  public void run() throws Exception {
    if (!currentProgram.getName().equals("extreme-g.extended.z64")) {
      throw new Exception("Expected the Extreme-G USA program");
    }
    int count = 0;
    FunctionIterator functions = currentProgram.getFunctionManager().getFunctions(true);
    while (functions.hasNext()) {
      Function function = functions.next();
      long address = function.getEntryPoint().getOffset();
      if (address < 0x8004b400L || address >= 0x801539b8L || function.isExternal()) {
        continue;
      }
      long length = function.getBody().getMaxAddress().getOffset() - address + 1;
      println(String.join("\t", "XG1_PROGRESS", function.getName(),
          Long.toHexString(address), Long.toString(length),
          Integer.toString(currentProgram.getReferenceManager()
              .getReferenceCountTo(function.getEntryPoint())),
          function.getPrototypeString(false, false)));
      count++;
    }
    println("XG1_PROGRESS_DONE\t" + count);
  }
}
