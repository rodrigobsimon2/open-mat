// rea decompile_all
// name: FUN_82cb6e18
// address: 0x82cb6e18
// body: available
// range: 0x82cb6e18-0x82cb6f1f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 08d48c026bed7e9f6ba85b7781969f726cb50a8107b461d82467043fa1912d07
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_result_probe/seeds.tsv (sha256 e2c45094dd6d9c7b1d5f3a0934430af68b2a9569367e86f909b724a81c6a3139: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82cb6e18(undefined4 *param_1,undefined8 param_2)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = func_0x822c2840(param_2);
  if (iVar2 != 0) {
    sVar1 = *(short *)(iVar2 + 8);
    if (sVar1 == 0x19) {
      uVar3 = 0x7a121;
      goto LAB_82cb6e9c;
    }
    if (sVar1 == 0x1b) {
      uVar3 = 0x7a122;
      goto LAB_82cb6e9c;
    }
    if (sVar1 == 0x1a) {
      uVar3 = 0x7a123;
      goto LAB_82cb6e9c;
    }
    if (sVar1 == 0x1c) {
      uVar3 = 0x7a124;
      goto LAB_82cb6e9c;
    }
  }
  uVar3 = 500000;
LAB_82cb6e9c:
  *param_1 = uVar3;
  param_1[2] = 0;
  param_1[3] = 0xffffffff;
  param_1[4] = 0;
  param_1[7] = 0;
  param_1[1] = 2;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[8] = 8;
  param_1[9] = 1;
  param_1[10] = 0;
  param_1[0xb] = 0xffffffff;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0xffffffff;
  param_1[0x10] = 0xffffffff;
  param_1[0x11] = 0xffffffff;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  return param_1;
}

