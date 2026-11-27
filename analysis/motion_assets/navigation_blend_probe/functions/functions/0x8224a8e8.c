// rea decompile_all
// name: FUN_8224a8e8
// address: 0x8224a8e8
// body: available
// range: 0x8224a8e8-0x8224a9c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b22f5b7901afb08f9fd5763ad0ebb14d5a7aeb2015094d4ab79f684aab17c108
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_probe/seeds.tsv (sha256 65a5e2bafb7b731416bf1a1b77e82f05ae1ed14f36b9bfa30a9696cda2f113c2: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_8224a8e8(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  if (1 < iVar1) {
    *param_1 = iVar1 + -1;
    return 0;
  }
  if (iVar1 != 1) {
    return 1;
  }
  *param_1 = 0;
  if (param_1[3] == 0) {
    return 1;
  }
  if (param_1[1] == 3) {
    if (-1 < param_1[5]) {
      iVar1 = func_0x827a1f30();
      if (iVar1 == 0) {
        func_0x827a1ef0(param_1[5]);
      }
      func_0x827a1f50(param_1[5],0);
      param_1[5] = -1;
    }
  }
  else {
    if (param_1[8] == 0) goto LAB_8224a9a4;
    func_0x827a2698(param_1[9]);
  }
  if (param_1[3] != 0) {
    func_0x8279dfd0(param_1[3],0);
  }
  param_1[3] = 0;
LAB_8224a9a4:
  param_1[3] = 0;
  return 1;
}

