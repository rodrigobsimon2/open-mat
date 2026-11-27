// rea decompile_all
// name: entry
// address: 0x82b9a790
// body: available
// range: 0x82b9a790-0x82b9a833 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af3a26b0031e67cbfffdd72a0498c6ef40c9fe47257d062346913ec4935d6fab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_executor_probe/seeds.tsv (sha256 b6a16685feb7c429ddca7a8535072c46a9d63aef5a0af432f7e3b3f81987e43d: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(int param_1)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  longlong lVar4;
  
  puVar1 = (undefined1 *)(param_1 + 0x8e0);
  puVar2 = (undefined4 *)(param_1 + 0x620);
  lVar4 = 0x10;
  puVar3 = (undefined4 *)(param_1 + 100);
  do {
    if (puVar2[0x20] == 0) {
      *puVar3 = 0;
      puVar3[2] = 0xffffffff;
      puVar3[3] = 0;
      puVar3[6] = 0;
      puVar3[-1] = 0xffffffff;
      *puVar3 = 2;
      puVar3[1] = 0;
      puVar3[2] = 0xffffffff;
      puVar3[9] = 0;
      puVar3[0xc] = 0;
      puVar3[10] = 0xffffffff;
      puVar3[0xb] = 0;
      puVar3[0xd] = 0;
      puVar3[0xe] = 0xffffffff;
      puVar3[0xf] = 0xffffffff;
      puVar3[0x10] = 0xffffffff;
      *puVar2 = 0;
      puVar2[0x10] = 0x3e000000;
      *puVar1 = 0;
      puVar2[0x30] = 0;
    }
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 0x14;
    puVar1 = puVar1 + 0xc;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  return;
}

