// rea decompile_all
// name: FUN_827eb5b8
// address: 0x827eb5b8
// body: available
// range: 0x827eb5b8-0x827eb6a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 318a9d9b83980b5f3718510ca55888d25f624cb818c80d32910f2e031e789892
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure3_probe/seeds.tsv (sha256 be93030cd18bfdd32853cd9e324ec0bdc49d3f34bff58ae7cfdd5b7a7fa6b14d: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827eb5b8(double param_1,double param_2,undefined1 *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  undefined1 uVar8;
  undefined1 uStack_19;
  undefined1 uStack_11;
  undefined1 uStack_9;
  
  fVar1 = 0.0;
  fVar2 = 100.0;
  fVar3 = (float)(50.0 - param_1) + (float)(param_2 - 50.0);
  fVar6 = (float)(50.0 - param_1) + (float)(50.0 - param_2);
  fVar4 = (float)(param_1 - 50.0) + (float)(param_2 - 50.0);
  fVar5 = (float)(param_1 - 50.0) + (float)(50.0 - param_2);
  fVar7 = fVar1;
  if ((0.0 <= fVar3) && (fVar7 = fVar3, 100.0 < fVar3)) {
    fVar7 = fVar2;
  }
  fVar3 = fVar1;
  if ((0.0 <= fVar6) && (fVar3 = fVar6, 100.0 < fVar6)) {
    fVar3 = fVar2;
  }
  fVar6 = fVar1;
  if ((0.0 <= fVar4) && (fVar6 = fVar4, 100.0 < fVar4)) {
    fVar6 = fVar2;
  }
  if ((0.0 <= fVar5) && (fVar1 = fVar5, 100.0 < fVar5)) {
    fVar1 = fVar2;
  }
  uStack_11 = (undefined1)(longlong)fVar6;
  uVar8 = uStack_11;
  uStack_19 = (undefined1)(longlong)fVar3;
  uStack_9 = (undefined1)(longlong)fVar1;
  uStack_11 = (undefined1)(longlong)fVar7;
  *param_3 = uVar8;
  param_3[3] = uStack_19;
  param_3[1] = uStack_9;
  param_3[2] = uStack_11;
  return;
}

