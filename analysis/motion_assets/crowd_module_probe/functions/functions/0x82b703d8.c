// rea decompile_all
// name: FUN_82b703d8
// address: 0x82b703d8
// body: available
// range: 0x82b703d8-0x82b70963 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b703d8(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  ulonglong uVar6;
  int iVar7;
  longlong lVar8;
  int iVar10;
  longlong lVar9;
  int iVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  int *piVar14;
  longlong lVar15;
  longlong lVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  int iVar21;
  longlong lVar22;
  int local_2fd0 [16];
  int local_2f90 [16];
  int local_2f50 [1500];
  int local_17e0 [1528];
  
  uVar6 = ZEXT48(&stack0x00000000);
  iVar7 = FUN_82efc8e4();
  lVar22 = uVar6 - 0x3040;
  iVar5 = (int)lVar22;
  *(BADSPACEBASE **)iVar5 = register0x0000000c;
  uVar17 = 0;
  iVar10 = 0;
  if (DAT_8344add0 != 0) {
    iVar10 = *(int *)(DAT_8344add0 + 0x40);
  }
  lVar16 = 1;
  *(undefined4 *)(iVar5 + 0x50) = 0;
  *(undefined4 *)(iVar5 + 0x54) = 1;
  *(undefined4 *)(iVar5 + 0x58) = 2;
  uVar20 = 0;
  *(undefined4 *)(iVar5 + 0x5c) = 3;
  uVar18 = 0;
  *(undefined4 *)(iVar5 + 0x60) = 4;
  uVar19 = 0;
  if ((iVar10 < 0) || (0xfa < iVar10)) {
    if ((iVar10 < 0xfb) || (500 < iVar10)) {
      if ((iVar10 < 0x1f5) || (0x2ee < iVar10)) {
        if ((iVar10 < 0x2ef) || (900 < iVar10)) {
          uVar1 = *(uint *)(iVar7 + 0x1664);
          uVar2 = *(uint *)(iVar7 + 0x36198);
          lVar15 = 4;
          iVar21 = (int)((iVar10 + -900) * uVar1) / 100;
          iVar10 = (int)((iVar10 + -900) * uVar2) / 100;
        }
        else {
          uVar1 = *(uint *)(iVar7 + 0x1664);
          uVar2 = *(uint *)(iVar7 + 0x36198);
          lVar15 = 3;
          iVar21 = (int)((iVar10 + -0x2ee) * uVar1) / 0x96;
          iVar10 = (int)((iVar10 + -0x2ee) * uVar2) / 0x96;
        }
        uVar13 = (ulonglong)uVar1;
        uVar12 = (ulonglong)uVar2;
        lVar16 = 4;
      }
      else {
        uVar13 = (ulonglong)*(uint *)(iVar7 + 0x1664);
        uVar12 = (ulonglong)*(uint *)(iVar7 + 0x36198);
        lVar15 = 2;
        lVar16 = 3;
        iVar21 = (int)((iVar10 + -500) * *(uint *)(iVar7 + 0x1664)) / 0xfa;
        iVar10 = (int)((iVar10 + -500) * *(uint *)(iVar7 + 0x36198)) / 0xfa;
      }
    }
    else {
      uVar13 = (ulonglong)*(uint *)(iVar7 + 0x1664);
      uVar12 = (ulonglong)*(uint *)(iVar7 + 0x36198);
      lVar15 = 1;
      lVar16 = 2;
      iVar21 = (int)((iVar10 + -0xfa) * *(uint *)(iVar7 + 0x1664)) / 0xfa;
      iVar10 = (int)((iVar10 + -0xfa) * *(uint *)(iVar7 + 0x36198)) / 0xfa;
    }
  }
  else {
    uVar13 = (ulonglong)*(uint *)(iVar7 + 0x1664);
    uVar12 = (ulonglong)*(uint *)(iVar7 + 0x36198);
    lVar15 = 0;
    iVar21 = (int)(*(uint *)(iVar7 + 0x1664) * iVar10) / 0xfa;
    iVar10 = (int)(*(uint *)(iVar7 + 0x36198) * iVar10) / 0xfa;
  }
  iVar11 = 0;
  if (0 < (int)uVar13) {
    lVar9 = uVar6 - 0x2f54;
    lVar8 = uVar6 - 0x17e4;
    iVar3 = *(int *)((int)(lVar16 << 2) + iVar5 + 0x50);
    piVar14 = (int *)(iVar7 + 0x1684);
    do {
      if (iVar3 == *piVar14) {
        lVar9 = lVar9 + 4;
        *(int *)lVar9 = iVar11;
        uVar20 = uVar20 + 1;
      }
      else {
        lVar8 = lVar8 + 4;
        *(int *)lVar8 = iVar11;
        uVar18 = uVar18 + 1;
      }
      iVar11 = iVar11 + 1;
      piVar14 = piVar14 + 0xc;
      uVar13 = uVar13 - 1;
    } while (uVar13 != 0);
  }
  iVar11 = 0;
  if (0 < (int)uVar12) {
    lVar9 = uVar6 - 0x2f94;
    lVar8 = uVar6 - 0x2fd4;
    iVar3 = *(int *)((int)(lVar16 << 2) + iVar5 + 0x50);
    piVar14 = (int *)(iVar7 + 0x361b8);
    do {
      if (iVar3 == *piVar14) {
        lVar9 = lVar9 + 4;
        *(int *)lVar9 = iVar11;
        uVar19 = uVar19 + 1;
      }
      else {
        lVar8 = lVar8 + 4;
        *(int *)lVar8 = iVar11;
        uVar17 = uVar17 + 1;
      }
      iVar11 = iVar11 + 1;
      piVar14 = piVar14 + 0xc;
      uVar12 = uVar12 - 1;
    } while (uVar12 != 0);
  }
  if ((int)uVar20 < iVar21) {
    lVar8 = (uVar20 & 0x3fffffff) * 4 + lVar22 + 0xec;
    lVar9 = (uVar18 & 0x3fffffff) * 4 + (uVar6 - 0x17e0);
    do {
      if ((int)uVar18 == 0) break;
      uVar12 = func_0x827a87d0();
      lVar9 = lVar9 + -4;
      iVar3 = (int)((uVar12 - (longlong)(int)((uVar12 & 0xffffffff) / (uVar18 & 0xffffffff)) *
                              (longlong)(int)uVar18 & 0xffffffff) << 2);
      uVar20 = uVar20 + 1;
      trapWord(6,uVar18,0);
      uVar18 = uVar18 - 1;
      iVar11 = *(int *)((int)local_17e0 + iVar3);
      *(undefined4 *)((int)local_17e0 + iVar3) = *(undefined4 *)lVar9;
      uVar4 = *(undefined4 *)((int)(lVar16 << 2) + iVar5 + 0x50);
      lVar8 = lVar8 + 4;
      *(int *)lVar8 = iVar11;
      *(undefined4 *)(iVar11 * 0x30 + iVar7 + 0x1684) = uVar4;
    } while ((int)uVar20 < iVar21);
  }
  if ((int)uVar18 < *(int *)(iVar7 + 0x1664) - iVar21) {
    lVar8 = (uVar18 & 0x3fffffff) * 4 + lVar22 + 0x185c;
    lVar9 = (uVar20 & 0x3fffffff) * 4 + (uVar6 - 0x2f50);
    do {
      if ((int)uVar20 == 0) break;
      uVar12 = func_0x827a87d0();
      lVar9 = lVar9 + -4;
      iVar3 = (int)((uVar12 - (longlong)(int)((uVar12 & 0xffffffff) / (uVar20 & 0xffffffff)) *
                              (longlong)(int)uVar20 & 0xffffffff) << 2);
      uVar18 = uVar18 + 1;
      trapWord(6,uVar20,0);
      uVar20 = uVar20 - 1;
      iVar11 = *(int *)((int)local_2f50 + iVar3);
      *(undefined4 *)((int)local_2f50 + iVar3) = *(undefined4 *)lVar9;
      uVar4 = *(undefined4 *)((int)(lVar15 << 2) + iVar5 + 0x50);
      lVar8 = lVar8 + 4;
      *(int *)lVar8 = iVar11;
      *(undefined4 *)(iVar11 * 0x30 + iVar7 + 0x1684) = uVar4;
    } while ((int)uVar18 < *(int *)(iVar7 + 0x1664) - iVar21);
  }
  if ((int)uVar19 < iVar10) {
    lVar8 = (uVar19 & 0x3fffffff) * 4 + lVar22 + 0xac;
    lVar9 = (uVar17 & 0x3fffffff) * 4 + (uVar6 - 0x2fd0);
    do {
      if ((int)uVar17 == 0) break;
      uVar12 = func_0x827a87d0();
      lVar9 = lVar9 + -4;
      iVar11 = (int)((uVar12 - (longlong)(int)((uVar12 & 0xffffffff) / (uVar17 & 0xffffffff)) *
                               (longlong)(int)uVar17 & 0xffffffff) << 2);
      uVar19 = uVar19 + 1;
      trapWord(6,uVar17,0);
      uVar17 = uVar17 - 1;
      iVar21 = *(int *)((int)local_2fd0 + iVar11);
      *(undefined4 *)((int)local_2fd0 + iVar11) = *(undefined4 *)lVar9;
      uVar4 = *(undefined4 *)((int)(lVar16 << 2) + iVar5 + 0x50);
      lVar8 = lVar8 + 4;
      *(int *)lVar8 = iVar21;
      *(undefined4 *)(iVar21 * 0x30 + iVar7 + 0x361b8) = uVar4;
    } while ((int)uVar19 < iVar10);
  }
  if ((int)uVar17 < *(int *)(iVar7 + 0x36198) - iVar10) {
    lVar9 = (uVar17 & 0x3fffffff) * 4 + lVar22 + 0x6c;
    lVar22 = (uVar19 & 0x3fffffff) * 4 + (uVar6 - 0x2f90);
    do {
      if ((int)uVar19 == 0) break;
      uVar12 = func_0x827a87d0();
      lVar22 = lVar22 + -4;
      iVar11 = (int)((uVar12 - (longlong)(int)((uVar12 & 0xffffffff) / (uVar19 & 0xffffffff)) *
                               (longlong)(int)uVar19 & 0xffffffff) << 2);
      uVar17 = uVar17 + 1;
      trapWord(6,uVar19,0);
      uVar19 = uVar19 - 1;
      iVar21 = *(int *)((int)local_2f90 + iVar11);
      *(undefined4 *)((int)local_2f90 + iVar11) = *(undefined4 *)lVar22;
      uVar4 = *(undefined4 *)((int)(lVar15 << 2) + iVar5 + 0x50);
      lVar9 = lVar9 + 4;
      *(int *)lVar9 = iVar21;
      *(undefined4 *)(iVar21 * 0x30 + iVar7 + 0x361b8) = uVar4;
    } while ((int)uVar17 < *(int *)(iVar7 + 0x36198) - iVar10);
  }
  if (0 < (int)uVar20) {
    lVar22 = uVar6 - 0x2f54;
    uVar4 = *(undefined4 *)((int)(lVar16 << 2) + iVar5 + 0x50);
    do {
      lVar22 = lVar22 + 4;
      *(undefined4 *)(*(int *)lVar22 * 0x30 + iVar7 + 0x1684) = uVar4;
      uVar20 = uVar20 - 1;
    } while (uVar20 != 0);
  }
  if (0 < (int)uVar18) {
    lVar22 = uVar6 - 0x17e4;
    uVar4 = *(undefined4 *)((int)(lVar15 << 2) + iVar5 + 0x50);
    do {
      lVar22 = lVar22 + 4;
      *(undefined4 *)(*(int *)lVar22 * 0x30 + iVar7 + 0x1684) = uVar4;
      uVar18 = uVar18 - 1;
    } while (uVar18 != 0);
  }
  if (0 < (int)uVar19) {
    lVar22 = uVar6 - 0x2f94;
    uVar4 = *(undefined4 *)((int)(lVar16 << 2) + iVar5 + 0x50);
    do {
      lVar22 = lVar22 + 4;
      *(undefined4 *)(*(int *)lVar22 * 0x30 + iVar7 + 0x361b8) = uVar4;
      uVar19 = uVar19 - 1;
    } while (uVar19 != 0);
  }
  if (0 < (int)uVar17) {
    lVar22 = uVar6 - 0x2fd4;
    uVar4 = *(undefined4 *)((int)(lVar15 << 2) + iVar5 + 0x50);
    do {
      lVar22 = lVar22 + 4;
      *(undefined4 *)(*(int *)lVar22 * 0x30 + iVar7 + 0x361b8) = uVar4;
      uVar17 = uVar17 - 1;
    } while (uVar17 != 0);
  }
  return;
}

