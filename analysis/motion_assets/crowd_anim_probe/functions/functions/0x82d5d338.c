// rea decompile_all
// name: FUN_82d5d338
// address: 0x82d5d338
// body: available
// range: 0x82d5d338-0x82d5d637 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d5d338(undefined8 param_1,ulonglong param_2,undefined8 param_3)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int iVar8;
  int iVar9;
  undefined8 uVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  undefined4 uVar10;
  longlong lVar7;
  int iVar11;
  int iVar12;
  undefined4 *puVar13;
  ulonglong uVar14;
  longlong lVar15;
  double dVar16;
  
  iVar8 = FUN_82efc8fc();
  func_0x82d5bf08();
  *(int **)(iVar8 + 0x130) = (int *)param_2;
  if ((param_2 & 0xffffffff) != 0) {
    iVar9 = (**(code **)(*(int *)param_2 + 0x4c))(param_2);
    FUN_82efcac0(iVar8 + 900,param_3,0xb8);
    piVar1 = *(int **)(iVar8 + 0x130);
    dVar16 = (double)*(float *)(iVar8 + 0x38c);
    uVar4 = (**(code **)(*piVar1 + 0x1c))(piVar1);
    uVar5 = (**(code **)(*piVar1 + 0x20))(piVar1,0);
    func_0x82755820(dVar16,iVar8,uVar5,uVar4);
    FUN_82d5c560(iVar8);
    uVar2 = *(uint *)(iVar9 + 0x10);
    uVar14 = (ulonglong)uVar2;
    if (*(int *)(iVar8 + 0x3a8) == 1) {
      uVar6 = func_0x82220188(0x90);
      if ((uVar6 & 0xffffffff) == 0) {
        uVar10 = 0;
      }
      else {
        uVar10 = func_0x82784c20(uVar6,uVar14,iVar8 + 0x3fc);
      }
      *(undefined4 *)(iVar8 + 0x48c) = uVar10;
    }
    *(uint *)(iVar8 + 0x490) = uVar2;
    lVar7 = ((ulonglong)uVar2 & 0x7fffffff) << 1;
    if (0x7fffffff < uVar2) {
      lVar7 = -1;
    }
    uVar4 = func_0x827a9df0(lVar7);
    *(int *)(iVar8 + 0x46c) = (int)uVar4;
    func_0x827a4850(uVar4,uVar2 << 1);
    lVar7 = ((ulonglong)uVar2 & 0x3fffffff) << 2;
    if (0x3fffffff < uVar14) {
      lVar7 = -1;
    }
    uVar4 = func_0x827a9df0(lVar7);
    *(int *)(iVar8 + 0x470) = (int)uVar4;
    lVar15 = ((ulonglong)uVar2 & 0x3fffffff) << 2;
    func_0x827a4850(uVar4,lVar15);
    lVar7 = lVar15;
    if (0x3fffffff < uVar2) {
      lVar7 = -1;
    }
    uVar4 = func_0x827a9df0(lVar7);
    *(int *)(iVar8 + 0x474) = (int)uVar4;
    func_0x827a4850(uVar4,lVar15);
    lVar7 = ((ulonglong)uVar2 & 0x1fffffff) << 3;
    if (0x1fffffff < uVar2) {
      lVar7 = -1;
    }
    uVar10 = func_0x827a9df0(lVar7);
    *(undefined4 *)(iVar8 + 0x478) = uVar10;
    lVar7 = ((ulonglong)uVar2 & 0x1fffffff) << 3;
    if (0x1fffffff < uVar2) {
      lVar7 = -1;
    }
    iVar11 = func_0x827a9df0(lVar7);
    if (iVar11 == 0) {
      iVar11 = 0;
    }
    else if (-1 < (longlong)(uVar14 - 1)) {
      puVar13 = (undefined4 *)(iVar11 + -4);
      uVar6 = uVar14;
      do {
        puVar13[1] = 0xffff;
        puVar13 = puVar13 + 2;
        *puVar13 = 0;
        uVar6 = uVar6 - 1;
      } while (uVar6 != 0);
    }
    *(int *)(iVar8 + 0x47c) = iVar11;
    lVar7 = ((ulonglong)uVar2 & 0x1fffffff) << 3;
    if (0x1fffffff < uVar14) {
      lVar7 = -1;
    }
    iVar11 = func_0x827a9df0(lVar7);
    if (iVar11 == 0) {
      iVar11 = 0;
    }
    else if (-1 < (longlong)(uVar14 - 1)) {
      puVar13 = (undefined4 *)(iVar11 + -4);
      uVar6 = uVar14;
      do {
        puVar13[1] = 0xffff;
        puVar13 = puVar13 + 2;
        *puVar13 = 0;
        uVar6 = uVar6 - 1;
      } while (uVar6 != 0);
    }
    *(int *)(iVar8 + 0x480) = iVar11;
    if (uVar2 < 0xaaaaaab) {
      lVar7 = (uVar14 + ((ulonglong)uVar2 & 0x7fffffff) * 2 & 0x1fffffff) << 3;
    }
    else {
      lVar7 = -1;
    }
    uVar10 = func_0x827a9df0(lVar7);
    *(undefined4 *)(iVar8 + 0x484) = uVar10;
    lVar7 = ((ulonglong)uVar2 & 0x7ffffff) << 5;
    if (0x7ffffff < uVar2) {
      lVar7 = -1;
    }
    uVar10 = func_0x827a9df0(lVar7);
    *(undefined4 *)(iVar8 + 0x488) = uVar10;
    func_0x82d5a648(0x3ff0000000000000,iVar8);
    FUN_82d5c9a0(iVar8);
    lVar7 = 0;
    if (0 < (int)uVar2) {
      do {
        FUN_82d5c6e0(iVar8,iVar9,lVar7);
        lVar7 = lVar7 + 1;
      } while ((int)lVar7 < (int)uVar2);
    }
    uVar10 = func_0x82d59208(iVar8);
    iVar11 = 0;
    if (0 < *(int *)(iVar9 + 0x10)) {
      iVar12 = 0;
      do {
        iVar11 = iVar11 + 1;
        iVar3 = iVar12 + *(int *)(iVar9 + 0x14);
        iVar12 = iVar12 + 0xb8;
        *(undefined4 *)(iVar3 + 0x90) = uVar10;
      } while (iVar11 < *(int *)(iVar9 + 0x10));
    }
    func_0x82764570(iVar8);
  }
  return;
}

