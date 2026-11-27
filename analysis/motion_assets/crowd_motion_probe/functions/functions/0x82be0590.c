// rea decompile_all
// name: FUN_82be0590
// address: 0x82be0590
// body: available
// range: 0x82be0590-0x82be0707 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82be0590(undefined8 param_1,undefined8 param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  longlong lVar8;
  int iVar9;
  
  iVar2 = FUN_82efc8f8();
  if (*(int *)(iVar2 + 0xc) != 0) {
    uVar1 = *(uint *)((int)param_2 + 0xbc);
    if (*(uint *)(iVar2 + 8) != uVar1) {
LAB_82be0608:
      lVar8 = ((ulonglong)uVar1 & 0x3fffffff) << 2;
      if (0x3fffffff < uVar1) {
        lVar8 = -1;
      }
      iVar4 = func_0x8279d3b0();
      if (iVar4 == 0) {
        uVar5 = func_0x8279dd90((lVar8 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        uVar5 = func_0x8279cf88(lVar8);
      }
      iVar4 = 0;
      *(undefined4 *)((*(int *)(iVar2 + 0x158) + 6) * 4 + iVar2) = uVar5;
      if (0 < (int)uVar1) {
        iVar7 = 0;
        do {
          iVar3 = 0;
          if (0 < *(int *)(iVar2 + 8)) {
            iVar9 = 0;
            do {
              iVar6 = func_0x82754e90(param_2,*(undefined4 *)(iVar9 + *(int *)(iVar2 + 0xc)));
              if (iVar6 == iVar4) {
                *(int *)(*(int *)((*(int *)(iVar2 + 0x158) + 6) * 4 + iVar2) + iVar7) = iVar3;
                break;
              }
              iVar3 = iVar3 + 1;
              iVar9 = iVar9 + 4;
            } while (iVar3 < *(int *)(iVar2 + 8));
          }
          if (iVar3 == *(int *)(iVar2 + 8)) {
            *(undefined4 *)(*(int *)((*(int *)(iVar2 + 0x158) + 6) * 4 + iVar2) + iVar7) =
                 0xffffffff;
          }
          iVar4 = iVar4 + 1;
          iVar7 = iVar7 + 4;
        } while (iVar4 < (int)uVar1);
      }
      uVar1 = *(uint *)(iVar2 + 0x158);
      *(uint *)(iVar2 + 0x158) = uVar1 + 1;
      return (ulonglong)uVar1;
    }
    iVar4 = 0;
    if (0 < (int)*(uint *)(iVar2 + 8)) {
      iVar7 = 0;
      do {
        iVar3 = func_0x82754e90(param_2,*(undefined4 *)(iVar7 + *(int *)(iVar2 + 0xc)));
        if (iVar3 != iVar4) goto LAB_82be0608;
        iVar4 = iVar4 + 1;
        iVar7 = iVar7 + 4;
      } while (iVar4 < *(int *)(iVar2 + 8));
    }
  }
  return 0xffffffffffffffff;
}

