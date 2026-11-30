// rea decompile_all
// name: FUN_82cf55f0
// address: 0x82cf55f0
// body: available
// range: 0x82cf55f0-0x82cf58bf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf55f0(float *param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  param_1[6] = *(float *)(*(int *)(param_2 + 0x426c) + 0x184);
  fVar5 = DAT_8333b994;
  fVar2 = 0.0;
  if (0.0 < DAT_8333b97c - DAT_8333b998) {
    fVar2 = (param_1[1] - DAT_8333b998) / (DAT_8333b97c - DAT_8333b998);
  }
  fVar4 = fVar2 * DAT_8333b994;
  if (fVar2 * DAT_8333b994 < 1.0) {
    fVar4 = 0.0;
  }
  for (fVar2 = *(float *)(*(int *)(param_2 + 0x426c) + 0x180) * 57.295776; 360.0 < fVar2;
      fVar2 = fVar2 - 360.0) {
  }
  for (; fVar2 < 0.0; fVar2 = fVar2 + 360.0) {
  }
  for (fVar3 = fVar2 - *param_1; 180.0 < fVar3; fVar3 = fVar3 - 360.0) {
  }
  for (; fVar3 < -180.0; fVar3 = fVar3 + 360.0) {
  }
  if (param_1[6] < DAT_8333a454) {
    fVar1 = param_1[7];
    if (fVar1 <= 0.0) {
      if (fVar1 < 0.0) {
        fVar6 = -(param_1[8] / fVar4);
        if (fVar6 <= fVar1) goto LAB_82cf57c8;
        goto LAB_82cf5784;
      }
    }
    else {
      fVar6 = param_1[8] / fVar4;
      if (fVar1 <= fVar6) {
LAB_82cf57c8:
        param_1[7] = 0.0;
      }
      else {
LAB_82cf5784:
        fVar1 = fVar1 - fVar6;
LAB_82cf5788:
        param_1[7] = fVar1;
      }
    }
  }
  else if (fVar3 != 0.0) {
    if (0.0 < fVar3) {
      if ((fVar4 == 0.0) || (param_1[0xb] == 1.4013e-45)) {
        fVar1 = param_1[8];
        goto LAB_82cf5788;
      }
      param_1[7] = param_1[8] / fVar4 + param_1[7];
    }
    else if (fVar3 < 0.0) {
      if ((fVar4 == 0.0) || (param_1[0xb] == 0.0)) {
        param_1[7] = -param_1[8];
      }
      else {
        param_1[7] = param_1[7] - param_1[8] / fVar4;
      }
    }
  }
  fVar1 = param_1[7];
  param_1[0xc] = param_1[0xb];
  if (fVar1 == 0.0) {
    param_1[0xb] = 4.2039e-45;
  }
  else {
    if (fVar1 <= 0.0) {
      if (0.0 <= fVar1) goto LAB_82cf57f0;
      fVar6 = 0.0;
    }
    else {
      fVar6 = 1.4013e-45;
    }
    param_1[0xb] = fVar6;
  }
LAB_82cf57f0:
  if (param_1[0xc] == param_1[0xb]) {
    param_1[10] = DAT_833c80f0 * DAT_8333a044 + param_1[10];
  }
  else {
    param_1[10] = 0.0;
  }
  if (((fVar4 == 0.0) || (param_1[0xb] == 4.2039e-45)) || (param_1[10] <= fVar5)) {
    if ((0.0 < fVar3) && (fVar3 < fVar1)) {
      *param_1 = fVar2;
      param_1[0xb] = 4.2039e-45;
      param_1[7] = 0.0;
      goto LAB_82cf588c;
    }
    if ((fVar3 < 0.0) && (fVar1 < fVar3)) {
      *param_1 = fVar2;
      param_1[0xb] = 4.2039e-45;
      param_1[7] = 0.0;
      goto LAB_82cf588c;
    }
  }
  *param_1 = fVar1 + *param_1;
LAB_82cf588c:
  for (fVar2 = *param_1; 360.0 < fVar2; fVar2 = fVar2 - 360.0) {
  }
  for (; fVar2 < 0.0; fVar2 = fVar2 + 360.0) {
  }
  *param_1 = fVar2;
  return;
}

