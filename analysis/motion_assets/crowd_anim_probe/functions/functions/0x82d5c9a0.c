// rea decompile_all
// name: FUN_82d5c9a0
// address: 0x82d5c9a0
// body: available
// range: 0x82d5c9a0-0x82d5cdf7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d5c9a0(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  undefined8 *puVar6;
  char cVar10;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  undefined8 uVar11;
  int iVar12;
  undefined2 *puVar13;
  int iVar15;
  ulonglong uVar14;
  ulonglong uVar16;
  int *piVar17;
  undefined8 uVar18;
  longlong lVar19;
  undefined4 *puVar21;
  longlong lVar20;
  longlong lVar22;
  undefined8 local_70;
  undefined1 auStack_68 [104];
  
  iVar5 = FUN_82efc8f0();
  uVar2 = *(uint *)(iVar5 + 0x388);
  uVar16 = (ulonglong)uVar2;
  if ((int)uVar2 < 1) {
    return;
  }
  if (*(int *)(iVar5 + 0x3b4) == 0) {
    if ((DAT_83532ad0 & 1) == 0) {
      DAT_83532ad0 = DAT_83532ad0 | 1;
      func_0x827a0568(0xffffffff83532ac0,0xffffffff820ea8c8);
    }
    puVar6 = (undefined8 *)func_0x8277dc80(&local_70,DAT_833c8bdc,0xffffffff83532ac0);
    local_70 = *puVar6;
    uVar18 = 0xffffffff83532ab0;
    if ((DAT_83532ad0 & 2) != 0) goto LAB_82d5cabc;
    DAT_83532ad0 = DAT_83532ad0 | 2;
    uVar11 = 0xffffffff82150000;
  }
  else {
    if ((DAT_83532ad0 & 4) == 0) {
      DAT_83532ad0 = DAT_83532ad0 | 4;
      func_0x827a0568(0xffffffff83532aa0,0xffffffff820ea8b8);
    }
    puVar6 = (undefined8 *)func_0x8277dc80(auStack_68,DAT_833c8bdc,0xffffffff83532aa0);
    local_70 = *puVar6;
    uVar18 = 0xffffffff83532a90;
    if ((DAT_83532ad0 & 8) != 0) goto LAB_82d5cabc;
    DAT_83532ad0 = DAT_83532ad0 | 8;
    uVar11 = 0xffffffff8214fff0;
  }
  func_0x827a0568(uVar18,uVar11);
