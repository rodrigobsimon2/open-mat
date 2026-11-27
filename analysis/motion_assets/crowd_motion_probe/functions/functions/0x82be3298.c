// rea decompile_all
// name: FUN_82be3298
// address: 0x82be3298
// body: available
// range: 0x82be3298-0x82be3403 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be3298(undefined8 param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  ulonglong uVar6;
  longlong lVar7;
  int iVar8;
  ulonglong uVar9;
  double dVar10;
  
  iVar3 = FUN_82efc900();
  uVar1 = *(uint *)(*(int *)(*(int *)(*(int *)(iVar3 + 100) + 0xc) + 0x2c) + 0x1c);
  uVar6 = (ulonglong)uVar1;
  lVar7 = ((ulonglong)uVar1 & 0x7ffffff) << 5;
  if (0x7ffffff < uVar6) {
    lVar7 = -1;
  }
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    iVar4 = func_0x8279dd90((lVar7 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar4 = func_0x8279cf88(lVar7);
  }
  if (iVar4 == 0) {
    iVar4 = 0;
  }
  else if (-1 < (longlong)(uVar6 - 1)) {
    puVar5 = (undefined4 *)(iVar4 + -0x1c);
    uVar9 = uVar6;
    do {
      puVar5[7] = 0;
      puVar5[9] = 0xffffffff;
      puVar5 = puVar5 + 8;
      *puVar5 = 0;
      uVar9 = uVar9 - 1;
    } while (uVar9 != 0);
  }
  *(int *)(*(int *)(iVar3 + 100) + 0x34) = iVar4;
  if (0 < (int)uVar1) {
    iVar8 = 0;
    iVar4 = 0;
    dVar10 = 1.0;
    do {
      iVar2 = *(int *)(*(int *)(iVar3 + 100) + 0xc);
      uVar9 = (ulonglong)*(uint *)(*(int *)(iVar2 + 0x20) + iVar4) - 1;
      if ((-1 < (longlong)uVar9) &&
         (iVar2 = *(int *)((int)((uVar9 & 0xffffffff) << 2) + *(int *)(iVar2 + 0x14)), iVar2 != 0))
      {
        func_0x82e17110(*(int *)(*(int *)(iVar3 + 100) + 0x34) + iVar8,*(undefined4 *)(iVar2 + 0xc))
        ;
        *(float *)(*(int *)(*(int *)(iVar3 + 100) + 0x34) + iVar8) = (float)dVar10;
      }
      uVar6 = uVar6 - 1;
      iVar4 = iVar4 + 4;
      iVar8 = iVar8 + 0x20;
    } while (uVar6 != 0);
  }
  if (param_2 != 0) {
    func_0x8324bda4(iVar3 + 8);
    *(undefined4 *)(iVar3 + 0x24) = 1;
  }
  *(undefined4 *)(iVar3 + 0x2c) = 0;
  *(undefined4 *)(iVar3 + 0x3c) = 4;
  if (param_2 != 0) {
    *(undefined4 *)(iVar3 + 0x24) = 0;
    func_0x8324bdb4(iVar3 + 8);
  }
  return;
}

