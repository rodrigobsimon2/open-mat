// rea decompile_all
// name: FUN_82d76600
// address: 0x82d76600
// body: available
// range: 0x82d76600-0x82d7674b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d76600(double param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  double dVar3;
  
  fVar1 = param_2[9];
  param_2[9] = 0.0;
  if (param_2[8] == 0.0) {
    if (fVar1 == 0.0) {
      dVar3 = (double)param_2[1];
      if (0.0 <= dVar3) {
        if ((dVar3 == 0.0) ||
           ((*param_2 < 1.0 &&
            (fVar1 = (float)(param_1 / dVar3) + *param_2, *param_2 = fVar1, 1.0 < fVar1)))) {
          *param_2 = 1.0;
        }
      }
      else {
        *param_2 = 0.0;
      }
      dVar3 = (double)param_2[5];
      if (dVar3 < 0.0) {
        param_2[4] = 0.0;
        return;
      }
      if (dVar3 != 0.0) {
        if (1.0 <= param_2[4]) {
          return;
        }
        fVar1 = (float)(param_1 / dVar3) + param_2[4];
        param_2[4] = fVar1;
        if (fVar1 <= 1.0) {
          return;
        }
      }
      param_2[4] = 1.0;
      return;
    }
    fVar2 = 1.0;
  }
  else {
    fVar2 = 0.0;
    if (fVar1 == 0.0) {
      dVar3 = (double)param_2[1];
      if (((dVar3 < 0.0) || (dVar3 == 0.0)) ||
         ((0.0 < *param_2 &&
          (fVar1 = *param_2 - (float)(param_1 / dVar3), *param_2 = fVar1, fVar1 < 0.0)))) {
        *param_2 = 0.0;
      }
      dVar3 = (double)param_2[5];
      if ((0.0 <= dVar3) && (dVar3 != 0.0)) {
        if (param_2[4] <= 0.0) {
          return;
        }
        fVar1 = param_2[4] - (float)(param_1 / dVar3);
        param_2[4] = fVar1;
        if (0.0 <= fVar1) {
          return;
        }
      }
      param_2[4] = 0.0;
      return;
    }
  }
  *param_2 = fVar2;
  param_2[4] = fVar2;
  return;
}

