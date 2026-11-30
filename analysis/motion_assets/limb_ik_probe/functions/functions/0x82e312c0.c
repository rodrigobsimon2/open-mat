// rea decompile_all
// name: FUN_82e312c0
// address: 0x82e312c0
// body: available
// range: 0x82e312c0-0x82e3144f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0530d65d02b0d1ffc0597cffc97e7f1064e07c598c3304b2d4040188dd9c509e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/limb_ik_probe/seeds.tsv (sha256 46890a32751cea1e9eb32d2e9be911c7f14806accd341b62bb550085465a20d2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e312c0(int param_1,int param_2)

{
  int *piVar1;
  int iVar4;
  undefined8 uVar2;
  ulonglong uVar3;
  undefined1 auStack_70 [24];
  undefined4 uStack_58;
  
  if (param_2 == 0) {
    iVar4 = func_0x82c8be68();
    if (*(int *)(iVar4 + 0x130) == 0) {
      iVar4 = func_0x822c2840(*(undefined4 *)(param_1 + 4));
      if ((((iVar4 != 0) && (99 < *(short *)(iVar4 + 0xc))) && (*(short *)(iVar4 + 0xc) < 0x8e)) &&
         (uVar3 = func_0x82b9c8a8(*(int *)(param_1 + 4),
                                  (ulonglong)*(uint *)(*(int *)(param_1 + 4) + 0x6ee4) + 0x330),
         (uVar3 & 0xffffffff) != 0)) {
        func_0x82c5ffc0(0x47efffffe0000000,*(undefined4 *)(param_1 + 4),uVar3,6);
      }
    }
    else {
      uVar2 = func_0x82c8be68();
      func_0x82cf9a00(uVar2,1);
    }
  }
  else {
    iVar4 = (*(int **)(param_1 + 4))[0x1077];
    if (iVar4 < 0) {
      iVar4 = (**(code **)(**(int **)(param_1 + 4) + 0x17c))();
    }
    *(int *)(*(int *)(param_1 + 4) + 0x41d8) = iVar4;
    *(undefined4 *)(*(int *)(param_1 + 4) + 0x41dc) = 0xffffffff;
    piVar1 = *(int **)(param_1 + 4);
    FUN_82efcac0(auStack_70,(ulonglong)(uint)piVar1[0x1bb9] + 0x330,0x50);
    uStack_58 = (**(code **)(*piVar1 + 0x180))(piVar1);
    (**(code **)(**(int **)(param_1 + 4) + 0x1fc))(*(int **)(param_1 + 4),auStack_70);
    *(undefined4 *)(param_1 + 0xb8) = 0;
    *(undefined4 *)(param_1 + 0xbc) = 0;
    iVar4 = func_0x82c8be68(*(undefined4 *)(param_1 + 4));
    if (*(int *)(iVar4 + 0x130) != 0) {
      uVar2 = func_0x82c8be68(*(undefined4 *)(param_1 + 4));
      func_0x82cf88c8(uVar2,1,0);
      func_0x82c8be68(*(undefined4 *)(param_1 + 4));
      func_0x82cf6e98();
      func_0x82c8be68(*(undefined4 *)(param_1 + 4));
      func_0x82cf45c0();
      *(undefined4 *)(param_1 + 0xb4) = 0;
    }
  }
  func_0x82c1cc58(*(undefined4 *)(param_1 + 4),0x3e);
  return;
}

