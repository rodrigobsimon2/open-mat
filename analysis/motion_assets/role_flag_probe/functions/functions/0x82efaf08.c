// rea decompile_all
// name: FUN_82efaf08
// address: 0x82efaf08
// body: available
// range: 0x82efaf08-0x82efaf93 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62fceea403996ab7176db317392efe8192c49c846b799aa09a5f9680c7d21747
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/role_flag_probe/seeds.tsv (sha256 eff2d6c91f2aa94fb55d0a5d4006f5a37227e56cace29692955f5bb6129f52ac: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82efaf08(undefined4 *param_1,undefined8 param_2)

{
  undefined8 uVar1;
  undefined1 auStack_20 [16];
  
  FUN_82efe788(auStack_20,0xffffffff821625a8,param_2);
  uVar1 = (**(code **)(*(int *)*param_1 + 0xc))((int *)*param_1,auStack_20);
  if ((int)uVar1 != -1) {
    uVar1 = (**(code **)(*(int *)*param_1 + 0x14))((int *)*param_1,uVar1);
    return uVar1;
  }
  return 0;
}

