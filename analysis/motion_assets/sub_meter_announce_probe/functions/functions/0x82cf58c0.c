// rea decompile_all
// name: FUN_82cf58c0
// address: 0x82cf58c0
// body: available
// range: 0x82cf58c0-0x82cf5b53 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf58c0(int param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  undefined4 uVar6;
  
  *(undefined4 *)(param_1 + 0x4c) = *(undefined4 *)(*(int *)(param_2 + 0x426c) + 0x184);
  fVar5 = DAT_8333b99c;
  for (fVar2 = *(float *)(*(int *)(param_2 + 0x426c) + 0x180) * 57.295776; 360.0 < fVar2;
      fVar2 = fVar2 - 360.0) {
  }
  for (; fVar2 < 0.0; fVar2 = fVar2 + 360.0) {
  }
  for (fVar3 = fVar2 - *(float *)(param_1 + 0x34); 180.0 < fVar3; fVar3 = fVar3 - 360.0) {
  }
  for (; fVar3 < -180.0; fVar3 = fVar3 + 360.0) {
  }
  if (*(float *)(param_1 + 0x4c) < DAT_8333a454) {
    fVar1 = *(float *)(param_1 + 0x50);
    if (fVar1 <= 0.0) {
      if (fVar1 < 0.0) {
        fVar4 = -(*(float *)(param_1 + 0x54) / DAT_8333b99c);
        if (fVar4 <= fVar1) goto LAB_82cf5a5c;
        goto LAB_82cf5a18;
      }
    }
    else {
      fVar4 = *(float *)(param_1 + 0x54) / DAT_8333b99c;
      if (fVar1 <= fVar4) {
LAB_82cf5a5c:
        *(undefined4 *)(param_1 + 0x50) = 0;
      }
      else {
LAB_82cf5a18:
        fVar1 = fVar1 - fVar4;
LAB_82cf5a1c:
        *(float *)(param_1 + 0x50) = fVar1;
      }
    }
  }
  else if (fVar3 != 0.0) {
    if (0.0 < fVar3) {
      if ((DAT_8333b99c == 0.0) || (*(int *)(param_1 + 0x60) == 1)) {
        fVar1 = *(float *)(param_1 + 0x54);
        goto LAB_82cf5a1c;
      }
      *(float *)(param_1 + 0x50) =
           *(float *)(param_1 + 0x54) / DAT_8333b99c + *(float *)(param_1 + 0x50);
    }
    else if (fVar3 < 0.0) {
      if ((DAT_8333b99c == 0.0) || (*(int *)(param_1 + 0x60) == 0)) {
        *(float *)(param_1 + 0x50) = -*(float *)(param_1 + 0x54);
      }
      else {
        *(float *)(param_1 + 0x50) =
             *(float *)(param_1 + 0x50) - *(float *)(param_1 + 0x54) / DAT_8333b99c;
      }
    }
  }
  fVar1 = *(float *)(param_1 + 0x50);
  *(undefined4 *)(param_1 + 100) = *(undefined4 *)(param_1 + 0x60);
  if (fVar1 == 0.0) {
    *(undefined4 *)(param_1 + 0x60) = 3;
  }
  else {
    if (fVar1 <= 0.0) {
      if (0.0 <= fVar1) goto LAB_82cf5a84;
      uVar6 = 0;
    }
    else {
      uVar6 = 1;
    }
    *(undefined4 *)(param_1 + 0x60) = uVar6;
  }
LAB_82cf5a84:
  if (*(int *)(param_1 + 100) == *(int *)(param_1 + 0x60)) {
    *(float *)(param_1 + 0x5c) = DAT_833c80f0 * DAT_8333a044 + *(float *)(param_1 + 0x5c);
  }
  else {
    *(undefined4 *)(param_1 + 0x5c) = 0;
  }
  if (((fVar5 == 0.0) || (*(int *)(param_1 + 0x60) == 3)) || (*(float *)(param_1 + 0x5c) <= fVar5))
  {
    if ((0.0 < fVar3) && (fVar3 < fVar1)) {
      *(float *)(param_1 + 0x34) = fVar2;
      *(undefined4 *)(param_1 + 0x60) = 3;
      *(undefined4 *)(param_1 + 0x50) = 0;
      goto LAB_82cf5b20;
    }
    if ((fVar3 < 0.0) && (fVar1 < fVar3)) {
      *(float *)(param_1 + 0x34) = fVar2;
      *(undefined4 *)(param_1 + 0x60) = 3;
      *(undefined4 *)(param_1 + 0x50) = 0;
      goto LAB_82cf5b20;
    }
  }
  *(float *)(param_1 + 0x34) = fVar1 + *(float *)(param_1 + 0x34);
LAB_82cf5b20:
  for (fVar2 = *(float *)(param_1 + 0x34); 360.0 < fVar2; fVar2 = fVar2 - 360.0) {
  }
  for (; fVar2 < 0.0; fVar2 = fVar2 + 360.0) {
  }
  *(float *)(param_1 + 0x34) = fVar2;
  return;
}

