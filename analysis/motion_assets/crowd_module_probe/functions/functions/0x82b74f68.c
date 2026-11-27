// rea decompile_all
// name: FUN_82b74f68
// address: 0x82b74f68
// body: available
// range: 0x82b74f68-0x82b753eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b74f68(undefined8 param_1,longlong param_2,longlong param_3,int param_4,int param_5,
                 ulonglong param_6,int param_7,int param_8)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iVar10;
  int iVar11;
  ulonglong uVar8;
  ulonglong uVar9;
  int iVar12;
  int iVar13;
  longlong lVar14;
  ulonglong uVar15;
  uint uVar16;
  undefined4 *puVar17;
  int iVar18;
  int iVar19;
  longlong lVar20;
  int iVar21;
  undefined4 uStack_b4;
  int local_b0 [44];
  
  iVar10 = FUN_82efc8e0();
  lVar20 = (param_6 & 0x3fffffff) << 2;
  if (0x3fffffff < (param_6 & 0xffffffff)) {
    lVar20 = -1;
  }
  iVar11 = func_0x8279d3b0();
  if (iVar11 == 0) {
    uVar8 = func_0x8279dd90((lVar20 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar8 = func_0x8279cf88(lVar20);
  }
  iVar18 = (int)param_3;
  uVar15 = 0;
  iVar19 = 0;
  iVar21 = 0;
  iVar11 = (iVar18 * param_4) / 100;
  iVar12 = (iVar18 * param_5) / 100;
  iVar13 = 0;
  if (0 < iVar18) {
    lVar20 = uVar8 - 4;
    lVar14 = param_2 + 0x14;
    do {
      iVar2 = ((int *)lVar14)[-1];
      iVar3 = *(int *)lVar14;
      if (((param_8 == 0) && (iVar19 < iVar11)) &&
         ((iVar2 == 5 || (((iVar2 == 10 || (iVar2 == 0xb)) && (iVar3 == 5)))))) {
        iVar19 = iVar19 + 1;
      }
      else if ((iVar21 < iVar12) && (((iVar2 == 6 || (iVar3 == 6)) || (iVar2 == 9)))) {
        iVar21 = iVar21 + 1;
      }
      else {
        lVar20 = lVar20 + 4;
        *(int *)lVar20 = iVar13;
        uVar15 = uVar15 + 1;
      }
      iVar13 = iVar13 + 1;
      lVar14 = lVar14 + 0x30;
      param_3 = param_3 + -1;
    } while (param_3 != 0);
  }
  lVar20 = (uVar15 & 0x3fffffff) * 4 + uVar8;
LAB_82b750b8:
  do {
    while( true ) {
      if (param_8 == 0) {
        bVar1 = iVar21 + iVar19 < iVar12 + iVar11;
      }
      else {
        bVar1 = iVar21 < iVar12;
      }
      if ((!bVar1) || ((int)uVar15 < 1)) {
        puVar17 = &uStack_b4;
        lVar20 = 0xc;
        do {
          puVar17 = puVar17 + 1;
          *puVar17 = 0;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
        iVar11 = 0;
        if (0 < iVar18) {
          param_2 = param_2 + 0x14;
          do {
            piVar6 = (int *)param_2;
            if ((((piVar6[-1] != 5) && (piVar6[-1] != 6)) && (*piVar6 != 5)) && (*piVar6 != 6)) {
              if (piVar6[1] == 0) {
                *piVar6 = *(int *)(&DAT_83336bb4 + piVar6[2] * 4);
              }
              else {
                *piVar6 = 10;
              }
            }
            if (param_7 != 0) {
              piVar6[5] = 1;
              if ((*(int *)(iVar10 + 0x4393c) == 0) ||
                 (iVar12 = func_0x82be03b8(*(int *)(iVar10 + 0x4393c),
                                           *(undefined4 *)(piVar6[-4] + 0x10)), iVar12 == 0)) {
                iVar12 = iVar11 / 10 + (iVar11 >> 0x1f);
                piVar6[6] = (iVar11 + ((iVar12 - (iVar12 >> 0x1f)) * 5 & 0x7fffffffU) * -2) * 10;
              }
              else {
                uVar15 = 0;
                if ((char *)piVar6[-4] != (char *)0x0) {
                  uVar15 = (ulonglong)*(char *)piVar6[-4];
                  uVar15 = -(((uVar15 & 0xffffffff) >> 0x1f) + (ulonglong)(uVar15 < 0xc)) & uVar15;
                }
                iVar13 = (int)((uVar15 & 0xffffffff) << 2);
                iVar12 = *(int *)((int)local_b0 + iVar13);
                *(int *)((int)local_b0 + iVar13) = iVar12 + 1;
                piVar6[6] = (iVar12 % 0xf) * 0x14;
              }
            }
            iVar11 = iVar11 + 1;
            param_2 = param_2 + 0x30;
          } while (iVar11 < iVar18);
        }
        if ((uVar8 & 0xffffffff) != 0) {
          func_0x8279dfd0(uVar8,2);
        }
        return;
      }
      iVar13 = *(int *)(iVar10 + 0x47408);
      uVar16 = iVar13 + 1;
      *(uint *)(iVar10 + 0x47408) = uVar16;
      trapWord(6,uVar15,0);
      uVar16 = *(int *)(((uVar16 & 0x1f) + 0x11d04) * 4 + iVar10) + uVar16 +
               *(int *)(iVar10 + 0x4740c) & 0x1f;
      *(uint *)(iVar10 + 0x4740c) = uVar16;
      uVar9 = (ulonglong)*(uint *)((uVar16 + 0x11d04) * 4 + iVar10);
      iVar2 = (int)((uVar9 - (longlong)(int)(uVar9 / (uVar15 & 0xffffffff)) * (longlong)(int)uVar15
                    & 0x3fffffff) << 2);
      iVar3 = (int)uVar8;
      iVar7 = (int)param_2;
      iVar4 = *(int *)(iVar2 + iVar3) * 0x30 + iVar7;
      iVar5 = (int)lVar20;
      if (param_8 != 0) break;
      if (*(int *)(iVar4 + 0x10) == 7) {
        *(undefined4 *)(iVar4 + 0x14) = 5;
        iVar19 = iVar19 + 1;
        uVar15 = uVar15 - 1;
        lVar20 = lVar20 + -4;
        *(undefined4 *)(iVar2 + iVar3) = *(undefined4 *)(iVar5 + -4);
      }
      else {
        if (*(int *)(iVar4 + 0x10) != 8) break;
        *(undefined4 *)(iVar4 + 0x14) = 6;
        iVar21 = iVar21 + 1;
        uVar15 = uVar15 - 1;
        lVar20 = lVar20 + -4;
        *(undefined4 *)(iVar2 + iVar3) = *(undefined4 *)(iVar5 + -4);
      }
    }
    if (iVar12 <= iVar21) {
LAB_82b75224:
      iVar19 = iVar19 + 1;
      uVar15 = uVar15 - 1;
      *(undefined4 *)(*(int *)(iVar2 + iVar3) * 0x30 + iVar7 + 0x14) = 5;
      lVar20 = lVar20 + -4;
      *(undefined4 *)(iVar2 + iVar3) = *(undefined4 *)lVar20;
      goto LAB_82b750b8;
    }
    if (iVar19 < iVar11) {
      uVar16 = iVar13 + 2;
      *(uint *)(iVar10 + 0x47408) = uVar16;
      uVar16 = *(int *)(((uVar16 & 0x1f) + 0x11d04) * 4 + iVar10) + *(uint *)(iVar10 + 0x4740c) +
               uVar16 & 0x1f;
      *(uint *)(iVar10 + 0x4740c) = uVar16;
      if ((*(uint *)((uVar16 + 0x11d04) * 4 + iVar10) & 1) != 0) goto LAB_82b75224;
    }
    iVar21 = iVar21 + 1;
    uVar15 = uVar15 - 1;
    *(undefined4 *)(*(int *)(iVar2 + iVar3) * 0x30 + iVar7 + 0x14) = 6;
    lVar20 = lVar20 + -4;
    *(undefined4 *)(iVar2 + iVar3) = *(undefined4 *)(iVar5 + -4);
  } while( true );
}

