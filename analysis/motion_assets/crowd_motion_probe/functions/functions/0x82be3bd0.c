// rea decompile_all
// name: FUN_82be3bd0
// address: 0x82be3bd0
// body: available
// range: 0x82be3bd0-0x82be3e23 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be3bd0(undefined8 param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar6;
  ulonglong uVar4;
  undefined4 uVar7;
  undefined8 uVar5;
  int iVar8;
  short sVar9;
  int *in_r13;
  int iVar10;
  double dVar11;
  float local_4c [19];
  
  iVar6 = FUN_82efc900();
  piVar1 = *(int **)(*(int *)(*in_r13 + 8) + 0x2c);
  uVar4 = (**(code **)(*piVar1 + 4))(piVar1,0x58);
  if ((uVar4 & 0xffffffff) == 0) {
    uVar7 = 0;
  }
  else {
    uVar7 = func_0x82e16628(uVar4,*(undefined4 *)(*(int *)(iVar6 + 100) + 0xc),
                            *(undefined4 *)(iVar6 + 0x60));
  }
  *(undefined4 *)(*(int *)(iVar6 + 100) + 0x10) = uVar7;
  *(undefined1 *)(*(int *)(iVar6 + 100) + 0x14) = 0;
  uVar5 = func_0x824b6360(0xffffffff833b6794);
  for (iVar8 = func_0x824eb2d8(*(undefined4 *)(*(int *)(iVar6 + 100) + 8),uVar5,0); iVar8 != 0;
      iVar8 = func_0x824eb2d8(*(undefined4 *)(*(int *)(iVar6 + 100) + 8),uVar5,iVar8)) {
    iVar10 = *(int *)(iVar6 + 100);
    if (*(int *)(iVar8 + 0x10) == *(int *)(iVar10 + 0x28)) {
      *(int *)(iVar10 + 0x2c) = iVar8;
    }
    else {
      *(int *)(iVar10 + 0x30) = iVar8;
    }
    uVar5 = func_0x824b6360(0xffffffff833b6794);
  }
  iVar8 = *(int *)(*(int *)(*(int *)(iVar6 + 100) + 0x30) + 0x10);
  func_0x8262a140(iVar8,1);
  sVar9 = func_0x8262a198(iVar8,0xffffffff82001944,0);
  if (-1 < sVar9) {
    *(undefined1 *)(sVar9 * 8 + *(int *)(iVar8 + 0x18) + 4) = 0;
  }
  iVar8 = *(int *)(*(int *)(*(int *)(iVar6 + 100) + 0x30) + 0x14);
  func_0x8262a140(iVar8,1);
  sVar9 = func_0x8262a198(iVar8,0xffffffff82136d04,0);
  if (-1 < sVar9) {
    *(undefined1 *)(sVar9 * 8 + *(int *)(iVar8 + 0x18) + 4) = 0;
  }
  iVar8 = 0;
  if (0 < *(int *)(*(int *)(*(int *)(*(int *)(iVar6 + 100) + 0xc) + 0x2c) + 0x1c)) {
    iVar10 = 0;
    dVar11 = 20000.0;
    do {
      iVar2 = *(int *)(*(int *)(iVar6 + 100) + 0xc);
      iVar3 = *(int *)(*(int *)(iVar2 + 0x20) + iVar10);
      if (iVar3 < 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = (ulonglong)*(uint *)(iVar3 * 4 + *(int *)(iVar2 + 8));
      }
      local_4c[0] = (float)dVar11;
      func_0x83059b40(uVar4 + 0x19a,local_4c);
      iVar8 = iVar8 + 1;
      iVar10 = iVar10 + 4;
    } while (iVar8 < *(int *)(*(int *)(*(int *)(*(int *)(iVar6 + 100) + 0xc) + 0x2c) + 0x1c));
  }
  if (param_2 != 0) {
    func_0x8324bda4(iVar6 + 8);
    *(undefined4 *)(iVar6 + 0x24) = 1;
  }
  *(undefined4 *)(iVar6 + 0x2c) = 0;
  *(undefined4 *)(iVar6 + 0x3c) = 8;
  if (param_2 != 0) {
    *(undefined4 *)(iVar6 + 0x24) = 0;
    func_0x8324bdb4(iVar6 + 8);
  }
  return;
}

