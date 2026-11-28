// rea decompile_all
// name: entry
// address: 0x82bd0370
// body: available
// range: 0x82bd0370-0x82bd05ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c1d0544fbdf5cb74e9adc6f88dc615566fb126ef86d5b17a02ceb2eca6473ac1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82bd0398 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82bd05a8 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ycx_loader_probe/seeds.tsv (sha256 bb1be1ebf65682ebcb5ecde40f085e03d80a6234d3dd33f380b99c933b405edb: 1 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 0 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  undefined *puVar1;
  int iVar3;
  int iVar4;
  undefined8 uVar2;
  undefined4 uVar5;
  longlong lVar6;
  undefined **ppuVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 uStack_104;
  undefined *puStack_100;
  undefined *puStack_fc;
  undefined *puStack_f8;
  undefined *puStack_f4;
  undefined *puStack_f0;
  undefined *puStack_ec;
  undefined *puStack_e8;
  undefined4 uStack_e0;
  undefined *puStack_dc;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  char *pcStack_d0;
  undefined4 uStack_cc;
  int iStack_c8;
  undefined *puStack_c4;
  undefined4 uStack_c0;
  int iStack_bc;
  char *pcStack_b8;
  undefined4 uStack_b4;
  int iStack_b0;
  undefined *puStack_ac;
  undefined4 uStack_a8;
  int iStack_a4;
  undefined *puStack_a0;
  undefined4 uStack_9c;
  int iStack_98;
  undefined *puStack_94;
  undefined4 uStack_90;
  int iStack_8c;
  undefined *puStack_88;
  undefined4 uStack_84;
  int iStack_80;
  char *pcStack_7c;
  undefined4 uStack_78;
  undefined1 auStack_70 [112];
  
  iVar3 = FUN_82efc8f8();
  if (iRam835749c4 == 0) {
    FUN_82efc948(0);
    return;
  }
  iStack_c8 = iRam835749c4;
  iStack_bc = iRam835749c4;
  iStack_b0 = iRam835749c4;
  iStack_a4 = iRam835749c4;
  iStack_98 = iRam835749c4;
  iStack_8c = iRam835749c4;
  iStack_80 = iRam835749c4;
  uStack_e0 = uRam835749f0;
  uStack_d4 = uRam835749f0;
  *(undefined4 *)(iVar3 + 0x9c8) = 0;
  puStack_dc = &UNK_82135bdc;
  uStack_d8 = 0;
  pcStack_d0 = "sys/ragd_ref";
  puStack_c4 = &UNK_82135bc0;
  pcStack_b8 = "sys/cost";
  puStack_ac = &UNK_82135ba8;
  puStack_a0 = &UNK_82135b9c;
  puStack_94 = &UNK_82135b90;
  puStack_88 = &UNK_82135b84;
  ppuVar7 = &puStack_dc;
  pcStack_7c = "sys/col";
  puVar9 = (undefined4 *)(iVar3 + 0x224);
  uStack_cc = 0;
  lVar6 = 9;
  uStack_c0 = 1;
  uStack_b4 = 0;
  uStack_a8 = 0;
  uStack_9c = 1;
  uStack_90 = 1;
  uStack_84 = 1;
  uStack_78 = 1;
  do {
    puVar9[-1] = 0;
    *puVar9 = 0;
    puVar1 = ppuVar7[-1];
    iVar4 = func_0x8224a5b8(puVar1,*ppuVar7,auStack_70);
    if ((iVar4 != 0) && (iVar4 = func_0x8224c598(puVar1,auStack_70,0), iVar4 != 0)) {
      uVar5 = *(undefined4 *)(iVar4 + 0x10);
      uVar2 = func_0x82249e18();
      if (ppuVar7[1] != (undefined *)0x0) {
        uVar5 = func_0x82bcded0(iVar3,uVar2,uVar5);
      }
      puVar9[-1] = (int)uVar2;
      *puVar9 = uVar5;
      puVar9[1] = 0;
      func_0x8224bc88(puVar1,iVar4);
    }
    lVar6 = lVar6 + -1;
    ppuVar7 = ppuVar7 + 3;
    puVar9 = puVar9 + 3;
  } while (lVar6 != 0);
  if (*(int *)(iVar3 + 0x280) != 0) {
    puStack_100 = &UNK_82135b74;
    puStack_fc = &UNK_82135b6c;
    puStack_f8 = &UNK_82135b64;
    puStack_f4 = &UNK_82135b5c;
    puStack_f0 = &UNK_82135b54;
    puStack_ec = &UNK_82135b4c;
    puStack_e8 = &UNK_82135b44;
    func_0x827a8198(auStack_70,*(int *)(iVar3 + 0x280),0);
    puVar8 = (undefined4 *)(iVar3 + 0x3a8);
    puVar9 = &uStack_104;
    lVar6 = 7;
    do {
      puVar9 = puVar9 + 1;
      uVar5 = func_0x82c67238(auStack_70,*puVar9);
      lVar6 = lVar6 + -1;
      puVar8 = puVar8 + 1;
      *puVar8 = uVar5;
    } while (lVar6 != 0);
    func_0x827a8250(auStack_70);
  }
  FUN_82efc948(1);
  return;
}

