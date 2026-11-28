// rea decompile_all
// name: FUN_827df170
// address: 0x827df170
// body: available
// range: 0x827df170-0x827df777 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827df170(void)

{
  int iVar6;
  undefined8 uVar1;
  undefined8 uVar2;
  uint uVar7;
  int iVar8;
  undefined8 uVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  int iVar9;
  uint *puVar10;
  undefined4 uVar11;
  uint *puVar12;
  uint *puVar13;
  uint *puVar14;
  uint *puVar15;
  uint *puVar16;
  longlong lVar17;
  uint *puVar18;
  longlong lVar19;
  undefined1 auStack_b0 [32];
  undefined1 auStack_90 [144];
  
  iVar6 = FUN_82efc8e4();
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  uVar2 = func_0x82b29548(DAT_8344a8a8,*(undefined4 *)(iVar6 + 0x2ed1c));
  func_0x827a8198(auStack_b0,uVar2,0);
  uVar2 = func_0x827a7cd8(auStack_b0,0xffffffff820f2278);
  uVar2 = func_0x827a7e90(auStack_b0,uVar2);
  func_0x827a8198(auStack_90,uVar2,0);
  puVar15 = (uint *)(iVar6 + 0x3f29c);
  uVar7 = func_0x827a7b28(auStack_90);
  *puVar15 = uVar7;
  puVar13 = (uint *)(iVar6 + 0x3f2a0);
  if (*puVar13 != 0) {
    func_0x8279dfd0(*puVar13,2);
  }
  uVar7 = *puVar15;
  *puVar13 = 0;
  if ((ulonglong)uVar7 < 0x199999a) {
    lVar19 = ((ulonglong)uVar7 + ((ulonglong)uVar7 & 0x3fffffff) * 4 & 0x7ffffff) << 5;
  }
  else {
    lVar19 = -1;
  }
  iVar8 = func_0x8279d3b0();
  if (iVar8 == 0) {
    uVar7 = func_0x8279dd90((lVar19 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar7 = func_0x8279cf88(lVar19);
  }
  lVar19 = 0;
  *puVar13 = uVar7;
  if (0 < (int)*puVar15) {
    lVar17 = 0;
    do {
      uVar2 = func_0x8279c6c8();
      func_0x8279d358(0x15);
      uVar3 = func_0x827a7e90(auStack_90,lVar19);
      uVar4 = func_0x827a7b78(auStack_90,lVar19);
      uVar3 = func_0x827a2848(uVar3,uVar4,0x10);
      FUN_82efcac0(lVar17 + (ulonglong)*puVar13,uVar3,0xa0);
      func_0x831154e8(uVar3);
      func_0x8279d358(uVar2);
      lVar19 = lVar19 + 1;
      lVar17 = lVar17 + 0xa0;
    } while ((int)lVar19 < (int)*puVar15);
  }
  func_0x827a8250(auStack_90);
  uVar2 = func_0x827a7cd8(auStack_b0,0xffffffff820f2268);
  uVar5 = func_0x827a7e90(auStack_b0,uVar2);
  if ((uVar5 & 0xffffffff) != 0) {
    func_0x827a8198(auStack_90,uVar5,0);
    iVar8 = func_0x827a7b28(auStack_90);
    puVar13 = (uint *)(iVar6 + 0x3f2a4);
    if (*puVar13 != 0) {
      func_0x8279dfd0(*puVar13,2);
    }
    *puVar13 = 0;
    puVar15 = (uint *)(iVar6 + 0x3f2ac);
    if (*puVar15 != 0) {
      func_0x8279dfd0(*puVar15,2);
    }
    *puVar15 = 0;
    puVar12 = (uint *)(iVar6 + 0x3f2b4);
    if (*puVar12 != 0) {
      func_0x8279dfd0(*puVar12,2);
    }
    *puVar12 = 0;
    iVar9 = func_0x8279d3b0();
    if (iVar9 == 0) {
      uVar7 = func_0x8279dd90(0x17,2);
    }
    else {
      uVar7 = func_0x8279cf88(0x168);
    }
    *puVar13 = uVar7;
    iVar9 = func_0x8279d3b0();
    if (iVar9 == 0) {
      uVar7 = func_0x8279dd90(0x17,2);
    }
    else {
      uVar7 = func_0x8279cf88(0x168);
    }
    *puVar15 = uVar7;
    iVar9 = func_0x8279d3b0();
    if (iVar9 == 0) {
      uVar7 = func_0x8279dd90(0xc,2);
    }
    else {
      uVar7 = func_0x8279cf88(0xb4);
    }
    *puVar12 = uVar7;
    FUN_82efca20(*puVar13,0,0x168);
    FUN_82efca20(*puVar15,0,0x168);
    FUN_82efca20(*puVar12,0,0xb4);
    uVar2 = func_0x8279c6c8();
    func_0x8279d358(0x15);
    puVar18 = (uint *)(iVar6 + 0x3f2a8);
    puVar16 = (uint *)(iVar6 + 0x3f2b0);
    puVar14 = (uint *)(iVar6 + 0x3f2b8);
    lVar19 = 0;
    *puVar18 = 0;
    *puVar16 = 0;
    *puVar14 = 0;
    if (0 < iVar8) {
      do {
        uVar5 = func_0x827a7e90(auStack_90,lVar19);
        if ((uVar5 & 0xffffffff) != 0) {
          uVar3 = func_0x827a7b78(auStack_90,lVar19);
          puVar10 = (uint *)func_0x827a2848(uVar5,uVar3,0x10);
          uVar7 = *puVar10 >> 0xc & 7;
          if (uVar7 == 0) {
            FUN_82efcac0((ulonglong)*puVar18 * 0x78 + (ulonglong)*puVar13,puVar10,0x78);
            *puVar18 = *puVar18 + 1;
          }
          else if (uVar7 == 1) {
            FUN_82efcac0((ulonglong)*puVar16 * 0x78 + (ulonglong)*puVar15,puVar10,0x78);
            *puVar16 = *puVar16 + 1;
          }
          else if (uVar7 < 3) {
            FUN_82efcac0((ulonglong)*puVar14 * 0x3c + (ulonglong)*puVar12,puVar10,0x3c);
            *puVar14 = *puVar14 + 1;
          }
          func_0x831154e8(puVar10);
        }
        lVar19 = lVar19 + 1;
      } while ((int)lVar19 < iVar8);
    }
    func_0x8279d358(uVar2);
    func_0x827a8250(auStack_90);
  }
  uVar2 = func_0x827a7cd8(auStack_b0,0xffffffff820f225c);
  uVar2 = func_0x827a7e90(auStack_b0,uVar2);
  func_0x827a4840(iVar6,uVar2,0x3f0);
  uVar2 = func_0x827a7cd8(auStack_b0,0xffffffff820f2250);
  uVar2 = func_0x827a7e90(auStack_b0,uVar2);
  iVar8 = func_0x8279d3b0();
  if (iVar8 == 0) {
    iVar8 = func_0x8279dd90(1,1);
  }
  else {
    iVar8 = func_0x8279cf88(4);
  }
  if (iVar8 == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x82efb758();
  }
  *(int *)(iVar6 + 0x428) = (int)uVar3;
  func_0x829279b0(uVar3,uVar2);
  uVar2 = func_0x827a7cd8(auStack_b0,0xffffffff820f2240);
  uVar3 = func_0x827a7cd8(auStack_b0,0xffffffff820f2230);
  uVar4 = func_0x827a7cd8(auStack_b0,0xffffffff820f2220);
  uVar2 = func_0x827a7e90(auStack_b0,uVar2);
  uVar3 = func_0x827a7e90(auStack_b0,uVar3);
  uVar4 = func_0x827a7e90(auStack_b0,uVar4);
  iVar8 = func_0x8279d3b0();
  if (iVar8 == 0) {
    uVar5 = func_0x8279dd90(3,1);
  }
  else {
    uVar5 = func_0x8279cf88(0x2c);
  }
  if ((uVar5 & 0xffffffff) == 0) {
    uVar11 = 0;
  }
  else {
    uVar11 = func_0x822d14e0(uVar5,uVar2);
  }
  *(undefined4 *)(iVar6 + 0x3f2bc) = uVar11;
  iVar8 = func_0x8279d3b0();
  if (iVar8 == 0) {
    uVar5 = func_0x8279dd90(1,1);
  }
  else {
    uVar5 = func_0x8279cf88(0x10);
  }
  if ((uVar5 & 0xffffffff) == 0) {
    uVar11 = 0;
  }
  else {
    uVar11 = func_0x822cdac8(uVar5,uVar3);
  }
  *(undefined4 *)(iVar6 + 0x3f2c0) = uVar11;
  iVar8 = func_0x8279d3b0();
  if (iVar8 == 0) {
    uVar5 = func_0x8279dd90(1,1);
  }
  else {
    uVar5 = func_0x8279cf88(0x10);
  }
  if ((uVar5 & 0xffffffff) == 0) {
    uVar11 = 0;
  }
  else {
    uVar11 = func_0x822cd790(uVar5,uVar4);
  }
  *(undefined4 *)(iVar6 + 0x3f2c4) = uVar11;
  func_0x827a8250(auStack_b0);
  func_0x8279d358(uVar1);
  return;
}

