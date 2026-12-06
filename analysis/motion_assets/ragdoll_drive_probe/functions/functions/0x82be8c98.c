// rea decompile_all
// name: FUN_82be8c98
// address: 0x82be8c98
// body: available
// range: 0x82be8c98-0x82be8f03 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be8c98(undefined8 param_1,int param_2)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 uVar6;
  longlong lVar7;
  ulonglong uVar8;
  int iVar10;
  longlong lVar9;
  int *in_r13;
  ulonglong uVar11;
  
  iVar3 = FUN_82efc8fc();
  func_0x82be6638(*(undefined4 *)(iVar3 + 0x60));
  func_0x82be6100(*(undefined4 *)(iVar3 + 0x60));
  piVar1 = *(int **)(iVar3 + 0x60);
  if (piVar1[0x3734] != 0) {
    (**(code **)(*piVar1 + 4))(piVar1,*(undefined4 *)(DAT_833564a8 + 0x100));
  }
  piVar1 = *(int **)(*(int *)(*in_r13 + 8) + 0x2c);
  puVar4 = (undefined4 *)(**(code **)(*piVar1 + 4))(piVar1,0x10);
  *(undefined2 *)(puVar4 + 1) = 0x10;
  uVar6 = *(undefined4 *)(DAT_833564a8 + 0x100);
  *(undefined2 *)((int)puVar4 + 6) = 1;
  puVar4[2] = &PTR_LAB_82136d94;
  puVar4[3] = uVar6;
  *puVar4 = &PTR_LAB_82136dac;
  puVar4[2] = &PTR_LAB_82136da0;
  *(undefined4 **)(*(int *)(iVar3 + 0x60) + 0xbb68) = puVar4;
  iVar5 = *(int *)(iVar3 + 0x60);
  uVar2 = *(uint *)(*(int *)(*(int *)(iVar5 + 0xc) + 0x2c) + 0x1c);
  uVar11 = (ulonglong)uVar2;
  if ((int)(*(uint *)(iVar5 + 0xbb74) & 0x3fffffff) < (int)uVar2) {
    uVar8 = ((ulonglong)*(uint *)(iVar5 + 0xbb74) & 0x3fffffff) << 1;
    if ((int)uVar8 <= (int)uVar2) {
      uVar8 = uVar11;
    }
    func_0x824b39d0(0xffffffff8327bccc,iVar5 + 0xbb6c,uVar8,4);
  }
  iVar10 = 0;
  if (0 < (longlong)(uVar11 - *(uint *)(iVar5 + 0xbb70))) {
    do {
      iVar10 = iVar10 + 1;
    } while (iVar10 < (int)(uVar2 - *(int *)(iVar5 + 0xbb70)));
  }
  *(uint *)(iVar5 + 0xbb70) = uVar2;
  uVar8 = 0;
  if (3 < (int)uVar2) {
    iVar5 = 0;
    do {
      iVar10 = iVar5 + 0xc;
      uVar8 = uVar8 + 4;
      *(undefined4 *)(*(int *)(*(int *)(iVar3 + 0x60) + 0xbb6c) + iVar5) = 0;
      *(undefined4 *)(*(int *)(*(int *)(iVar3 + 0x60) + 0xbb6c) + iVar5 + 4) = 0;
      iVar5 = iVar5 + 0x10;
      *(undefined4 *)(*(int *)(*(int *)(iVar3 + 0x60) + 0xbb6c) + iVar10 + -4) = 0;
      *(undefined4 *)(*(int *)(*(int *)(iVar3 + 0x60) + 0xbb6c) + iVar10) = 0;
    } while ((int)uVar8 < (int)(uVar2 - 3));
  }
  if ((int)uVar8 < (int)uVar2) {
    lVar7 = uVar11 - uVar8;
    lVar9 = (uVar8 & 0x3fffffff) << 2;
    do {
      *(undefined4 *)(*(int *)(*(int *)(iVar3 + 0x60) + 0xbb6c) + (int)lVar9) = 0;
      lVar9 = lVar9 + 4;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
  }
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    uVar11 = func_0x8279dd90(0xc,1);
  }
  else {
    uVar11 = func_0x8279cf88(0xbc);
  }
  if ((uVar11 & 0xffffffff) == 0) {
    uVar6 = 0;
  }
  else {
    uVar6 = FUN_82be2068(uVar11,*(undefined4 *)(iVar3 + 0x60));
  }
  *(undefined4 *)(*(int *)(iVar3 + 0x60) + 0xbb78) = uVar6;
  if (param_2 != 0) {
    func_0x8324bda4(iVar3 + 8);
    *(undefined4 *)(iVar3 + 0x24) = 1;
  }
  *(undefined4 *)(iVar3 + 0x2c) = 0;
  *(undefined4 *)(iVar3 + 0x3c) = 10;
  if (param_2 != 0) {
    *(undefined4 *)(iVar3 + 0x24) = 0;
    func_0x8324bdb4(iVar3 + 8);
  }
  return;
}

