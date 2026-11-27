// rea decompile_all
// name: FUN_82c32e50
// address: 0x82c32e50
// body: available
// range: 0x82c32e50-0x82c330fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_82c32e50(undefined8 param_1,int param_2)

{
  char cVar1;
  char cVar2;
  undefined4 uVar3;
  int *piVar7;
  int iVar8;
  ulonglong uVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  int iVar9;
  int iVar10;
  undefined **ppuVar11;
  char *pcVar12;
  int iVar13;
  char *pcVar14;
  int *piVar15;
  int iVar16;
  double dVar17;
  double dVar18;
  undefined1 auStack_b0 [32];
  undefined1 auStack_90 [144];
  
  piVar7 = (int *)FUN_82efc8f4();
  *piVar7 = param_2;
  piVar7[3] = 0;
  piVar7[4] = 0;
  piVar7[0x18] = 0;
  piVar7[0x19] = 0;
  piVar7[8] = 0;
  dVar18 = 0.0;
  piVar7[9] = 0;
  dVar17 = 1.0;
  piVar7[0xe] = 0;
  piVar15 = piVar7 + 0x18;
  piVar7[0xd] = 0;
  piVar7[0xc] = 0;
  piVar7[0xf] = 0x3f800000;
  piVar7[0x12] = 0;
  piVar7[0x11] = 0;
  piVar7[0x10] = 0;
  piVar7[0x13] = 0x3f800000;
  piVar7[0x16] = 0;
  piVar7[0x15] = 0;
  piVar7[0x14] = 0;
  piVar7[0x17] = 0x3f800000;
  uVar3 = DAT_835749c4;
  iVar8 = func_0x8224a5b8(DAT_835749c4,0xffffffff82139e18,auStack_90);
  if ((iVar8 != 0) && (uVar4 = func_0x8224c598(uVar3,auStack_90,0), (uVar4 & 0xffffffff) != 0)) {
    uVar5 = func_0x82249e18();
    func_0x827a8198(auStack_b0,uVar5,0);
    iVar16 = 0;
    iVar8 = 0;
    do {
      if ((*(int *)((int)&PTR_s_frac_nose_l_dat_83335794 + iVar8) != 0) &&
         (uVar6 = func_0x82c67238(auStack_b0), (uVar6 & 0xffffffff) != 0)) {
        iVar8 = FUN_827a4b28(uVar6,0,0,0);
        piVar7[iVar16 + 0x18] = iVar8;
      }
      iVar16 = iVar16 + 1;
      iVar8 = iVar16 * 4;
    } while (iVar16 < 2);
    func_0x8224bc88(DAT_835749c4,uVar4);
    func_0x827a8250(auStack_b0);
  }
  iVar8 = *piVar7;
  if (iVar8 == 0) {
    piVar7[1] = -1;
    piVar7[2] = -1;
    piVar7[8] = -1;
    piVar7[9] = -0x40800000;
    piVar7[0xe] = (int)(float)dVar18;
    piVar7[0xd] = (int)(float)dVar18;
    piVar7[0xc] = (int)(float)dVar18;
    piVar7[0xf] = (int)(float)dVar17;
    piVar7[0x12] = (int)(float)dVar18;
    piVar7[0x11] = (int)(float)dVar18;
    piVar7[0x10] = (int)(float)dVar18;
    piVar7[0x13] = (int)(float)dVar17;
    piVar7[0x16] = (int)(float)dVar18;
    piVar7[0x15] = (int)(float)dVar18;
    piVar7[0x14] = (int)(float)dVar18;
    piVar7[0x17] = (int)(float)dVar17;
  }
  else {
    if (PTR_s_hana_bone_83335790 == (undefined *)0x0) {
      iVar8 = -1;
    }
    else {
      uVar5 = func_0x82754e18();
      iVar8 = func_0x82754e90(iVar8,uVar5);
    }
    piVar7[8] = iVar8;
    iVar8 = 0;
    do {
      if (*piVar15 != 0) {
        iVar9 = 0;
        iVar16 = 0;
        do {
          if (*(int *)(*piVar15 + 4) <= iVar9) break;
          iVar13 = iVar9 + iVar8 + 1;
          iVar10 = 0;
          piVar7[iVar13] = -1;
          ppuVar11 = &PTR_s_hana_bone_83335790;
          do {
            pcVar12 = *ppuVar11;
            pcVar14 = (char *)(*(int *)(*piVar15 + 8) + iVar16);
            do {
              cVar1 = *pcVar14;
              cVar2 = *pcVar12;
              if (cVar1 == '\0') break;
              pcVar14 = pcVar14 + 1;
              pcVar12 = pcVar12 + 1;
            } while (cVar1 == cVar2);
            if (cVar1 == cVar2) {
              piVar7[iVar13] = iVar10;
              break;
            }
            ppuVar11 = ppuVar11 + 1;
            iVar10 = iVar10 + 1;
          } while ((int)ppuVar11 < -0x7ccca86c);
          iVar16 = iVar16 + 0x44;
          iVar9 = iVar9 + 1;
        } while (iVar16 < 0x44);
      }
      iVar8 = iVar8 + 1;
      piVar15 = piVar15 + 1;
    } while (iVar8 < 2);
  }
  return piVar7;
}

