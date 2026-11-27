// rea decompile_all
// name: FUN_827a42c0
// address: 0x827a42c0
// body: available
// range: 0x827a42c0-0x827a435f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a42c0(float *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  int in_r0;
  double dVar4;
  double dVar5;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float afStack_30 [6];
  
  altv207_13(in_vs32,in_vs36);
  fVar2 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  fVar1 = param_2[3];
  pfVar3 = (float *)((int)afStack_30 + in_r0 & 0xfffffff0);
  *pfVar3 = fVar2;
  pfVar3[1] = fVar2;
  pfVar3[2] = fVar2;
  pfVar3[3] = fVar2;
  dVar5 = (double)SQRT(afStack_30[0]);
  dVar4 = (double)FUN_82efda48(dVar5,(double)fVar1);
  if (0.0 < dVar5) {
    dVar5 = (double)(float)((double)(float)dVar4 / dVar5);
  }
  *param_1 = (float)((double)*param_2 * dVar5);
  param_1[1] = (float)((double)param_2[1] * dVar5);
  param_1[2] = (float)((double)param_2[2] * dVar5);
  param_1[3] = 0.0;
  return;
}

