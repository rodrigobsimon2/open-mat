// rea decompile_all
// name: FUN_82cf5420
// address: 0x82cf5420
// body: available
// range: 0x82cf5420-0x82cf55eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 28d819b569e59e221ebed1e04c31c6aa3e86e6dbf22372dfbf91b7c1ef699b0a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_playable_probe/seeds.tsv (sha256 c815bfbbed39760aa602cdb1d3f70214f3b22440a917b39ecfcd0bdb5d701feb: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf5420(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  float fVar2;
  float *pfVar3;
  int iVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  
  pfVar3 = (float *)FUN_82efc90c();
  piVar1 = (int *)param_2;
  dVar6 = 0.0;
  dVar7 = 360.0;
  dVar5 = 57.2957763671875;
  if (DAT_8333a454 <= *(float *)(piVar1[0x109b] + 0x184)) {
    for (fVar2 = *(float *)(piVar1[0x109b] + 0x180) * 57.295776; 360.0 < fVar2;
        fVar2 = fVar2 - 360.0) {
    }
    for (; fVar2 < 0.0; fVar2 = fVar2 + 360.0) {
    }
    *pfVar3 = fVar2;
  }
  if (piVar1[0x109a] != 0) {
    iVar4 = piVar1[0x199];
    if ((iVar4 < 0) || (1 < iVar4)) {
      iVar4 = 0;
    }
    else {
      iVar4 = *(int *)((iVar4 + 1) * 4 + DAT_83574a68);
    }
    *pfVar3 = (float)(longlong)*(int *)(iVar4 + 0x3584);
  }
  iVar4 = (**(code **)(*piVar1 + 0xbc))(param_2);
  if ((iVar4 < 0) || (9 < iVar4)) {
    iVar4 = 0;
  }
  else {
    iVar4 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08);
  }
  if (DAT_8333a454 <= *(float *)(*(int *)(iVar4 + 0x426c) + 0x184)) {
    for (dVar5 = (double)*(float *)(*(int *)(iVar4 + 0x426c) + 0x180) * dVar5;
        dVar5 = (double)(float)dVar5, dVar7 < dVar5; dVar5 = dVar5 - dVar7) {
    }
    for (; dVar5 < dVar6; dVar5 = (double)(float)(dVar5 + dVar7)) {
    }
    pfVar3[0xd] = (float)dVar5;
  }
  if (*(int *)(iVar4 + 17000) != 0) {
    iVar4 = *(int *)(iVar4 + 0x664);
    if ((iVar4 < 0) || (1 < iVar4)) {
      iVar4 = 0;
    }
    else {
      iVar4 = *(int *)((iVar4 + 1) * 4 + DAT_83574a68);
    }
    pfVar3[0xd] = (float)(longlong)*(int *)(iVar4 + 0x3584);
  }
  return;
}

