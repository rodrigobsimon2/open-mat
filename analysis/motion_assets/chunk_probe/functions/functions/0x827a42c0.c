// rea decompile_all
// name: FUN_827a42c0
// address: 0x827a42c0
// body: available
// range: 0x827a42c0-0x827a435f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7bb623cc2a825b2d05612cc9008058a2653ce900825780e17d109e4106715a94
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/chunk_probe/seeds.tsv (sha256 e2822244b32ac1f746e023128cf0eadbf962ef5db0f29cbc347cf45efab895e2: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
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
  float local_30 [6];
  
  altv207_13(in_vs32,in_vs36);
  fVar2 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  fVar1 = param_2[3];
  pfVar3 = (float *)((int)local_30 + in_r0 & 0xfffffff0);
  *pfVar3 = fVar2;
  pfVar3[1] = fVar2;
  pfVar3[2] = fVar2;
  pfVar3[3] = fVar2;
  dVar5 = (double)SQRT(local_30[0]);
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

