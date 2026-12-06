// rea decompile_all
// name: FUN_82be9740
// address: 0x82be9740
// body: available
// range: 0x82be9740-0x82be9813 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be9740(void)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_82efc900();
  *puVar1 = &DAT_82136e54;
  func_0x82be4970();
  FUN_82be81e0(puVar1);
  puVar1[0x3ab7] = 0;
  if ((puVar1[0x3ab8] & 0x80000000) == 0) {
    (**(code **)(PTR_DAT_8327bccc + 0x10))(0xffffffff8327bccc,puVar1[0x3ab6],puVar1[0x3ab8] << 2);
  }
  puVar1[0x3ab6] = 0;
  puVar1[0x3ab8] = 0x80000000;
  puVar1[0x2edc] = 0;
  if ((puVar1[0x2edd] & 0x80000000) == 0) {
    (**(code **)(PTR_DAT_8327bccc + 0x10))(0xffffffff8327bccc,puVar1[0x2edb],puVar1[0x2edd] << 2);
  }
  puVar1[0x2edb] = 0;
  puVar1[0x2edd] = 0x80000000;
  func_0x82d65e00(puVar1 + 0x2ecf);
  func_0x82be8f08(puVar1);
  return;
}

