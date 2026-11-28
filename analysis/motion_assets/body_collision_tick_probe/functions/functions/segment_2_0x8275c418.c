// rea decompile_all
// name: FUN_segment_2__8275c418
// address: segment_2:0x8275c418
// body: available
// range: segment_2:0x8275c418-segment_2:0x8275c50b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_segment_2__8275c418(int *param_1,float *param_2)

{
  uint uVar1;
  float fStack_30;
  float fStack_2c;
  
  (**(code **)(*param_1 + 0x24))(&fStack_30,param_1);
  uVar1 = param_1[0x25];
  *param_2 = -fStack_30;
  param_2[1] = -fStack_2c;
  param_2[3] = 1.0;
  param_2[2] = (float)uVar1;
  uVar1 = param_1[0x25];
  param_2[4] = -fStack_30;
  param_2[5] = fStack_2c;
  param_2[7] = 1.0;
  param_2[6] = (float)uVar1;
  uVar1 = param_1[0x25];
  param_2[8] = fStack_30;
  param_2[9] = -fStack_2c;
  param_2[10] = (float)uVar1;
  param_2[0xb] = 1.0;
  uVar1 = param_1[0x25];
  param_2[0xc] = fStack_30;
  param_2[0xd] = fStack_2c;
  param_2[0xe] = (float)uVar1;
  param_2[0xf] = 1.0;
  return;
}

