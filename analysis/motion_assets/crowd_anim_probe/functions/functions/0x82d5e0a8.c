// rea decompile_all
// name: FUN_82d5e0a8
// address: 0x82d5e0a8
// body: available
// range: 0x82d5e0a8-0x82d5e113 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82d5e0a8(undefined8 param_1,uint param_2)

{
  ulonglong uVar1;
  undefined *local_10;
  undefined4 local_c;
  
  uVar1 = 0;
  if (param_2 != 0) {
    if ((param_2 < 0x15555556) &&
       (uVar1 = func_0x82220188(((ulonglong)param_2 + ((ulonglong)param_2 & 0x7fffffff) * 2 &
                                0x3fffffff) << 2), (uVar1 & 0xffffffff) != 0)) {
      return uVar1;
    }
    local_c = 0;
    local_10 = &DAT_82002158;
    uVar1 = func_0x8224e6b0(&local_10);
  }
  return uVar1;
}

