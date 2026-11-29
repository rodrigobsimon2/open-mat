// rea decompile_all
// name: entry
// address: 0x82b96cc8
// body: available
// range: 0x82b96cc8-0x82b96d6f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b21e41d04f94749a2750c6046079a9464ca59d49eef6139c651980aa92508a9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/post_bout_probe/seeds.tsv (sha256 8c90072c7c0ecbdd42a4fff443ff845f1e91a2013ad99238a23c64350a42844c: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 entry(undefined8 param_1,int param_2)

{
  uint uVar1;
  undefined4 local_30 [4];
  undefined4 local_20 [8];
  
  if (param_2 == 0) {
    local_20[0] = 0x392;
    local_20[1] = 0x393;
    local_20[2] = 0x395;
    local_20[3] = 0x396;
    local_20[4] = 0x397;
    uVar1 = func_0x82ecf7e8(6,0);
    return local_20[uVar1 % 5];
  }
  local_30[0] = 0x392;
  local_30[1] = 0x393;
  uVar1 = func_0x82ecf7e8(6,0);
  return local_30[uVar1 & 1];
}

