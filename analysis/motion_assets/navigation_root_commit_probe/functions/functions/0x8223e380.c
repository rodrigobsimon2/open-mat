// rea decompile_all
// name: entry
// address: 0x8223e380
// body: available
// range: 0x8223e380-0x8223e497 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1101c03accdbea279499e8c938af76fe620799d631fd288bf2eb1beef717f63f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_commit_probe/seeds.tsv (sha256 eb9e12837f08baa51f333471d76252894714e3832a7f2e64be84881f17d36a8d: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(double param_1,int *param_2)

{
  float fVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  
  if (param_2[0x39] == 0) {
    (**(code **)(*param_2 + 0x20))();
  }
  dVar4 = 0.0;
  if (param_2[0x3a] == 0) {
    fVar1 = (float)param_2[0xe];
    param_2[0xe] = 0;
    fVar1 = (float)((double)fVar1 + param_1);
  }
  else {
    fVar1 = (float)param_2[0x3b];
  }
  dVar3 = (double)(float)param_2[0x3c];
  param_2[0x3c] = 0;
  func_0x8223b1e0((double)fVar1,param_2);
  param_2[0x44] = (int)(float)dVar4;
  if (param_2[0x43] != 0) {
    dVar2 = (double)((float)param_2[0x75] + (float)param_2[0x74]);
    if ((double)((float)param_2[0x75] + (float)param_2[0x74]) < 0.0) {
      dVar2 = dVar4;
    }
    if ((double)(float)param_2[0x73] <= dVar2) {
      func_0x8223c3c0(param_2[0x42]);
      param_2[0x43] = 0;
    }
  }
  fVar1 = (float)(dVar3 + (double)(float)param_2[0x3c]);
  param_2[0x3c] = (int)fVar1;
  if (fVar1 <= 3.1415927) {
    if (-3.1415927 <= fVar1) {
      return;
    }
    fVar1 = fVar1 + 6.2831855;
  }
  else {
    fVar1 = fVar1 - 6.2831855;
  }
  param_2[0x3c] = (int)fVar1;
  return;
}

