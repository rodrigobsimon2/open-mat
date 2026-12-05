// rea decompile_all
// name: FUN_82c8ba38
// address: 0x82c8ba38
// body: available
// range: 0x82c8ba38-0x82c8bb03 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c8ba38(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  longlong lVar4;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58 [22];
  
  iVar2 = FUN_82efc908();
  if ((param_2 & 0xffffffff) != 0) {
    func_0x82c8b240();
    *(undefined4 *)(iVar2 + 0x120) = 1;
    if (DAT_8344ac98 != 0) {
      func_0x82b93ff0(DAT_8344ac98,*(undefined4 *)((int)param_2 + 0x664));
    }
    iVar1 = DAT_835329a0;
    if (DAT_835329a0 != 0) {
      puVar3 = local_58;
      local_58[0] = 0;
      lVar4 = 8;
      do {
        puVar3 = puVar3 + 1;
        *puVar3 = 0;
        lVar4 = lVar4 + -1;
      } while (lVar4 != 0);
      local_5c = *(undefined4 *)((int)param_2 + 0x664);
      local_60 = 0xd;
      if (((param_3 & 0xffffffff) != 0) &&
         (puVar3 = (undefined4 *)FUN_82b9c8a8(*(undefined4 *)(iVar2 + 0xbc),param_3),
         puVar3 != (undefined4 *)0x0)) {
        local_58[0] = *puVar3;
      }
      FUN_82d53c70(iVar1,&local_60);
    }
    lVar4 = func_0x82b33760();
    func_0x82cce190(lVar4 + 0x80,0x15,1);
  }
  return;
}

