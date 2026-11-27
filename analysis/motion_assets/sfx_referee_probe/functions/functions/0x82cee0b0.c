// rea decompile_all
// name: FUN_82cee0b0
// address: 0x82cee0b0
// body: available
// range: 0x82cee0b0-0x82cee267 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cee0b0(int *param_1)

{
  bool bVar1;
  bool bVar2;
  int iVar4;
  undefined8 uVar3;
  double dVar5;
  
  *(float *)(*param_1 + 0x3d18) = -(DAT_833c80f0 * DAT_8333a044 - *(float *)(*param_1 + 0x3d18));
  dVar5 = 0.0;
  if (*(float *)(*param_1 + 0x3d18) <= 0.0) {
    *(undefined4 *)(*param_1 + 0x3d18) = 0;
    iVar4 = *param_1;
    if (((*(int *)(iVar4 + 0x3a7c) == 0) && (*(int *)(iVar4 + 0x3e28) != 0)) &&
       (*(int *)(*(int *)(iVar4 + 0x3e28) + 0x54) != 0)) {
      func_0x82b46bb0(iVar4,0);
    }
  }
  bVar2 = true;
  func_0x82b33760();
  iVar4 = func_0x82b33c50();
  if ((iVar4 == -0x71f5c06) || (iVar4 == -0x1f5116)) {
    bVar2 = false;
  }
  if (param_1[6] < 0) {
    return 0;
  }
  iVar4 = func_0x8279f778(DAT_8333a048);
  if (((*(uint *)(iVar4 + 0xc) & 0x100) != 0) ||
     (bVar1 = false, (*(uint *)(iVar4 + 0xc) & DAT_83322404) != 0)) {
    bVar1 = true;
  }
  if (param_1[9] == 0) {
    if (!bVar1) {
      return 0;
    }
  }
  else if (!bVar1) goto LAB_82cee1dc;
  func_0x82b33760();
  func_0x82b33c68();
  bVar2 = true;
LAB_82cee1dc:
  if (*(int **)(*param_1 + 0x3e28) != (int *)0x0) {
    (**(code **)(**(int **)(*param_1 + 0x3e28) + 0x2c))();
  }
  iVar4 = *param_1;
  *(float *)(iVar4 + 0x3d14) = (float)dVar5;
  if (bVar2) {
    *(undefined4 *)(iVar4 + 0x3d10) = 0x7d3;
    uVar3 = func_0x82b31bd8();
    FUN_82b31be8(uVar3,0x15);
    FUN_827d26f8(DAT_833dfa84,0x4b159b7a,3);
  }
  else {
    *(undefined4 *)(iVar4 + 0x3d10) = 0x7d1;
  }
  return 0;
}

