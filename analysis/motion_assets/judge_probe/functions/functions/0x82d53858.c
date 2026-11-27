// rea decompile_all
// name: FUN_82d53858
// address: 0x82d53858
// body: available
// range: 0x82d53858-0x82d538d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82d53858(undefined4 *param_1)

{
  undefined4 *puVar1;
  longlong lVar2;
  
  FUN_82d536d8();
  puVar1 = param_1 + 0x46;
  param_1[0x28] = 0;
  lVar2 = 0x1e;
  *param_1 = &PTR_FUN_8214f4fc;
  do {
    puVar1[0x1f] = 0xffffffff;
    puVar1[-0x1d] = 0xffffffff;
    puVar1 = puVar1 + 1;
    *puVar1 = 0xffffffff;
    lVar2 = lVar2 + -1;
  } while (lVar2 != 0);
  param_1[0x83] = 0;
  param_1[0x84] = 0;
  param_1[0x85] = 0xffffffff;
  param_1[0x86] = 0;
  param_1[0x87] = 0;
  return param_1;
}

