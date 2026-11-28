// rea decompile_all
// name: FUN_82ceb7e0
// address: 0x82ceb7e0
// body: available
// range: 0x82ceb7e0-0x82ceb89f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82ceb7e0(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  longlong lVar4;
  
  *param_1 = param_2;
  param_1[1] = 0;
  param_1[0x17] = 0;
  param_1[2] = 1;
  param_1[5] = 0;
  lVar4 = 10;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  puVar3 = param_1 + 9;
  param_1[0x16] = 0;
  param_1[0x18] = 0;
  param_1[6] = 0xffffffff;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  do {
    puVar3 = puVar3 + 1;
    *puVar3 = 0xffffffff;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  param_1[3] = 0;
  param_1[4] = 0;
  iVar1 = func_0x8279d3b0();
  if (iVar1 == 0) {
    uVar2 = func_0x8279dd90(0x233,1);
  }
  else {
    uVar2 = func_0x8279cf88(0x2330);
  }
  param_1[0x18] = uVar2;
  return param_1;
}

