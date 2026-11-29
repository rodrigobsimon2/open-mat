// rea decompile_all
// name: entry
// address: 0x82cd2868
// body: available
// range: 0x82cd2868-0x82cd290f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f17ed084479d905892c20e2ccf421ca34ca8184ad59b4ac513f7d3b7085740f0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam4_probe/seeds.tsv (sha256 e6d2337e54b889657ccf4f53c3cd48b4f1cc0a7614952a5ac33df61b30c3fbd3: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(double param_1,double param_2,undefined8 *param_3,float *param_4,float *param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  undefined8 uVar6;
  double dVar7;
  
  if (param_1 <= 0.0) {
    uVar6 = *(undefined8 *)(param_5 + 2);
    *param_3 = *(undefined8 *)param_5;
    param_3[1] = uVar6;
    return;
  }
  fVar3 = param_5[1] - param_4[1];
  fVar2 = param_4[2];
  fVar4 = param_5[2] - fVar2;
  fVar5 = *param_5 - *param_4;
  dVar7 = (double)(float)((double)SQRT(fVar5 * fVar5 + fVar4 * fVar4 + fVar3 * fVar3) / param_1);
  if (param_2 < dVar7) {
    dVar7 = param_2;
  }
  fVar1 = (float)(dVar7 * dVar7);
  *param_3 = CONCAT44(fVar1 * fVar5 + *param_4,fVar1 * fVar3 + param_4[1]);
  param_3[1] = CONCAT44(fVar1 * fVar4 + fVar2,0x3f800000);
  return;
}

