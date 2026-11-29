// rea decompile_all
// name: FUN_82b96d70
// address: 0x82b96d70
// body: available
// range: 0x82b96d70-0x82b96e37 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cf064b07e42c829b7bdcad9ffd93d636101dde04ce812a6fb84dbb4b571f1e60
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/post_bout3_probe/seeds.tsv (sha256 53e6e9c2f634a92f9120652fb741ef5398471a9bdf9b08ddc7470947aa3466a9: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_82b96d70(undefined8 param_1,int param_2)

{
  uint uVar1;
  undefined4 local_20 [8];
  
  local_20[0] = 0x38c;
  local_20[1] = 0x38d;
  local_20[2] = 0x38e;
  if (param_2 == 0) {
    local_20[3] = 0x38f;
    local_20[4] = 0x390;
    local_20[5] = 0x391;
    uVar1 = func_0x82ecf7e8(7,0);
    return local_20[uVar1 % 6];
  }
  uVar1 = func_0x82ecf7e8(7,0);
  return local_20[uVar1 % 3];
}

