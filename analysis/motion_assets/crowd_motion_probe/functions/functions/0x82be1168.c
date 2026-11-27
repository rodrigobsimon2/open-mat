// rea decompile_all
// name: FUN_82be1168
// address: 0x82be1168
// body: available
// range: 0x82be1168-0x82be1323 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be1168(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  uint uVar1;
  int iVar5;
  longlong lVar2;
  undefined4 uVar6;
  longlong lVar3;
  ulonglong uVar4;
  int iVar7;
  undefined4 *puVar8;
  int iVar9;
  int iVar11;
  ulonglong uVar10;
  undefined4 *puVar12;
  
  iVar5 = FUN_82efc8f8();
  if ((param_2 & 0xffffffff) != 0) {
    iVar7 = (int)param_2;
    uVar1 = *(uint *)(iVar7 + 0xbc);
    *(uint *)(iVar5 + 8) = uVar1;
    if (0 < (int)uVar1) {
      lVar2 = ((ulonglong)uVar1 & 0x3fffffff) << 2;
      if (0x3fffffff < uVar1) {
        lVar2 = -1;
      }
      uVar6 = func_0x827a9df0(lVar2);
      *(undefined4 *)(iVar5 + 0xc) = uVar6;
      iVar11 = 0;
      if (0 < *(int *)(iVar5 + 8)) {
        iVar9 = 0;
        do {
          iVar11 = iVar11 + 1;
          *(undefined4 *)(*(int *)(iVar5 + 0xc) + iVar9) = 0;
          iVar9 = iVar9 + 4;
        } while (iVar11 < *(int *)(iVar5 + 8));
      }
    }
    iVar11 = 0;
    if (0 < *(int *)(iVar5 + 8)) {
      iVar9 = 0;
      lVar2 = 0;
      do {
        if ((iVar11 < 0) || (*(int *)(iVar7 + 0xbc) <= iVar11)) {
          lVar3 = 0;
        }
        else {
          lVar3 = (ulonglong)*(uint *)(iVar7 + 0xb8) + lVar2;
        }
        uVar6 = func_0x82754e18(lVar3);
        iVar11 = iVar11 + 1;
        lVar2 = lVar2 + 0x50;
        *(undefined4 *)(*(int *)(iVar5 + 0xc) + iVar9) = uVar6;
        iVar9 = iVar9 + 4;
      } while (iVar11 < *(int *)(iVar5 + 8));
    }
    if ((param_3 & 0xffffffff) != 0) {
      *(undefined4 *)(iVar5 + 0x10) = 0;
      uVar4 = FUN_82be0bb0(iVar5,param_3,0);
      if ((0x555555 < (uVar4 & 0xffffffff)) ||
         (uVar10 = (uVar4 + (uVar4 & 0x7fffffff) * 2 & 0xffffff) * 0x100, lVar2 = uVar10 + 0x10,
         0xffffffef < uVar10)) {
        lVar2 = -1;
      }
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        puVar8 = (undefined4 *)func_0x8279dd90((lVar2 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        puVar8 = (undefined4 *)func_0x8279cf88(lVar2);
      }
      if (puVar8 == (undefined4 *)0x0) {
        puVar12 = (undefined4 *)0x0;
      }
      else {
        puVar12 = puVar8 + 4;
        *puVar8 = (int)uVar4;
        puVar8 = puVar12;
        while (uVar4 = uVar4 - 1, -1 < (longlong)uVar4) {
          func_0x82236d90(puVar8);
          puVar8 = puVar8 + 0xc0;
        }
      }
      *(undefined4 **)(iVar5 + 4) = puVar12;
      FUN_82be1078(iVar5,param_3,0);
      *(undefined4 *)(iVar5 + 0x10) = 0;
    }
  }
  return;
}

