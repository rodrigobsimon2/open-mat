// rea decompile_all
// name: FUN_82d222c8
// address: 0x82d222c8
// body: available
// range: 0x82d222c8-0x82d22793 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d222c8(int *param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar5;
  ulonglong uVar3;
  ulonglong uVar4;
  ulonglong uVar6;
  longlong lVar7;
  double dVar8;
  double dVar9;
  undefined1 auStack_470 [1136];
  
  if (param_2 != 0) {
    dVar9 = 0.0;
    dVar8 = dVar9;
    if (((DAT_83574988 != 0) && (iVar5 = func_0x82d403c8(), iVar5 != 0)) &&
       (dVar8 = (double)FUN_82c36d90(DAT_83574988,*(undefined4 *)(param_2 + 0xc)), dVar8 < dVar9)) {
      dVar8 = dVar9;
    }
    param_1[0x8f] = (int)(float)dVar8;
    param_1[0x8e] = (int)(float)dVar8;
    uVar2 = DAT_8344a8ac;
    FUN_82efca20(auStack_470,0,0x400);
    func_0x82b29b88(uVar2,1);
    func_0x82b29c10(uVar2,0x687720ac);
    uVar3 = func_0x82b29cb0(uVar2,0x67070d07,0);
    if ((uVar3 & 0xffffffff) != 0) {
      func_0x827a0a78(auStack_470,0x200,uVar3);
    }
    func_0x82b29b88(uVar2,2);
    func_0x82b29c10(uVar2,0x687720a3);
    iVar5 = FUN_82c368d8(DAT_83574988,*(undefined4 *)(param_2 + 0xc));
    uVar3 = 0;
    if ((*(int *)(iVar5 + 8) != 0) && (*(int *)(iVar5 + 8) != -1)) {
      uVar3 = 1;
    }
    if ((*(int *)(iVar5 + 0xc) != 0) && (*(int *)(iVar5 + 0xc) != -1)) {
      uVar3 = uVar3 + 1;
    }
    if ((*(int *)(iVar5 + 0x10) != 0) && (*(int *)(iVar5 + 0x10) != -1)) {
      uVar3 = uVar3 + 1;
    }
    if ((int)uVar3 != 0) {
      uVar4 = func_0x827a87d0();
      trapWord(6,uVar3,0);
      uVar3 = func_0x82b29cb0(uVar2,*(undefined4 *)
                                     ((int)(((uVar4 - (longlong)(int)((uVar4 & 0xffffffff) / uVar3)
                                                      * (longlong)(int)uVar3) + 2 & 0xffffffff) << 2
                                           ) + iVar5),0);
      if ((uVar3 & 0xffffffff) != 0) {
        func_0x827a0b98(auStack_470,0x200,uVar3);
      }
    }
    puVar1 = (undefined4 *)param_1[0x49];
    *puVar1 = DAT_83336398;
    if (puVar1[0x11] == 0) {
      puVar1[0x14] = 0;
    }
    else {
      func_0x827a0a78(puVar1[0x11],*(undefined2 *)(puVar1 + 0x12),auStack_470);
      puVar1[0x14] = 1;
    }
    (**(code **)(*param_1 + 0xdc))(param_1,DAT_83336398,0);
    (**(code **)(*param_1 + 0xdc))(param_1,DAT_83336398,1);
    func_0x82b29b88(uVar2,2);
    func_0x82b29c10(uVar2,0x687720a3);
    iVar5 = FUN_82c368b0(DAT_83574988,*(undefined4 *)(param_2 + 0xc));
    uVar3 = 0;
    if ((*(int *)(iVar5 + 8) != 0) && (*(int *)(iVar5 + 8) != -1)) {
      uVar3 = 1;
    }
    if ((*(int *)(iVar5 + 0xc) != 0) && (*(int *)(iVar5 + 0xc) != -1)) {
      uVar3 = uVar3 + 1;
    }
    if ((*(int *)(iVar5 + 0x10) != 0) && (*(int *)(iVar5 + 0x10) != -1)) {
      uVar3 = uVar3 + 1;
    }
    uVar4 = 0;
    uVar6 = 0;
    if ((int)uVar3 != 0) {
      uVar4 = func_0x827a87d0();
      trapWord(6,uVar3,0);
      lVar7 = uVar4 - (longlong)(int)((uVar4 & 0xffffffff) / uVar3) * (longlong)(int)uVar3;
      uVar4 = func_0x82b29cb0(uVar2,*(undefined4 *)((int)((lVar7 + 2U & 0xffffffff) << 2) + iVar5),0
                             );
      uVar6 = func_0x82b29cb0(uVar2,*(undefined4 *)((int)((lVar7 + 5U & 0xffffffff) << 2) + iVar5),0
                             );
    }
    FUN_82efca20(auStack_470,0,0x400);
    func_0x82b29b88(uVar2,1);
    func_0x82b29c10(uVar2,0x687720ac);
    uVar3 = func_0x82b29cb0(uVar2,0x67070d04,0);
    if ((uVar3 & 0xffffffff) != 0) {
      func_0x827a0a78(auStack_470,0x200,uVar3);
    }
    if ((uVar4 & 0xffffffff) != 0) {
      func_0x827a0b98(auStack_470,0x200,uVar4);
    }
    iVar5 = param_1[0x49];
    *(undefined4 *)(iVar5 + 0x54) = DAT_8333639c;
    if (*(int *)(iVar5 + 0x98) == 0) {
      *(undefined4 *)(iVar5 + 0xa4) = 0;
    }
    else {
      func_0x827a0a78(*(int *)(iVar5 + 0x98),*(undefined2 *)(iVar5 + 0x9c),auStack_470);
      *(undefined4 *)(iVar5 + 0xa4) = 1;
    }
    iVar5 = param_1[0x49];
    *(undefined4 *)(iVar5 + 0x1a4) = DAT_833363ac;
    if (*(int *)(iVar5 + 0x1e8) == 0) {
      *(undefined4 *)(iVar5 + 500) = 0;
    }
    else {
      func_0x827a0a78(*(int *)(iVar5 + 0x1e8),*(undefined2 *)(iVar5 + 0x1ec),auStack_470);
      *(undefined4 *)(iVar5 + 500) = 1;
    }
    (**(code **)(*param_1 + 0xdc))(param_1,DAT_8333639c,0);
    (**(code **)(*param_1 + 0xdc))(param_1,DAT_833363ac,0);
    (**(code **)(*param_1 + 0xdc))(param_1,DAT_8333639c,1);
    (**(code **)(*param_1 + 0xdc))(param_1,DAT_833363ac,1);
    FUN_82efca20(auStack_470,0,0x400);
    if ((uVar6 & 0xffffffff) != 0) {
      func_0x827a0a78(auStack_470,0x200,uVar6);
    }
    iVar5 = param_1[0x49];
    *(undefined4 *)(iVar5 + 0x1f8) = DAT_833363b0;
    if (*(int *)(iVar5 + 0x23c) == 0) {
      *(undefined4 *)(iVar5 + 0x248) = 0;
    }
    else {
      func_0x827a0a78(*(int *)(iVar5 + 0x23c),*(undefined2 *)(iVar5 + 0x240),auStack_470);
      *(undefined4 *)(iVar5 + 0x248) = 1;
    }
  }
  (**(code **)(*param_1 + 0x128))(param_1,1);
  (**(code **)(*param_1 + 300))(param_1);
  (**(code **)(*param_1 + 0x124))(param_1);
  func_0x82b502d0(param_1,param_2);
  return;
}

