// rea decompile_all
// name: FUN_8310e2f8
// address: 0x8310e2f8
// body: available
// range: 0x8310e2f8-0x8310e733 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x8310e730 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8310e2f8(void)

{
  uint uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  int iVar7;
  undefined8 uVar5;
  ulonglong uVar6;
  int iVar8;
  int iVar9;
  undefined4 *puVar10;
  int *piVar11;
  int iVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  int iVar15;
  longlong lVar16;
  ulonglong uVar17;
  int *piVar19;
  ulonglong uVar18;
  int iVar20;
  int iVar21;
  longlong lVar22;
  undefined4 *puVar23;
  uint auStack_21c [135];
  
  uVar4 = ZEXT48(&stack0x00000000);
  iVar7 = FUN_82efc8d0();
  *(undefined4 *)(iVar7 + 4) = 0;
  *(undefined4 *)(iVar7 + 8) = 0;
  puVar10 = (undefined4 *)(iVar7 + 0x60);
  *(undefined4 *)(iVar7 + 0xc) = 0;
  uVar17 = 0;
  lVar16 = 2;
  do {
    iVar9 = puVar10[2];
    iVar20 = 0;
    if (0 < *(int *)(iVar9 + 4)) {
      iVar21 = 0;
      do {
        uVar5 = func_0x8310b6d8(iVar7,*(undefined4 *)(iVar21 + *(int *)(iVar9 + 8)));
        FUN_82efe788(uVar4 - 0x260,0xffffffff821a5f08,uVar5);
        uVar6 = (**(code **)(*(int *)*puVar10 + 0x10))((int *)*puVar10,uVar4 - 0x260);
        if ((uVar6 & 0xffffffff) != 0) {
          iVar8 = FUN_827a4b28(uVar6,0,0,0);
          uVar17 = (*(uint *)(iVar8 + 0xc) + uVar17) - 2;
        }
        iVar20 = iVar20 + 1;
        iVar21 = iVar21 + 0x14;
      } while (iVar20 < *(int *)(iVar9 + 4));
    }
    lVar16 = lVar16 + -1;
    puVar10 = puVar10 + 1;
  } while (lVar16 != 0);
  lVar16 = uVar4 - 0x220;
  lVar22 = 0x20;
  do {
    func_0x828d33f0(lVar16);
    lVar22 = lVar22 + -1;
    lVar16 = lVar16 + 0xc;
  } while (lVar22 != 0);
  if ((0x1c71c71 < (uVar17 & 0xffffffff)) ||
     (uVar6 = (uVar17 + (uVar17 & 0x1fffffff) * 8 & 0xfffffff) * 0x10, lVar16 = uVar6 + 0x10,
     0xffffffef < uVar6)) {
    lVar16 = -1;
  }
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    puVar10 = (undefined4 *)func_0x8279dd90((lVar16 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    puVar10 = (undefined4 *)func_0x8279cf88(lVar16);
  }
  if (puVar10 == (undefined4 *)0x0) {
    puVar23 = (undefined4 *)0x0;
  }
  else {
    puVar23 = puVar10 + 4;
    *puVar10 = (int)uVar17;
    puVar10 = puVar23;
    while (uVar17 = uVar17 - 1, -1 < (longlong)uVar17) {
      func_0x8310b8a0(puVar10);
      puVar10 = puVar10 + 0x24;
    }
  }
  *(undefined4 **)(iVar7 + 0x20) = puVar23;
  iVar9 = 0;
  piVar19 = (int *)(iVar7 + 0x68);
  do {
    iVar21 = 0;
    iVar20 = *piVar19;
    piVar19[-0x16] = *(int *)(iVar7 + 4);
    if (0 < *(int *)(iVar20 + 4)) {
      iVar8 = 0;
      do {
        iVar15 = iVar8 + *(int *)(iVar20 + 8);
        uVar5 = func_0x8310b6d8(iVar7,*(undefined4 *)(iVar8 + *(int *)(iVar20 + 8)));
        FUN_82efe788(uVar4 - 0x260,0xffffffff821a5f08,uVar5);
        uVar17 = (**(code **)(*(int *)piVar19[-2] + 0x10))((int *)piVar19[-2],uVar4 - 0x260);
        if (((uVar17 & 0xffffffff) != 0) &&
           (piVar11 = (int *)FUN_827a4b28(uVar17,0,0,0), *piVar11 == 4)) {
          func_0x827a0568(uVar4 - 0x270,uVar5);
          iVar12 = func_0x82758de8(piVar19[2],uVar4 - 0x270);
          if ((iVar12 != 0) && (2 < piVar11[3])) {
            iVar12 = 2;
            uVar3 = *(undefined8 *)(iVar15 + 4);
            uVar2 = *(undefined8 *)(iVar15 + 0xc);
            if (2 < piVar11[3]) {
              do {
                uVar17 = func_0x827a87d0();
                func_0x8310b0d8(((uVar17 & 0x1f) + (uVar17 & 0x1f) * 2) * 4 + (uVar4 - 0x220),
                                puVar23);
                puVar10 = puVar23 + 0x24;
                func_0x8310b968(puVar23,*(undefined4 *)(iVar7 + 4),iVar15,iVar7,uVar5,uVar3,uVar2,
                                piVar11);
                iVar12 = iVar12 + 1;
                *(int *)(iVar7 + 4) = *(int *)(iVar7 + 4) + 1;
                piVar19[-0x18] = piVar19[-0x18] + 1;
                puVar23 = puVar10;
              } while (iVar12 < piVar11[3]);
            }
          }
        }
        iVar21 = iVar21 + 1;
        iVar8 = iVar8 + 0x14;
      } while (iVar21 < *(int *)(iVar20 + 4));
    }
    iVar9 = iVar9 + 1;
    piVar19 = piVar19 + 1;
  } while (iVar9 < 2);
  iVar9 = *(int *)(iVar7 + 4);
  uVar17 = 0;
  uVar6 = 0x20;
  while (uVar14 = uVar6, iVar9 != 0) {
    uVar6 = uVar17 + 1;
    iVar21 = (int)uVar14;
    uVar17 = uVar6 - (longlong)((int)uVar6 / iVar21) * (longlong)iVar21;
    uVar13 = uVar14 & ~(((uVar6 & 0x7fffffff) << 1 | (uVar6 & 0xffffffff) >> 0x1f) - 1);
    uVar6 = uVar17 + (uVar17 & 0x7fffffff) * 2;
    trapWord(6,uVar14,0);
    lVar16 = (uVar6 & 0x3fffffff) * 4;
    trapWord(5,uVar13,0xffff);
    lVar22 = lVar16 + (uVar4 - 0x220);
    iVar20 = *(int *)((int)lVar16 + (int)(uVar4 - 0x220));
    if (iVar20 == 0) {
      if (iVar21 == 0) break;
      uVar6 = uVar14 - 1;
      if ((int)uVar17 < (int)uVar6) {
        uVar14 = (uVar14 - uVar17) - 1;
        FUN_82efcf48(lVar22,lVar16 + (uVar4 - 0x214),
                     (uVar14 + (uVar14 & 0x7fffffff) * 2 & 0x3fffffff) << 2);
      }
    }
    else {
      uVar18 = (ulonglong)*(uint *)((int)auStack_21c + (int)lVar16);
      uVar6 = func_0x827a87d0(iVar20,uVar6,uVar13);
      uVar1 = *(uint *)lVar22;
      trapWord(6,(ulonglong)uVar1,0);
      lVar16 = uVar6 - (longlong)(int)((uVar6 & 0xffffffff) / (ulonglong)uVar1) *
                       (longlong)(int)uVar1;
      if (0 < lVar16) {
        do {
          lVar16 = lVar16 + -1;
          uVar18 = func_0x830f3ab0(uVar18);
        } while (0 < (int)lVar16);
      }
      func_0x8310b128(lVar22,uVar18);
      func_0x8310b0d8(iVar7 + 0x3c,uVar18);
      iVar9 = iVar9 + -1;
      uVar6 = uVar14;
    }
  }
  FUN_82efc920();
  return;
}

