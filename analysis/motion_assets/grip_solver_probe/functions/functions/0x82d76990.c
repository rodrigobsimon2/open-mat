// rea decompile_all
// name: FUN_82d76990
// address: 0x82d76990
// body: available
// range: 0x82d76990-0x82d76a63 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d76990(int *param_1)

{
  undefined8 uVar1;
  int iVar2;
  
  if (param_1[0x1bd0] == 0) {
    iVar2 = func_0x82ba4bd8(param_1);
    if ((((iVar2 != 0) && (iRam83574a08 != 0)) &&
        (iVar2 = (**(code **)(*param_1 + 0xbc))(param_1), -1 < iVar2)) &&
       ((iVar2 < 10 && (iVar2 = *(int *)((iVar2 + 0x5f) * 4 + iRam83574a08), iVar2 != 0)))) {
      if ((param_1[0x1bce] != 0) && (*(int *)(param_1[0x1bce] + 0xe14) == 0)) {
        uVar1 = func_0x82d88790(iVar2,param_1);
        return uVar1;
      }
      uVar1 = func_0x82d90f38(iVar2,param_1);
      return uVar1;
    }
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

