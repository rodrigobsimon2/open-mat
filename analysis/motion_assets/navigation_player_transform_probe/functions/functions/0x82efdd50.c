// rea decompile_all
// name: FUN_82efdd50
// address: 0x82efdd50
// body: available
// range: 0x82efdd50-0x82efe0d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cb09a7b6ca18cab77f522e465fb84b8fff331e64d64777d91c399f0ab4b2901d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82efdd88 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_player_transform_probe/seeds.tsv (sha256 e1e569c5f61999cd45e2776c351f24417eb5fa2e00834272af8ecd92f1817e27: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82efdd50(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  undefined1 uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  ulonglong uVar5;
  undefined4 *puVar6;
  int iVar7;
  code *pcVar8;
  ulonglong uVar9;
  undefined1 *puVar11;
  ulonglong uVar10;
  longlong lVar12;
  uint *puVar13;
  uint *puVar14;
  uint *puVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  uint auStack_154 [32];
  uint auStack_d4 [53];
  
  uVar5 = FUN_82efc8f0();
  if (((((uVar5 & 0xffffffff) == 0) && ((param_2 & 0xffffffff) != 0)) ||
      ((param_3 & 0xffffffff) == 0)) || ((param_4 & 0xffffffff) == 0)) {
    puVar6 = (undefined4 *)func_0x82f03c60();
    *puVar6 = 0x16;
    FUN_82efe360();
  }
  else if (1 < (param_2 & 0xffffffff)) {
    lVar12 = 0;
    puVar14 = auStack_d4;
    uVar16 = (longlong)((int)param_2 + -1) * (longlong)(int)param_3 + uVar5;
    puVar13 = auStack_154;
LAB_82efddc8:
    while( true ) {
      trapWord(6,param_3,0);
      uVar9 = (uVar16 - uVar5 & 0xffffffff) / (param_3 & 0xffffffff) + 1;
      pcVar8 = (code *)param_4;
      if ((uVar9 & 0xffffffff) < 9) break;
      uVar9 = (longlong)(int)((uint)uVar9 >> 1) * (longlong)(int)param_3 + uVar5;
      iVar7 = (*pcVar8)(uVar5,uVar9);
      uVar3 = (uint)uVar5;
      if ((0 < iVar7) && ((uVar5 & 0xffffffff) != (uVar9 & 0xffffffff))) {
        iVar7 = uVar3 - (int)uVar9;
        uVar17 = uVar9;
        uVar18 = param_3;
        do {
          puVar11 = (undefined1 *)uVar17;
          uVar1 = puVar11[iVar7];
          puVar11[iVar7] = *puVar11;
          *puVar11 = uVar1;
          uVar17 = uVar17 + 1;
          uVar18 = uVar18 - 1;
        } while (uVar18 != 0);
      }
      iVar7 = (*pcVar8)(uVar5,uVar16);
      uVar2 = (uint)uVar16;
      if ((0 < iVar7) && ((uVar5 & 0xffffffff) != (uVar16 & 0xffffffff))) {
        uVar17 = uVar16;
        uVar18 = param_3;
        do {
          puVar11 = (undefined1 *)uVar17;
          uVar1 = puVar11[uVar3 - uVar2];
          puVar11[uVar3 - uVar2] = *puVar11;
          *puVar11 = uVar1;
          uVar17 = uVar17 + 1;
          uVar18 = uVar18 - 1;
        } while (uVar18 != 0);
      }
      iVar7 = (*pcVar8)(uVar9,uVar16);
      uVar17 = uVar16;
      uVar18 = uVar5;
      if ((0 < iVar7) && ((uVar9 & 0xffffffff) != (uVar16 & 0xffffffff))) {
        iVar7 = (int)uVar9 - uVar2;
        uVar10 = uVar16;
        uVar19 = param_3;
        do {
          puVar11 = (undefined1 *)uVar10;
          uVar1 = puVar11[iVar7];
          puVar11[iVar7] = *puVar11;
          *puVar11 = uVar1;
          uVar10 = uVar10 + 1;
          uVar19 = uVar19 - 1;
        } while (uVar19 != 0);
      }
LAB_82efdf5c:
      if ((uVar18 & 0xffffffff) < (uVar9 & 0xffffffff)) {
        do {
          uVar18 = uVar18 + param_3;
          if ((uVar9 & 0xffffffff) <= (uVar18 & 0xffffffff)) goto LAB_82efdf90;
          iVar7 = (*pcVar8)(uVar18,uVar9);
        } while (iVar7 < 1);
        if ((uVar9 & 0xffffffff) <= (uVar18 & 0xffffffff)) goto LAB_82efdf90;
      }
      else {
LAB_82efdf90:
        do {
          uVar18 = uVar18 + param_3;
          if ((uVar16 & 0xffffffff) < (uVar18 & 0xffffffff)) break;
          iVar7 = (*pcVar8)(uVar18,uVar9);
        } while (iVar7 < 1);
      }
      do {
        uVar17 = uVar17 - param_3;
        if ((uVar17 & 0xffffffff) <= (uVar9 & 0xffffffff)) break;
        iVar7 = (*pcVar8)(uVar17,uVar9);
      } while (0 < iVar7);
      uVar4 = (uint)uVar18;
      if ((uVar18 & 0xffffffff) <= (uVar17 & 0xffffffff)) {
        if ((uVar18 & 0xffffffff) != (uVar17 & 0xffffffff)) {
          iVar7 = uVar4 - (int)uVar17;
          uVar10 = uVar17;
          uVar19 = param_3;
          do {
            puVar11 = (undefined1 *)uVar10;
            uVar1 = puVar11[iVar7];
            puVar11[iVar7] = *puVar11;
            *puVar11 = uVar1;
            uVar10 = uVar10 + 1;
            uVar19 = uVar19 - 1;
          } while (uVar19 != 0);
        }
        if ((uVar9 & 0xffffffff) == (uVar17 & 0xffffffff)) {
          uVar9 = uVar18;
        }
        goto LAB_82efdf5c;
      }
      uVar17 = uVar17 + param_3;
      if ((uVar9 & 0xffffffff) < (uVar17 & 0xffffffff)) {
        do {
          uVar17 = uVar17 - param_3;
          if ((uVar17 & 0xffffffff) <= (uVar9 & 0xffffffff)) goto LAB_82efe050;
          iVar7 = (*pcVar8)(uVar17,uVar9);
        } while (iVar7 == 0);
        if ((uVar17 & 0xffffffff) <= (uVar9 & 0xffffffff)) goto LAB_82efe050;
      }
      else {
LAB_82efe050:
        do {
          uVar17 = uVar17 - param_3;
          if ((uVar17 & 0xffffffff) <= (uVar5 & 0xffffffff)) break;
          iVar7 = (*pcVar8)(uVar17,uVar9);
        } while (iVar7 == 0);
      }
      if ((int)((uint)uVar17 - uVar3) < (int)(uVar2 - uVar4)) goto LAB_82efe0b0;
      if ((uVar5 & 0xffffffff) < (uVar17 & 0xffffffff)) {
        puVar14[1] = uVar3;
        lVar12 = lVar12 + 1;
        puVar13[1] = (uint)uVar17;
        puVar14 = puVar14 + 1;
        puVar13 = puVar13 + 1;
      }
      uVar5 = uVar18;
      puVar15 = puVar14;
      if ((uVar16 & 0xffffffff) <= (uVar18 & 0xffffffff)) goto LAB_82efde60;
    }
    puVar15 = puVar14;
    if ((uVar5 & 0xffffffff) < (uVar16 & 0xffffffff)) {
      do {
        uVar9 = uVar5;
        uVar17 = uVar5 + param_3;
        if ((uVar5 + param_3 & 0xffffffff) <= (uVar16 & 0xffffffff)) {
          do {
            iVar7 = (*pcVar8)(uVar17,uVar9);
            if (0 < iVar7) {
              uVar9 = uVar17;
            }
            uVar17 = uVar17 + param_3;
          } while ((uVar17 & 0xffffffff) <= (uVar16 & 0xffffffff));
        }
        if ((uVar9 & 0xffffffff) != (uVar16 & 0xffffffff)) {
          iVar7 = (int)uVar9 - (int)uVar16;
          uVar9 = uVar16;
          uVar17 = param_3;
          do {
            puVar11 = (undefined1 *)uVar9;
            uVar1 = puVar11[iVar7];
            puVar11[iVar7] = *puVar11;
            *puVar11 = uVar1;
            uVar9 = uVar9 + 1;
            uVar17 = uVar17 - 1;
          } while (uVar17 != 0);
        }
        uVar16 = uVar16 - param_3;
      } while ((uVar5 & 0xffffffff) < (uVar16 & 0xffffffff));
    }
    goto LAB_82efde60;
  }
LAB_82efdd84:
  FUN_82efc940();
  return;
LAB_82efe0b0:
  if ((uVar18 & 0xffffffff) < (uVar16 & 0xffffffff)) {
    puVar14 = puVar14 + 1;
    *puVar14 = uVar4;
    lVar12 = lVar12 + 1;
    puVar13 = puVar13 + 1;
    *puVar13 = uVar2;
  }
  uVar16 = uVar17;
  puVar15 = puVar14;
  if ((uVar17 & 0xffffffff) <= (uVar5 & 0xffffffff)) {
LAB_82efde60:
    lVar12 = lVar12 + -1;
    puVar14 = puVar15 + -1;
    if (-1 < lVar12) {
      uVar5 = (ulonglong)*puVar15;
      uVar16 = (ulonglong)*puVar13;
      puVar13 = puVar13 + -1;
      goto LAB_82efddc8;
    }
    goto LAB_82efdd84;
  }
  goto LAB_82efddc8;
}

