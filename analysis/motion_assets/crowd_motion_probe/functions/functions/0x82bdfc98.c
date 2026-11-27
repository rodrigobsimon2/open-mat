// rea decompile_all
// name: FUN_82bdfc98
// address: 0x82bdfc98
// body: available
// range: 0x82bdfc98-0x82bdfecf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bdfc98(void)

{
  bool bVar1;
  int iVar3;
  int iVar4;
  ulonglong uVar2;
  longlong lVar5;
  ulonglong uVar6;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined1 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 local_3c;
  
  iVar3 = FUN_82efc904();
  bVar1 = false;
  if ((*(int *)(iVar3 + 0xa4) != *(int *)(iVar3 + 0xa8)) ||
     (*(int *)(iVar3 + 0xb4) != *(int *)(iVar3 + 0xb8))) {
    iVar4 = FUN_82bdf0c8(iVar3);
    if ((iVar4 != 0) && (*(int *)(iVar3 + 0xb4) == *(int *)(iVar3 + 0xb8))) {
      bVar1 = true;
    }
    iVar4 = FUN_82bdf198(iVar3);
    if ((((iVar4 != 0) && (*(int *)(iVar3 + 0xa4) == *(int *)(iVar3 + 0xa8))) || (bVar1)) &&
       (DAT_8344ac84 != 0)) {
      func_0x82b77558();
    }
  }
  if (((*(int *)(iVar3 + 0xc4) != *(int *)(iVar3 + 200)) &&
      (iVar4 = FUN_82bdf268(iVar3), iVar4 != 0)) && (DAT_8344ac84 != 0)) {
    func_0x82b6fe40(DAT_8344ac84,0x14);
  }
  if (((*(int *)(iVar3 + 0x44) != 0) && (iVar4 = func_0x82bdefa8(iVar3), iVar4 != 0)) &&
     (*(int *)(iVar3 + 0x44) != 0)) {
    if (*(int *)(iVar3 + 0x48) == 0) {
      *(undefined4 *)(iVar3 + 0x3c) = *(undefined4 *)(iVar3 + 0x4c);
    }
    *(undefined4 *)(iVar3 + 0x44) = 0;
  }
  if (((*(int *)(iVar3 + 0x44) == 0) && (*(int *)(iVar3 + 0x5c) == 0)) &&
     (*(int *)(iVar3 + 0x8c) != 0)) {
    *(undefined4 *)(iVar3 + 0x8c) = 0;
    *(int *)(iVar3 + 0x90) = *(int *)(iVar3 + 0x90) + 1;
    uVar6 = (ulonglong)DAT_833c80f8;
    uVar2 = func_0x82eda338(0xffffffff83574900);
    trapWord(6,uVar6 & 0xffffffff,0);
    if (0 < (int)((uVar2 & 0xffffffff) / (uVar6 & 0xffffffff))) {
      local_60 = 0;
      local_58 = 0;
      local_54 = 0xffffffff;
      local_50 = 0xff;
      local_4c = 0;
      local_48 = 0;
      local_44 = 0;
      local_40 = 0xffffffff;
      local_3c = 0;
      local_5c = 2;
      FUN_82bdf430(iVar3,&local_60);
      *(undefined4 *)(iVar3 + 0x90) = 0;
    }
  }
  lVar5 = 0;
  while( true ) {
    if (*(int *)(iVar3 + 0x28) == 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = *(int *)(*(int *)(iVar3 + 0x28) + 0x10);
    }
    if (iVar4 <= (int)lVar5) break;
    FUN_82bdfae8(iVar3,lVar5);
    lVar5 = lVar5 + 1;
  }
  if ((DAT_83574a08 != 0) && ((*(uint *)(DAT_83574a08 + 0x3d70) & 0x2000) != 0)) {
    *(undefined4 *)(iVar3 + 0x88) = 0x15e;
  }
  func_0x82bddc28(iVar3 + 0x3c);
  return;
}

