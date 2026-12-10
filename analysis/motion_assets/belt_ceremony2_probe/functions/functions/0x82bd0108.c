// rea decompile_all
// name: FUN_82bd0108
// address: 0x82bd0108
// body: available
// range: 0x82bd0108-0x82bd01db inclusive
// range: 0x82bd0254-0x82bd036f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 483c21d843dd155498350eb0826a0d05c36e34aae5a6758b5eff3a26644a012e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony2_probe/seeds.tsv (sha256 0b0963992cdfe8fc75d663fa3c615ef2ff00ccb3286691065c3ce2e20b72d812: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82bd0108(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined1 auStack_d0 [32];
  undefined1 auStack_b0 [32];
  undefined1 auStack_90 [144];
  
  iVar2 = FUN_82efc8e8();
  if (*(int *)(iVar2 + 0x38) != 0) {
    func_0x827a8198(auStack_d0,*(undefined4 *)(*(int *)(iVar2 + 0x38) + 0x3c),0);
    uVar3 = func_0x8279c638();
    uVar4 = func_0x8279c6c8();
    func_0x8279d358(uVar3);
    FUN_82efe788(auStack_90,&DAT_8200f48c,*(undefined4 *)(iVar2 + 0x1c));
    iVar7 = 0;
    uVar6 = 1;
    do {
      FUN_82efe788(auStack_b0,(&PTR_s__s_ymx_83333da0)[iVar7 * 2],auStack_90);
      if (*(int *)(iVar2 + 0x3f8) == 0) goto switchD_82bd01d8_caseD_8;
      switch(iVar7) {
      case 0:
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
      case 6:
      case 7:
      case 0xf:
      case 0x11:
      case 0x12:
      case 0x13:
        goto switchD_82bd01d8_caseD_0;
      case 0xc:
        uVar3 = 3;
        goto LAB_82bd02c0;
      case 0x17:
        func_0x8279fe68(auStack_b0,0x20,"hairConfig.txt");
        break;
      case 0x18:
        func_0x8279fe68(auStack_b0,0x20,"hairConfigHut.txt");
        break;
      case 0x19:
        func_0x8279fe68(auStack_b0,0x20,"hairCol.hkx");
        break;
      case 0x1a:
        func_0x8279fe68(auStack_b0,0x20,"hairShape.hkx");
        break;
      case 0x1b:
        uVar3 = 0;
        goto LAB_82bd02c0;
      case 0x1c:
        uVar3 = 1;
        goto LAB_82bd02c0;
      case 0x1d:
        uVar3 = 2;
LAB_82bd02c0:
        func_0x827e8418(uVar3,auStack_b0);
      }
switchD_82bd01d8_caseD_8:
      iVar5 = func_0x827a7cd8(auStack_d0,auStack_b0);
      if ((iVar5 != -1) && ((*(uint *)(iVar2 + 0x30) & uVar6) != 0)) {
        iVar1 = (iVar7 + 4) * 0x10;
        uVar3 = func_0x827a7e90(auStack_d0,iVar5);
        *(undefined4 *)(iVar1 + iVar2) = uVar3;
        uVar3 = func_0x827a7b78(auStack_d0,iVar5);
        iVar5 = iVar7 * 0x10 + iVar2;
        *(undefined4 *)(iVar5 + 0x48) = uVar3;
        if ((&DAT_83333da4)[iVar7 * 2] != 0) {
          uVar3 = func_0x82bcded0(iVar2,*(undefined4 *)(iVar1 + iVar2),uVar3);
          *(undefined4 *)(iVar5 + 0x48) = uVar3;
        }
      }
switchD_82bd01d8_caseD_0:
      iVar7 = iVar7 + 1;
      uVar6 = uVar6 << 1 | uVar6 >> 0x1f;
    } while (iVar7 < 0x1e);
    func_0x8279d358(uVar4);
    func_0x827a8250(auStack_d0);
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

