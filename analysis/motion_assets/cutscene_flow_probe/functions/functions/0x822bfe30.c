// rea decompile_all
// name: FUN_822bfe30
// address: 0x822bfe30
// body: available
// range: 0x822bfe30-0x822bff87 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bfe30(void)

{
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  ulonglong uVar1;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined1 auStack_a8 [128];
  undefined4 local_28;
  undefined4 local_24;
  
  iVar2 = FUN_82efc90c();
  iVar3 = *(int *)(iVar2 + 0x4c8);
  if (iVar3 == 2) {
    if (DAT_8344a8a8 == 0) {
      *(undefined4 *)(iVar2 + 0x4c8) = 5;
    }
    else {
      FUN_82efca20(auStack_a8,0,0x80);
      local_b4 = 0;
      local_ac = 0;
      local_c0 = 1;
      local_28 = 0;
      local_24 = 0xffffffff;
      FUN_82efca20(auStack_a8,0,0x80);
      local_bc = 1;
      local_b0 = 0x15;
      local_b8 = 8;
      func_0x8279fe68(auStack_a8,0x80,0xffffffff8200f4fc);
      uVar4 = func_0x82b293c8(DAT_8344a8a8,&local_c0);
      *(undefined4 *)(iVar2 + 0x4e0) = uVar4;
      *(undefined4 *)(iVar2 + 0x4c8) = 3;
    }
  }
  else if (iVar3 != 3) {
    if (iVar3 != 4) {
      return;
    }
    if ((DAT_8344a8a8 != 0) &&
       (iVar3 = func_0x82b29738(DAT_8344a8a8,*(undefined4 *)(iVar2 + 0x4e0)), iVar3 != 1)) {
      return;
    }
    *(undefined4 *)(iVar2 + 0x4e0) = 0xffffffff;
    *(undefined4 *)(iVar2 + 0x4c8) = 5;
    return;
  }
  if (DAT_8344a8a8 != 0) {
    iVar3 = func_0x82b29638(DAT_8344a8a8,*(undefined4 *)(iVar2 + 0x4e0));
    if (iVar3 != 1) {
      return;
    }
    uVar1 = func_0x82b29548(DAT_8344a8a8,*(undefined4 *)(iVar2 + 0x4e0));
    if ((uVar1 & 0xffffffff) != 0) {
      FUN_822bda18(iVar2,uVar1);
    }
    func_0x82b294d0(DAT_8344a8a8,*(undefined4 *)(iVar2 + 0x4e0));
  }
  *(undefined4 *)(iVar2 + 0x4c8) = 4;
  return;
}

