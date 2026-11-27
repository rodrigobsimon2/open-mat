// rea decompile_all
// name: FUN_82be3108
// address: 0x82be3108
// body: available
// range: 0x82be3108-0x82be31c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be3108(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined8 extraout_f1;
  undefined8 uVar5;
  undefined1 auStack_1d0 [4];
  int local_1cc;
  undefined1 auStack_100 [4];
  int local_fc;
  
  iVar3 = FUN_82efc90c();
  iVar2 = (int)((param_2 & 0xffffffff) << 2);
  iVar1 = *(int *)(*(int *)(*(int *)(iVar3 + 0xc) + 0x20) + iVar2);
  if (iVar1 < 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = *(undefined4 *)(iVar1 * 4 + *(int *)(*(int *)(iVar3 + 0xc) + 8));
  }
  uVar5 = extraout_f1;
  func_0x825a3750(auStack_1d0);
  func_0x825a32c8(uVar4,auStack_1d0);
  iVar1 = *(int *)(*(int *)(*(int *)(iVar3 + 0x40) + 0x20) + iVar2);
  if (iVar1 < 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = *(undefined4 *)(iVar1 * 4 + *(int *)(*(int *)(iVar3 + 0x40) + 8));
  }
  func_0x825a3750(auStack_100);
  func_0x825a32c8(uVar4,auStack_100);
  if ((local_1cc != 0) && (local_fc != 0)) {
    func_0x82254eb0(uVar5);
  }
  return;
}

