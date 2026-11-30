// rea decompile_all
// name: FUN_82cf5d50
// address: 0x82cf5d50
// body: available
// range: 0x82cf5d50-0x82cf5ebf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82cf5d50(float *param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float *pfVar7;
  float fStack_10;
  float afStack_c [3];
  
  for (fVar1 = *param_1; 360.0 < fVar1; fVar1 = fVar1 - 360.0) {
  }
  for (; fVar1 < 0.0; fVar1 = fVar1 + 360.0) {
  }
  for (fVar2 = param_1[0xd]; 360.0 < fVar2; fVar2 = fVar2 - 360.0) {
  }
  for (; fVar2 < 0.0; fVar2 = fVar2 + 360.0) {
  }
  for (fVar3 = param_1[1]; 360.0 < fVar3; fVar3 = fVar3 - 360.0) {
  }
  for (; fVar3 < 0.0; fVar3 = fVar3 + 360.0) {
  }
  for (fVar4 = param_1[0xe]; 360.0 < fVar4; fVar4 = fVar4 - 360.0) {
  }
  for (; fVar4 < 0.0; fVar4 = fVar4 + 360.0) {
  }
  fVar5 = fVar1 - fVar3 * 0.5;
  fVar1 = fVar3 * 0.5 + fVar1;
  fVar6 = fVar2 - fVar4 * 0.5;
  fVar2 = fVar4 * 0.5 + fVar2;
  if ((fVar5 < 0.0) || (fVar6 < 0.0)) {
    fVar5 = fVar5 + 360.0;
    fVar1 = fVar1 + 360.0;
    fVar6 = fVar6 + 360.0;
    fVar2 = fVar2 + 360.0;
  }
  if (fVar2 < fVar5) {
    fVar6 = fVar6 + 360.0;
    fVar2 = fVar2 + 360.0;
  }
  if (fVar1 < fVar6) {
    fVar5 = fVar5 + 360.0;
    fVar1 = fVar1 + 360.0;
  }
  if (fVar5 <= fVar6) {
    fVar5 = fVar6;
  }
  if (fVar1 < fVar2) {
    fVar2 = fVar1;
  }
  afStack_c[0] = fVar2 - fVar5;
  fStack_10 = 0.0;
  pfVar7 = &fStack_10;
  if (0.0 <= fVar2 - fVar5) {
    pfVar7 = afStack_c;
  }
  if (fVar4 <= fVar3) {
    return (double)(*pfVar7 / fVar4);
  }
  return (double)(*pfVar7 / fVar3);
}