LAB_82d5cabc:
  puVar6 = (undefined8 *)func_0x8277dc80(auStack_68,DAT_833c8bdc,uVar18);
  uVar18 = *puVar6;
  cVar10 = func_0x82352c50(&local_70);
  if (cVar10 == '\0') {
    lVar19 = -0x7cacd5b0;
    if ((DAT_83532ad0 & 0x10) == 0) {
      DAT_83532ad0 = DAT_83532ad0 | 0x10;
      func_0x827a0568(0xffffffff83532a50,0xffffffff820ea6bc);
      func_0x827a0568(0xffffffff83532a60,0xffffffff820ea6ac);
      func_0x827a0568(0xffffffff83532a70,0xffffffff820ea6e8);
      func_0x827a0568(0xffffffff83532a80,0xffffffff820ea6c8);
    }
    uVar9 = local_70._4_4_;
    piVar17 = (int *)(iVar5 + 0x4ec);
    do {
      iVar7 = func_0x8277b078(uVar9,lVar19);
      *piVar17 = iVar7;
      if (iVar7 == 0) {
        return;
      }
      lVar19 = lVar19 + 0x10;
      piVar17 = piVar17 + 1;
    } while ((int)lVar19 < -0x7cacd570);
    *(undefined8 *)(iVar5 + 0x504) = uVar18;
    *(undefined8 *)(iVar5 + 0x4fc) = local_70;
    iVar7 = (**(code **)(**(int **)(iVar5 + 0x130) + 0x4c))();
    uVar3 = *(uint *)(iVar7 + 0x10);
    lVar19 = ((ulonglong)uVar3 & 0x3fffffff) << 2;
    if (0x3fffffff < uVar3) {
      lVar19 = -1;
    }
    iVar8 = func_0x8279d3b0();
    if (iVar8 == 0) {
      uVar9 = func_0x8279dd90((lVar19 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar9 = func_0x8279cf88(lVar19);
    }
    *(undefined4 *)(iVar5 + 0x50c) = uVar9;
    iVar8 = 0;
    if (0 < (int)uVar3) {
      iVar12 = 0;
      iVar15 = 0;
      do {
        uVar4 = *(uint *)(iVar15 + *(int *)(iVar7 + 0x14));
        iVar1 = 0xfffe / (int)uVar4;
        trapWord(6,(ulonglong)uVar4,0);
        if (iVar1 < 1) {
          return;
        }
        iVar8 = iVar8 + 1;
        iVar15 = iVar15 + 0xb8;
        *(int *)(iVar12 + *(int *)(iVar5 + 0x50c)) = iVar1;
        iVar12 = iVar12 + 4;
      } while (iVar8 < (int)uVar3);
    }
    puVar21 = (undefined4 *)(iVar5 + 0x4e0);
    lVar19 = 2;
    uVar14 = (longlong)*(int *)(iVar5 + 0xbc) * (longlong)(int)uVar2;
    do {
      uVar9 = func_0x8236b478((uVar14 + (uVar14 & 0x7fffffff) * 2 & 0xfffffff) << 4,8,0);
      lVar19 = lVar19 + -1;
      puVar21 = puVar21 + 1;
      *puVar21 = uVar9;
    } while (lVar19 != 0);
    puVar21 = (undefined4 *)(iVar5 + 0x350);
    lVar20 = 2;
    uVar14 = (longlong)*(int *)(iVar5 + 0xbc) * (longlong)(int)uVar2;
    lVar19 = (uVar14 + (uVar14 & 0x7fffffff) * 2 & 0xfffffff) << 4;
    do {
      lVar22 = lVar19;
      if (0x5555555 < (uVar14 & 0xffffffff)) {
        lVar22 = -1;
      }
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        uVar18 = func_0x8279dd90((lVar22 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        uVar18 = func_0x8279cf88(lVar22);
      }
      puVar21 = puVar21 + 1;
      *puVar21 = (int)uVar18;
      func_0x827a4850(uVar18,lVar19);
      lVar20 = lVar20 + -1;
    } while (lVar20 != 0);
    lVar19 = ((ulonglong)uVar2 & 0x1fffffff) << 3;
    if (0x1fffffff < uVar2) {
      lVar19 = -1;
    }
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      uVar9 = func_0x8279dd90((lVar19 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar9 = func_0x8279cf88(lVar19);
    }
    *(undefined4 *)(iVar5 + 0x510) = uVar9;
    lVar19 = ((ulonglong)uVar2 & 0x1fffffff) << 3;
    if (0x1fffffff < uVar2) {
      lVar19 = -1;
    }
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      uVar9 = func_0x8279dd90((lVar19 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar9 = func_0x8279cf88(lVar19);
    }
    *(undefined4 *)(iVar5 + 0x518) = uVar9;
    if (0 < (int)uVar2) {
      iVar7 = 0;
      uVar14 = uVar16;
      do {
        puVar13 = (undefined2 *)(iVar7 + *(int *)(iVar5 + 0x510));
        *(undefined4 *)(puVar13 + 2) = 0;
        *puVar13 = 0xffff;
        puVar13[1] = 0xffff;
        puVar13 = (undefined2 *)(iVar7 + *(int *)(iVar5 + 0x518));
        iVar7 = iVar7 + 8;
        *puVar13 = 0xffff;
        puVar13[1] = 0xffff;
        *(undefined4 *)(puVar13 + 2) = 0;
        uVar14 = uVar14 - 1;
      } while (uVar14 != 0);
    }
    *(undefined4 *)(iVar5 + 0x514) = 0;
    *(undefined4 *)(iVar5 + 0x51c) = 0;
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      uVar18 = func_0x8279dd90((uVar16 + 0xf & 0xffffffff) >> 4,2);
    }
    else {
      uVar18 = func_0x8279cf88(uVar16);
    }
    *(int *)(iVar5 + 0x528) = (int)uVar18;
    FUN_82efca20(uVar18,0,uVar16);
    *(uint *)(iVar5 + 0x350) = uVar2;
    *(undefined4 *)(iVar5 + 0x35c) = 0;
  }
  return;
}

