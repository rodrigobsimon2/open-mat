// rea decompile_all
// name: FUN_822d5770
// address: 0x822d5770
// body: available
// range: 0x822d5770-0x822d59d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822d5770(undefined8 param_1,longlong param_2,ulonglong param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  longlong lVar6;
  int iVar10;
  undefined8 uVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  undefined4 uVar11;
  longlong lVar12;
  undefined **local_370;
  undefined1 local_36c;
  undefined1 local_260;
  undefined1 auStack_25f [255];
  undefined **local_160 [88];
  
  lVar6 = FUN_82efc8f4();
  iVar10 = func_0x8225d470();
  if (iVar10 == 0) {
    return;
  }
  lVar12 = param_2 * 0x54 + lVar6;
  iVar10 = (int)lVar12;
  if (*(int *)(iVar10 + 0x3e0) != 0) {
    return;
  }
  if (*(int *)(iVar10 + 0x3ec) != -1) {
    return;
  }
  FUN_822d4d18(lVar6,lVar12 + 0x3e0);
  func_0x8225d470();
  uVar7 = func_0x8225e2f8();
  *(int *)(iVar10 + 0x3ec) = (int)uVar7;
  if ((int)uVar7 < 0) {
    return;
  }
  *(undefined4 *)(iVar10 + 0x42c) = param_6;
  iVar5 = (int)((param_3 & 0xffffffff) << 2);
  *(undefined4 *)(iVar10 + 0x41c) = param_5;
  iVar4 = (int)lVar6;
  *(undefined4 *)(((int)param_2 + 0xc) * 0x54 + iVar4) = param_4;
  *(undefined4 *)(iVar10 + 0x3f4) = 0;
  iVar1 = *(int *)(iVar5 + iVar4);
  if (iVar1 == 0) {
    func_0x8225d470();
    uVar9 = func_0x8225d488();
    uVar11 = *(undefined4 *)(iVar10 + 0x3ec);
  }
  else {
    if (*(int *)((int)((param_3 + 0x3e & 0xffffffff) << 2) + iVar4) == 0) {
      uVar11 = *(undefined4 *)((int)((param_3 + 0x7c & 0xffffffff) << 2) + iVar4);
      uVar8 = func_0x8225d470();
      func_0x8225d928(uVar8,uVar7,iVar1,uVar11);
      goto LAB_822d5994;
    }
    local_260 = 0;
    FUN_82efca20(auStack_25f,0,0xff);
    FUN_82efe4b0(&local_260,0xff,0xffffffff82003db0,0xffffffff82003db8,iVar1);
    func_0x827a57c8(local_160,&local_260,8);
    uVar7 = func_0x82822f48();
    local_36c = 0;
    local_370 = (undefined **)&DAT_82003d9c;
    func_0x827a3098(&local_370,uVar7);
    local_160[0] = &PTR_FUN_820012a0;
    uVar7 = func_0x82822f48(&local_370);
    uVar9 = func_0x827a1dd0(uVar7,8);
    if ((uVar9 & 0xffffffff) != 0) {
      FUN_822d4c48(lVar12 + 0x414,uVar9 + 0x7ff & 0xfffff800);
      if (*(int *)(iVar10 + 0x414) != 0) {
        uVar11 = func_0x827a1e50(&local_260,0,uVar9,*(int *)(iVar10 + 0x414),8,0xffffffffffffffff,0)
        ;
        *(undefined4 *)(iVar10 + 0x410) = uVar11;
      }
    }
    local_370 = &PTR_FUN_820012a0;
    if (*(int *)(iVar10 + 0x410) < 0) {
      if (*(int *)(iVar10 + 0x414) != 0) {
        func_0x8279dfd0(*(int *)(iVar10 + 0x414),0);
      }
      *(undefined4 *)(iVar10 + 0x418) = 0;
      *(undefined4 *)(iVar10 + 0x414) = 0;
      uVar11 = *(undefined4 *)(iVar10 + 0x3ec);
      uVar2 = *(undefined4 *)(iVar5 + iVar4);
      uVar3 = *(undefined4 *)((int)((param_3 + 0x7c & 0xffffffff) << 2) + iVar4);
      uVar7 = func_0x8225d470();
      func_0x8225d928(uVar7,uVar11,uVar2,uVar3);
      goto LAB_822d5994;
    }
    uVar11 = *(undefined4 *)(iVar10 + 0x3ec);
    uVar9 = (ulonglong)*(uint *)(iVar10 + 0x414);
  }
  uVar7 = func_0x8225d470();
  func_0x8225d980(uVar7,uVar11,uVar9);
LAB_822d5994:
  uVar11 = *(undefined4 *)(iVar10 + 0x3ec);
  uVar7 = func_0x8225d470();
  func_0x8225d9d0(uVar7,uVar11,0);
  uVar11 = *(undefined4 *)(iVar10 + 0x3ec);
  uVar7 = func_0x8225d470();
  func_0x8225da20(uVar7,uVar11,1);
  FUN_822d4728(lVar6,param_2,1);
  return;
}

