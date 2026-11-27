// rea decompile_all
// name: entry
// address: 0x8223c760
// body: available
// range: 0x8223c760-0x8223c8a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b22f5b7901afb08f9fd5763ad0ebb14d5a7aeb2015094d4ab79f684aab17c108
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_probe/seeds.tsv (sha256 65a5e2bafb7b731416bf1a1b77e82f05ae1ed14f36b9bfa30a9696cda2f113c2: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * entry(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  longlong lVar3;
  
  param_1[4] = param_2;
  param_1[5] = 0;
  *param_1 = &DAT_82001730;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 1;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  iVar1 = func_0x8279d3b0();
  if (iVar1 == 0) {
    iVar1 = func_0x8279dd90(1,1);
  }
  else {
    iVar1 = func_0x8279cf88(4);
  }
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = func_0x8223a9a0();
  }
  param_1[3] = uVar2;
  iVar1 = func_0x8279d3b0();
  if (iVar1 == 0) {
    uVar2 = func_0x8279dd90(8,2);
  }
  else {
    uVar2 = func_0x8279cf88(0x7c);
  }
  param_1[1] = uVar2;
  lVar3 = ((ulonglong)(uint)param_1[4] & 0x3fffffff) << 2;
  if (0x3fffffff < (uint)param_1[4]) {
    lVar3 = -1;
  }
  iVar1 = func_0x8279d3b0();
  if (iVar1 == 0) {
    uVar2 = func_0x8279dd90((lVar3 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar2 = func_0x8279cf88(lVar3);
  }
  param_1[2] = uVar2;
  FUN_82efca20(param_1[1],0,0x7c);
  FUN_82efca20(param_1[2],0,param_1[4] << 2);
  func_0x8223ab80(param_1);
  return param_1;
}

