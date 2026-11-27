// rea decompile_all
// name: FUN_82c33860
// address: 0x82c33860
// body: available
// range: 0x82c33860-0x82c33b6b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_82c33860(undefined8 param_1,int param_2)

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
  int iVar11;
  undefined **ppuVar12;
  char *pcVar13;
  char *pcVar14;
  float *pfVar15;
  int *piVar16;
  int *piVar17;
  int *piVar18;
  longlong lVar19;
  double dVar20;
  double dVar21;
  undefined1 auStack_b0 [32];
  undefined1 auStack_90 [144];
  
  piVar7 = (int *)FUN_82efc8f4();
  *piVar7 = param_2;
  piVar17 = piVar7 + 2;
  lVar19 = 6;
  do {
    piVar17 = piVar17 + 1;
    *piVar17 = 0;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  piVar7[0xbc] = 0;
  piVar7[0xbd] = 0;
  piVar7[0xbe] = 0;
  piVar7[0xbf] = 0;
  piVar7[0xc0] = 0;
  piVar7[0xc1] = 0;
  piVar7[1] = 2;
  piVar7[2] = 2;
  lVar19 = 8;
  piVar16 = piVar7 + 0xbc;
  piVar17 = piVar7 + 0xb;
  dVar21 = 0.0;
  dVar20 = 1.0;
  do {
    piVar17[2] = 0;
    piVar17[1] = 0;
    piVar17[7] = 0;
    piVar17[6] = 0;
    piVar17[5] = 0;
    piVar17[8] = 0x3f800000;
    piVar17[0xb] = 0;
    piVar17[10] = 0;
    piVar17[9] = 0;
    piVar17[0xc] = 0x3f800000;
    piVar17[0xf] = 0;
    piVar17[0xe] = 0;
    piVar17[0xd] = 0;
    piVar17 = piVar17 + 0x10;
    *piVar17 = 0x3f800000;
    uVar3 = DAT_835749c4;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  iVar8 = func_0x8224a5b8(DAT_835749c4,0xffffffff82139e18,auStack_90);
  if ((iVar8 != 0) && (uVar4 = func_0x8224c598(uVar3,auStack_90,0), (uVar4 & 0xffffffff) != 0)) {
    uVar5 = func_0x82249e18();
    func_0x827a8198(auStack_b0,uVar5,0);
    piVar18 = &DAT_833357ec;
    piVar17 = piVar16;
    do {
      if ((*piVar18 != 0) && (uVar6 = func_0x82c67238(auStack_b0), (uVar6 & 0xffffffff) != 0)) {
        iVar8 = FUN_827a4b28(uVar6,0,0,0);
        *piVar17 = iVar8;
      }
      piVar18 = piVar18 + 1;
      piVar17 = piVar17 + 1;
    } while ((int)piVar18 < -0x7ccca7fc);
    func_0x8224bc88(DAT_835749c4,uVar4);
    func_0x827a8250(auStack_b0);
  }
  if (*piVar7 == 0) {
    FUN_82efca20(piVar7 + 0x8c,0xffffffffffffffff,0xc0);
    pfVar15 = (float *)(piVar7 + 0xb);
    lVar19 = 8;
    do {
      pfVar15[2] = -1.0;
      pfVar15[1] = -NAN;
      pfVar15[7] = (float)dVar21;
      pfVar15[6] = (float)dVar21;
      pfVar15[5] = (float)dVar21;
      pfVar15[8] = (float)dVar20;
      pfVar15[0xb] = (float)dVar21;
      pfVar15[10] = (float)dVar21;
      pfVar15[9] = (float)dVar21;
      pfVar15[0xc] = (float)dVar20;
      pfVar15[0xf] = (float)dVar21;
      pfVar15[0xe] = (float)dVar21;
      pfVar15[0xd] = (float)dVar21;
      pfVar15 = pfVar15 + 0x10;
      *pfVar15 = (float)dVar20;
      lVar19 = lVar19 + -1;
    } while (lVar19 != 0);
  }
  else {
    piVar17 = piVar7 + -4;
    ppuVar12 = &PTR_s_low_lip_00_833357cc;
    do {
      iVar8 = *piVar7;
      if (*ppuVar12 == (undefined *)0x0) {
        iVar8 = -1;
      }
      else {
        uVar5 = func_0x82754e18();
        iVar8 = func_0x82754e90(iVar8,uVar5);
      }
      ppuVar12 = ppuVar12 + 1;
      piVar17 = piVar17 + 0x10;
      *piVar17 = iVar8;
    } while ((int)ppuVar12 < -0x7ccca814);
    iVar8 = 0x8c;
    do {
      if (*piVar16 != 0) {
        iVar10 = 0;
        iVar9 = 0;
        do {
          if (*(int *)(*piVar16 + 4) <= iVar10) break;
          iVar11 = 0;
          piVar7[iVar8 + iVar10] = -1;
          ppuVar12 = &PTR_s_low_lip_00_833357cc;
          do {
            pcVar13 = *ppuVar12;
            pcVar14 = (char *)(*(int *)(*piVar16 + 8) + iVar9);
            do {
              cVar1 = *pcVar14;
              cVar2 = *pcVar13;
              if (cVar1 == '\0') break;
              pcVar14 = pcVar14 + 1;
              pcVar13 = pcVar13 + 1;
            } while (cVar1 == cVar2);
            if (cVar1 == cVar2) {
              piVar7[iVar8 + iVar10] = iVar11;
              break;
            }
            ppuVar12 = ppuVar12 + 1;
            iVar11 = iVar11 + 1;
          } while ((int)ppuVar12 < -0x7ccca814);
          iVar9 = iVar9 + 0x44;
          iVar10 = iVar10 + 1;
        } while (iVar9 < 0x220);
      }
      iVar8 = iVar8 + 8;
      piVar16 = piVar16 + 1;
    } while (iVar8 < 0xbc);
  }
  return piVar7;
}

