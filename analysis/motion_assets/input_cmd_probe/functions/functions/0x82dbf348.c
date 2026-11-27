// rea decompile_all
// name: FUN_82dbf348
// address: 0x82dbf348
// body: available
// range: 0x82dbf348-0x82dbf42f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e7206e82e86098379400532d9fa4b35580ea1d1e3148129442af2abdaa83c4f7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/input_cmd_probe/seeds.tsv (sha256 4f34cedf903126cc3b5fe42d2350dfb747129681bec3ada554ebf87764bca3a2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82dbf348(undefined4 *param_1,int param_2)

{
  if ((((DAT_8333a48c == 0) || (*(int *)(*(int *)(param_2 + 0x10) + 0x39ec) != 0)) ||
      (0.0 < *(float *)(*(int *)(param_2 + 0x10) + 0x39f0))) ||
     (*(int **)(param_2 + 0x1c) == (int *)0x0)) {
    param_1[7] = 0;
    param_1[4] = 0;
    param_1[0x13] = 0;
    param_1[0x12] = 0;
    param_1[0x11] = 0xffffffff;
    param_1[0x10] = 0xffffffff;
    param_1[0xf] = 0xffffffff;
    param_1[0xe] = 0;
    param_1[0xd] = 0;
    param_1[0xc] = 0;
    param_1[0xb] = 0xffffffff;
    param_1[10] = 0;
    param_1[9] = 1;
    param_1[8] = 8;
    param_1[6] = 0;
    param_1[5] = 0;
    param_1[3] = 0xffffffff;
    param_1[2] = 0;
    param_1[1] = 0;
    *param_1 = 0;
  }
  else {
    (**(code **)(**(int **)(param_2 + 0x1c) + 0x7c))();
  }
  return param_1;
}

