// rea decompile_all
// name: FUN_82238ee8
// address: 0x82238ee8
// body: available
// range: 0x82238ee8-0x82238f93 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82238ee8(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined8 uVar6;
  undefined8 in_r0;
  undefined4 *puVar7;
  int iVar8;
  longlong lVar9;
  int *piVar10;
  undefined1 auVar11 [16];
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  
  puVar7 = (undefined4 *)FUN_82efc904();
  piVar10 = puVar7 + 0x1d;
  lVar9 = 0x1d;
  do {
    if (-1 < *piVar10) {
      iVar8 = (**(code **)(*(int *)*puVar7 + 4))();
      auVar11 = vectorSplatImmediateSignedWord128(0);
      auVar11 = vectorUnpackD3D128(auVar11,4);
      local_40 = (undefined4)((ulonglong)*(undefined8 *)(iVar8 + 0x30) >> 0x20);
      uStack_3c = (undefined4)*(undefined8 *)(iVar8 + 0x30);
      local_38 = (undefined4)((ulonglong)*(undefined8 *)(iVar8 + 0x38) >> 0x20);
      uVar1 = auVar11._8_4_;
      uVar2 = auVar11._12_4_;
      uVar6 = auVar11._8_8_;
      auVar5._0_8_ = uVar6;
      auVar5._8_4_ = uVar2;
      auVar5._12_4_ = uVar1;
      *(undefined1 (*) [16])((int)in_r0 + iVar8 + 0x30 & 0xfffffff0) = auVar5;
      *(undefined4 *)(iVar8 + 0x38) = local_38;
      *(undefined4 *)(iVar8 + 0x34) = uStack_3c;
      *(undefined4 *)(iVar8 + 0x30) = local_40;
      auVar4._0_8_ = uVar6;
      auVar4._8_4_ = uVar2;
      auVar4._12_4_ = uVar2;
      *(undefined1 (*) [16])((int)in_r0 + iVar8 & 0xfffffff0) = auVar4;
      auVar3._0_8_ = uVar6;
      auVar3._8_4_ = uVar2;
      auVar3._12_4_ = uVar1;
      *(undefined1 (*) [16])(iVar8 + 0x10U & 0xfffffff0) = auVar3;
      auVar11._0_8_ = uVar6;
      auVar11._8_4_ = uVar2;
      auVar11._12_4_ = uVar1;
      *(undefined1 (*) [16])(iVar8 + 0x20U & 0xfffffff0) = auVar11;
    }
    lVar9 = lVar9 + -1;
    piVar10 = piVar10 + 0x1c;
  } while (lVar9 != 0);
  return;
}

