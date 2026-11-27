// rea decompile_all
// name: FUN_82ef20c8
// address: 0x82ef20c8
// body: available
// range: 0x82ef20c8-0x82ef217f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82ef20c8(uint *param_1,byte *param_2)

{
  ulonglong uVar1;
  
  uVar1 = func_0x82ef14f8(param_1 + ((((int)(char)param_2[4] >> 2 ^ (int)(char)param_2[2]) >> 1 ^
                                     (int)(char)param_2[5] << 4) & 0xffU ^
                                     (uint)(param_2[1] ^ *param_2) ^ (param_2[3] & 0x3f) << 2) * 4 +
                                    1);
  if ((int)uVar1 == -1) {
    return 0;
  }
  return (uVar1 & 0x7ffffff) * 0x20 + (ulonglong)*param_1 + 4;
}

