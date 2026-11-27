// rea decompile_all
// name: FUN_82cc2f28
// address: 0x82cc2f28
// body: available
// range: 0x82cc2f28-0x82cc3117 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cc2f28(void)

{
  int iVar4;
  int iVar5;
  undefined8 uVar1;
  undefined4 uVar6;
  longlong lVar2;
  undefined8 uVar3;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  
  iVar4 = FUN_82efc8f4();
  if ((*(int *)(iVar4 + 0x14) == 1) &&
     (iVar5 = func_0x827a1f30(*(undefined4 *)(iVar4 + 0x10)), iVar5 != 0)) {
    uVar1 = func_0x827a1f50(*(undefined4 *)(iVar4 + 0x10),0);
    *(int *)(iVar4 + 0xc) = (int)uVar1;
    *(undefined4 *)(iVar4 + 0x14) = 2;
    uVar6 = FUN_827a4b28(uVar1,0,0,0);
    *(undefined4 *)(iVar4 + 4) = uVar6;
    uVar6 = *(undefined4 *)(iVar4 + 0x1c);
    uVar1 = func_0x8279c6c8();
    func_0x8279d358(uVar6);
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
    uVar6 = func_0x827a9df0(lVar2);
    *(undefined4 *)(iVar4 + 0x24) = uVar6;
    uVar9 = 0;
    if (**(int **)(iVar4 + 4) != 0) {
      iVar10 = 0;
      iVar5 = 0;
      do {
        uVar8 = *(uint *)(*(int *)(*(int *)(iVar4 + 4) + 4) + iVar10 + 4);
        lVar2 = ((ulonglong)uVar8 & 0x3fffffff) << 2;
        if (0x3fffffff < uVar8) {
          lVar2 = -1;
        }
        iVar7 = func_0x8279d3b0();
        if (iVar7 == 0) {
          uVar6 = func_0x8279dd90((lVar2 + 0xfU & 0xffffffff) >> 4,2);
        }
        else {
          uVar6 = func_0x8279cf88(lVar2);
        }
        uVar8 = 0;
        *(undefined4 *)(iVar5 + *(int *)(iVar4 + 0x24)) = uVar6;
        if (*(int *)(*(int *)(*(int *)(iVar4 + 4) + 4) + iVar10 + 4) != 0) {
          iVar7 = 0;
          do {
            uVar8 = uVar8 + 1;
            *(undefined4 *)(*(int *)(iVar5 + *(int *)(iVar4 + 0x24)) + iVar7) = 0;
            iVar7 = iVar7 + 4;
          } while (uVar8 < *(uint *)(*(int *)(*(int *)(iVar4 + 4) + 4) + iVar10 + 4));
        }
        uVar9 = uVar9 + 1;
        iVar5 = iVar5 + 4;
        iVar10 = iVar10 + 0xc;
      } while (uVar9 < **(uint **)(iVar4 + 4));
    }
    *(undefined4 *)(iVar4 + 0x10) = 0xffffffff;
    func_0x8279d358(uVar1);
  }
  return;
}

