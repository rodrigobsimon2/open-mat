// rea decompile_all
// name: FUN_8275c2a8
// address: 0x8275c2a8
// body: available
// range: 0x8275c2a8-0x8275c377 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8275c2a8(int *param_1,float *param_2)

{
  float fVar1;
  float local_30;
  float local_2c;
  
  (**(code **)(*param_1 + 0x24))(&local_30,param_1);
  param_1[4] = (int)(*param_2 - local_30);
  param_1[5] = (int)(param_2[1] + local_2c);
  param_1[0x30] = (int)-(local_30 * 2.0 - *param_2);
  param_1[0x31] = (int)param_2[1];
  param_1[0x34] = (int)*param_2;
  param_1[0x35] = (int)(local_2c * 2.0 + param_2[1]);
  fVar1 = param_2[2];
  param_1[6] = (int)fVar1;
  param_1[0x36] = (int)fVar1;
  *(undefined8 *)(param_1 + 0x20) = *(undefined8 *)(param_1 + 4);
  param_1[0x32] = (int)fVar1;
  *(undefined8 *)(param_1 + 0x22) = *(undefined8 *)(param_1 + 6);
  param_1[0x25] = (int)(longlong)fVar1;
  return;
}

