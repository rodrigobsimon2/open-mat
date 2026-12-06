// rea decompile_all
// name: FUN_82be2068
// address: 0x82be2068
// body: available
// range: 0x82be2068-0x82be2117 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be2068(undefined4 *param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  longlong lVar2;
  
  *param_1 = param_2;
  puVar1 = param_1 + 0x24;
  lVar2 = 5;
  do {
    puVar1[-0x23] = 0;
    puVar1[-0x19] = 0;
    puVar1[-0xe] = 0x3f800000;
    puVar1[-0x14] = 0;
    puVar1[6] = 0;
    puVar1 = puVar1 + 1;
    *puVar1 = 0;
    lVar2 = lVar2 + -1;
  } while (lVar2 != 0);
  param_1[0x15] = 4;
  param_1[6] = 0x459c4000;
  param_1[8] = 0x44fa0000;
  param_1[7] = 0x44fa0000;
  param_1[10] = 0x44fa0000;
  param_1[9] = 0x44fa0000;
  param_1[0x1b] = 0xbf800000;
  param_1[0x1d] = 0x44610000;
  param_1[0x1c] = 0x44610000;
  param_1[0x1f] = 0x44610000;
  param_1[0x1e] = 0x44610000;
  param_1[0x20] = 0xbf800000;
  param_1[0x22] = 0x42c80000;
  param_1[0x21] = 0x42c80000;
  param_1[0x24] = 0x42c80000;
  param_1[0x23] = 0x42c80000;
  return;
}

