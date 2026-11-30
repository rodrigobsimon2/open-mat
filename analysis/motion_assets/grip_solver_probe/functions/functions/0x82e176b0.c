// rea decompile_all
// name: FUN_82e176b0
// address: 0x82e176b0
// body: available
// range: 0x82e176b0-0x82e17763 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e176b0(int param_1,ulonglong param_2)

{
  int iVar1;
  int *piVar2;
  
  if ((-1 < (int)param_2) && ((int)param_2 < 5)) {
    iVar1 = *(int *)((int)((param_2 + 5 & 0xffffffff) << 2) + param_1);
    if ((-1 < iVar1) && (iVar1 < 3)) {
      piVar2 = *(int **)(*(int *)((int)((param_2 & 0xffffffff) << 2) + param_1) + iVar1 * 4);
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 0x10))();
        *(undefined4 *)((int)((param_2 + 0x11 & 0xffffffff) << 2) + param_1) = 0;
        *(undefined4 *)((int)((param_2 & 0xffffffff) << 3) + param_1 + 0x5c) = 0xffffffff;
        *(undefined4 *)((int)((param_2 + 0xb & 0xffffffff) << 3) + param_1) = 0xffffffff;
      }
    }
  }
  return;
}

