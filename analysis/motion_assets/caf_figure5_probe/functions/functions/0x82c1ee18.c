// rea decompile_all
// name: entry
// address: 0x82c1ee18
// body: available
// range: 0x82c1ee18-0x82c1efff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d680e79d1741ff043af3a98328a276d877a4fec44e6ba2e162ef9132df8a9cd5
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c1effc to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure5_probe/seeds.tsv (sha256 64303da7d92f5d22a6da864b1bac51356795ddeb9f41e44f7b51c229494881bc: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  undefined4 uVar1;
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined8 in_r0;
  int iVar5;
  int iVar7;
  undefined8 uVar6;
  undefined4 uVar8;
  undefined4 *puVar9;
  undefined **ppuVar10;
  undefined1 auVar11 [16];
  
  iVar7 = FUN_82efc904();
  func_0x82249268();
  ppuVar10 = &PTR_DAT_83335c70;
  puVar9 = (undefined4 *)(iVar7 + 0x14c);
  do {
    if (*ppuVar10 == (undefined *)0x0) {
      uVar8 = 0xffffffff;
    }
    else {
      uVar6 = func_0x82754e18();
      uVar8 = func_0x82754e90(iVar7,uVar6);
    }
    iVar5 = (int)in_r0;
    ppuVar10 = ppuVar10 + 1;
    puVar9 = puVar9 + 1;
    *puVar9 = uVar8;
  } while ((int)ppuVar10 < -0x7ccca320);
  if (*(int *)(iVar7 + 0x150) == -1) {
    *(int *)(iVar7 + 0x150) = 0;
  }
  func_0x82c1ed58(iVar7,2,8);
  func_0x82c1ed58(iVar7,8,10);
  func_0x82c1ed58(iVar7,10,0xc);
  func_0x82c1ed58(iVar7,0xc,0xe);
  func_0x82c1ed58(iVar7,9,0xb);
  func_0x82c1ed58(iVar7,0xb,0xd);
  func_0x82c1ed58(iVar7,0xd,0xf);
  func_0x82c1ed58(iVar7,3,4);
  func_0x82c1ed58(iVar7,4,5);
  func_0x82c1ed58(iVar7,5,6);
  func_0x82c1ed58(iVar7,5,0x10);
  func_0x82c1ed58(iVar7,5,0x11);
  func_0x82c1ed58(iVar7,6,7);
  func_0x82c1ed58(iVar7,0x10,0x12);
  func_0x82c1ed58(iVar7,0x12,0x14);
  func_0x82c1ed58(iVar7,0x14,0x16);
  func_0x82c1ed58(iVar7,0x11,0x13);
  func_0x82c1ed58(iVar7,0x13,0x15);
  func_0x82c1ed58(iVar7,0x15,0x17);
  auVar11 = vectorSplatImmediateSignedWord128(0);
  *(undefined4 *)(iVar7 + 0x1c0) = 0;
  auVar11 = vectorUnpackD3D128(auVar11,4);
  uVar8 = auVar11._8_4_;
  uVar1 = auVar11._12_4_;
  uVar6 = auVar11._8_8_;
  auVar4._0_8_ = uVar6;
  auVar4._8_4_ = uVar1;
  auVar4._12_4_ = uVar1;
  *(undefined1 (*) [16])(iVar5 + iVar7 + 0x1d0 & 0xfffffff0) = auVar4;
  auVar3._0_8_ = uVar6;
  auVar3._8_4_ = uVar1;
  auVar3._12_4_ = uVar8;
  *(undefined1 (*) [16])(iVar7 + 0x1e0U & 0xfffffff0) = auVar3;
  auVar2._0_8_ = uVar6;
  auVar2._8_4_ = uVar1;
  auVar2._12_4_ = uVar8;
  *(undefined1 (*) [16])(iVar7 + 0x1f0U & 0xfffffff0) = auVar2;
  auVar11._0_8_ = uVar6;
  auVar11._8_4_ = uVar1;
  auVar11._12_4_ = uVar8;
  *(undefined1 (*) [16])(iVar7 + 0x200U & 0xfffffff0) = auVar11;
  FUN_82efc954();
  return;
}

