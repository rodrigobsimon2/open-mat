// rea decompile_all
// name: FUN_82b74b08
// address: 0x82b74b08
// body: available
// range: 0x82b74b08-0x82b74f63 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b74b08(undefined8 param_1,longlong param_2,longlong param_3,int param_4,int param_5,
                 ulonglong param_6,int param_7)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iVar9;
  int iVar10;
  ulonglong uVar8;
  int iVar11;
  longlong lVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  uint uVar15;
  undefined4 uVar16;
  undefined4 *puVar17;
  int iVar18;
  int iVar19;
  longlong lVar20;
  int iVar21;
  undefined4 uStack_b4;
  int local_b0 [44];
  
  iVar9 = FUN_82efc8e0();
  lVar20 = (param_6 & 0x3fffffff) << 2;
  if (0x3fffffff < (param_6 & 0xffffffff)) {
    lVar20 = -1;
  }
  iVar10 = func_0x8279d3b0();
  if (iVar10 == 0) {
    uVar8 = func_0x8279dd90((lVar20 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar8 = func_0x8279cf88(lVar20);
  }
  iVar18 = (int)param_3;
  uVar13 = 0;
  iVar21 = 0;
  iVar19 = 0;
  iVar10 = (iVar18 * param_4) / 100;
  iVar1 = (iVar18 * param_5) / 100;
  iVar11 = 0;
  if (0 < iVar18) {
    lVar20 = uVar8 - 4;
    lVar12 = param_2 + 0x14;
    do {
      iVar2 = ((int *)lVar12)[-1];
      iVar3 = *(int *)lVar12;
      if ((iVar21 < iVar10) && ((iVar2 == 7 || (((iVar2 == 10 || (iVar2 == 0xb)) && (iVar3 == 7)))))
         ) {
        iVar21 = iVar21 + 1;
      }
      else if ((iVar19 < iVar1) && (((iVar2 == 8 || (iVar3 == 8)) || (iVar2 == 9)))) {
        iVar19 = iVar19 + 1;
      }
      else {
        lVar20 = lVar20 + 4;
        *(int *)lVar20 = iVar11;
        uVar13 = uVar13 + 1;
      }
      iVar11 = iVar11 + 1;
      lVar12 = lVar12 + 0x30;
      param_3 = param_3 + -1;
    } while (param_3 != 0);
  }
  if (iVar19 + iVar21 < iVar1 + iVar10) {
    lVar20 = (uVar13 & 0x3fffffff) * 4 + uVar8;
    do {
      if ((int)uVar13 < 1) break;
      iVar11 = *(int *)(iVar9 + 0x47408);
      uVar15 = iVar11 + 1;
      trapWord(6,uVar13,0);
      *(uint *)(iVar9 + 0x47408) = uVar15;
      uVar15 = *(int *)(((uVar15 & 0x1f) + 0x11d04) * 4 + iVar9) + *(int *)(iVar9 + 0x4740c) +
               uVar15 & 0x1f;
      *(uint *)(iVar9 + 0x4740c) = uVar15;
      uVar14 = (ulonglong)*(uint *)((uVar15 + 0x11d04) * 4 + iVar9);
      iVar2 = (int)((uVar14 - (longlong)(int)(uVar14 / (uVar13 & 0xffffffff)) *
                              (longlong)(int)uVar13 & 0x3fffffff) << 2);
      iVar3 = (int)uVar8;
      iVar7 = (int)param_2;
      iVar4 = *(int *)(iVar2 + iVar3) * 0x30 + iVar7;
      iVar5 = (int)lVar20;
      if (*(int *)(iVar4 + 0x10) == 5) {
        *(undefined4 *)(iVar4 + 0x14) = 7;
        uVar16 = *(undefined4 *)(iVar5 + -4);
LAB_82b74da4:
        iVar21 = iVar21 + 1;
LAB_82b74da8:
        *(undefined4 *)(iVar2 + iVar3) = uVar16;
      }
      else {
        if (*(int *)(iVar4 + 0x10) == 6) {
          *(undefined4 *)(iVar4 + 0x14) = 8;
          iVar19 = iVar19 + 1;
          uVar16 = *(undefined4 *)(iVar5 + -4);
          goto LAB_82b74da8;
        }
        if (iVar1 <= iVar19) {
LAB_82b74d88:
          *(undefined4 *)(*(int *)(iVar2 + iVar3) * 0x30 + iVar7 + 0x14) = 7;
          uVar16 = *(undefined4 *)(iVar5 + -4);
          goto LAB_82b74da4;
        }
        if (iVar21 < iVar10) {
          uVar15 = iVar11 + 2;
          *(uint *)(iVar9 + 0x47408) = uVar15;
          uVar15 = *(int *)(((uVar15 & 0x1f) + 0x11d04) * 4 + iVar9) + *(uint *)(iVar9 + 0x4740c) +
                   uVar15 & 0x1f;
          *(uint *)(iVar9 + 0x4740c) = uVar15;
          if ((*(uint *)((uVar15 + 0x11d04) * 4 + iVar9) & 1) != 0) goto LAB_82b74d88;
        }
        iVar19 = iVar19 + 1;
        *(undefined4 *)(*(int *)(iVar2 + iVar3) * 0x30 + iVar7 + 0x14) = 8;
        *(undefined4 *)(iVar2 + iVar3) = *(undefined4 *)(iVar5 + -4);
      }
      lVar20 = lVar20 + -4;
      uVar13 = uVar13 - 1;
    } while (iVar19 + iVar21 < iVar1 + iVar10);
  }
  puVar17 = &uStack_b4;
  lVar20 = 0xc;
  do {
    puVar17 = puVar17 + 1;
    *puVar17 = 0;
    lVar20 = lVar20 + -1;
  } while (lVar20 != 0);
  uVar13 = 0;
  if (0 < iVar18) {
    param_2 = param_2 + 0x14;
    do {
      piVar6 = (int *)param_2;
      iVar10 = piVar6[-1];
      if (((iVar10 != 7) && (iVar10 != 8)) && ((*piVar6 != 7 && (*piVar6 != 8)))) {
        if (iVar10 == 6) {
          *piVar6 = 0xb;
        }
        else if (piVar6[1] == 0) {
          *piVar6 = *(int *)(&DAT_83336bb4 + piVar6[2] * 4);
        }
        else {
          *piVar6 = 10;
        }
      }
      if (param_7 != 0) {
        piVar6[5] = 1;
        if ((*(int *)(iVar9 + 0x4393c) == 0) ||
           (iVar10 = func_0x82be03b8(*(int *)(iVar9 + 0x4393c),*(undefined4 *)(piVar6[-4] + 0x10)),
           iVar10 == 0)) {
          uVar14 = uVar13 - (((uVar13 & 0xffffffff) / 10) * 10 & 0xfffffffe);
          piVar6[6] = (int)((uVar14 + (uVar14 & 0x3fffffff) * 4 & 0xffffffff) << 1);
        }
        else {
          uVar14 = 0;
          if ((char *)piVar6[-4] != (char *)0x0) {
            uVar14 = (ulonglong)*(char *)piVar6[-4];
            uVar14 = -(((uVar14 & 0xffffffff) >> 0x1f) + (ulonglong)(uVar14 < 0xc)) & uVar14;
          }
          iVar1 = (int)((uVar14 & 0xffffffff) << 2);
          iVar10 = *(int *)((int)local_b0 + iVar1);
          *(int *)((int)local_b0 + iVar1) = iVar10 + 1;
          piVar6[6] = (iVar10 % 0xf) * 0x14;
        }
      }
      uVar13 = uVar13 + 1;
      param_2 = param_2 + 0x30;
    } while ((int)uVar13 < iVar18);
  }
  if ((uVar8 & 0xffffffff) != 0) {
    func_0x8279dfd0(uVar8,2);
  }
  return;
}

