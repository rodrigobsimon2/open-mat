// rea decompile_all
// name: FUN_82cc3780
// address: 0x82cc3780
// body: available
// range: 0x82cc3780-0x82cc3983 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cc3780(undefined8 param_1,ulonglong param_2,undefined8 param_3,ulonglong param_4)

{
  int iVar4;
  undefined4 uVar5;
  undefined8 uVar1;
  longlong lVar2;
  undefined8 uVar3;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  
  iVar4 = FUN_82efc8f4();
  if (((param_2 & 0xffffffff) == 0) || (*(int *)(iVar4 + 0x14) == 2)) {
    uVar1 = 0;
  }
  else {
    if ((param_4 & 0xffffffff) != 0) {
      func_0x827a1f78(iVar4 + 0xc);
      *(int *)(iVar4 + 0xc) = (int)param_4;
    }
    uVar5 = FUN_827a4b28(param_2,0,0,0);
    *(undefined4 *)(iVar4 + 4) = uVar5;
    *(int *)(iVar4 + 0x1c) = (int)param_3;
    uVar1 = func_0x8279c6c8();
    func_0x8279d358(param_3);
    lVar2 = ((ulonglong)**(uint **)(iVar4 + 4) & 0x3fffffff) << 2;
    if (0x3fffffff < **(uint **)(iVar4 + 4)) {
      lVar2 = -1;
    }
    uVar3 = func_0x827a9df0(lVar2);
    *(int *)(iVar4 + 0x18) = (int)uVar3;
    FUN_82efca20(uVar3,0,**(int **)(iVar4 + 4) << 2);
    lVar2 = ((ulonglong)**(uint **)(iVar4 + 4) & 0x3fffffff) << 2;
    if (0x3fffffff < **(uint **)(iVar4 + 4)) {
      lVar2 = -1;
    }
    uVar3 = func_0x827a9df0(lVar2);
    *(int *)(iVar4 + 0x20) = (int)uVar3;
    FUN_82efca20(uVar3,0,**(int **)(iVar4 + 4) << 2);
    lVar2 = ((ulonglong)**(uint **)(iVar4 + 4) & 0x3fffffff) << 2;
    if (0x3fffffff < **(uint **)(iVar4 + 4)) {
      lVar2 = -1;
    }
    uVar5 = func_0x827a9df0(lVar2);
    *(undefined4 *)(iVar4 + 0x24) = uVar5;
    uVar8 = 0;
    if (**(int **)(iVar4 + 4) != 0) {
      iVar10 = 0;
      iVar9 = 0;
      do {
        uVar7 = *(uint *)(*(int *)(*(int *)(iVar4 + 4) + 4) + iVar10 + 4);
        lVar2 = ((ulonglong)uVar7 & 0x3fffffff) << 2;
        if (0x3fffffff < uVar7) {
          lVar2 = -1;
        }
        iVar6 = func_0x8279d3b0();
        if (iVar6 == 0) {
          uVar5 = func_0x8279dd90((lVar2 + 0xfU & 0xffffffff) >> 4,2);
        }
        else {
          uVar5 = func_0x8279cf88(lVar2);
        }
        uVar7 = 0;
        *(undefined4 *)(*(int *)(iVar4 + 0x24) + iVar9) = uVar5;
        if (*(int *)(*(int *)(*(int *)(iVar4 + 4) + 4) + iVar10 + 4) != 0) {
          iVar6 = 0;
          do {
            uVar7 = uVar7 + 1;
            *(undefined4 *)(*(int *)(*(int *)(iVar4 + 0x24) + iVar9) + iVar6) = 0;
            iVar6 = iVar6 + 4;
          } while (uVar7 < *(uint *)(*(int *)(*(int *)(iVar4 + 4) + 4) + iVar10 + 4));
        }
        uVar8 = uVar8 + 1;
        iVar9 = iVar9 + 4;
        iVar10 = iVar10 + 0xc;
      } while (uVar8 < **(uint **)(iVar4 + 4));
    }
    *(undefined4 *)(iVar4 + 0x14) = 2;
    func_0x8279d358(uVar1);
    uVar1 = 1;
  }
  return uVar1;
}

