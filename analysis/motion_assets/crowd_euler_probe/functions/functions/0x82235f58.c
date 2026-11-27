// rea decompile_all
// name: entry
// address: 0x82235f58
// body: available
// range: 0x82235f58-0x82236303 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e0766b74018be884be6fa964589d1972ba4b80e8c04998eab7e1e13d0a1d59be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_euler_probe/seeds.tsv (sha256 428cb8982de7e43f7edf527594c5804e97c5b5c5276f58162aac61e8c70e1767: 1 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 0 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  ulonglong uVar8;
  
  uVar8 = (ulonglong)(*param_1 * 10430.378);
  if (*param_1 < 0.0) {
    uVar8 = (uVar8 & 0xffff) - 1;
  }
  else {
    uVar8 = uVar8 & 0xffff;
  }
  uVar8 = uVar8 & 0xffff;
  if (uVar8 < 0x8000) {
    if (uVar8 < 0x4000) {
      fVar1 = *(float *)((int)(uVar8 << 2) + -0x7cc311b0);
    }
    else {
      fVar1 = *(float *)(-0x7cc111b4 - (int)(uVar8 << 2));
    }
  }
  else {
    if (uVar8 < 0xc000) {
      fVar1 = *(float *)((int)((uVar8 - 0x8000 & 0xffffffff) << 2) + -0x7cc311b0);
    }
    else {
      fVar1 = *(float *)(-0x7cbf11b4 - (int)(uVar8 << 2));
    }
    fVar1 = -fVar1;
  }
  uVar8 = uVar8 + 0x4000 & 0xffff;
  if (uVar8 < 0x8000) {
    iVar7 = (int)(uVar8 << 2);
    if (uVar8 < 0x4000) {
      fVar2 = *(float *)(iVar7 + -0x7cc311b0);
    }
    else {
      fVar2 = *(float *)(-0x7cc111b4 - iVar7);
    }
  }
  else {
    if (uVar8 < 0xc000) {
      fVar2 = *(float *)((int)((uVar8 - 0x8000 & 0xffffffff) << 2) + -0x7cc311b0);
    }
    else {
      fVar2 = *(float *)(-0x7cbf11b4 - (int)(uVar8 << 2));
    }
    fVar2 = -fVar2;
  }
  uVar8 = (ulonglong)(param_1[1] * 10430.378);
  if (param_1[1] < 0.0) {
    uVar8 = (uVar8 & 0xffff) - 1;
  }
  else {
    uVar8 = uVar8 & 0xffff;
  }
  uVar8 = uVar8 & 0xffff;
  if (uVar8 < 0x8000) {
    if (uVar8 < 0x4000) {
      fVar3 = *(float *)((int)(uVar8 << 2) + -0x7cc311b0);
    }
    else {
      fVar3 = *(float *)(-0x7cc111b4 - (int)(uVar8 << 2));
    }
  }
  else {
    if (uVar8 < 0xc000) {
      fVar3 = *(float *)((int)((uVar8 - 0x8000 & 0xffffffff) << 2) + -0x7cc311b0);
    }
    else {
      fVar3 = *(float *)(-0x7cbf11b4 - (int)(uVar8 << 2));
    }
    fVar3 = -fVar3;
  }
  uVar8 = uVar8 + 0x4000 & 0xffff;
  if (uVar8 < 0x8000) {
    iVar7 = (int)(uVar8 << 2);
    if (uVar8 < 0x4000) {
      fVar4 = *(float *)(iVar7 + -0x7cc311b0);
    }
    else {
      fVar4 = *(float *)(-0x7cc111b4 - iVar7);
    }
  }
  else {
    if (uVar8 < 0xc000) {
      fVar4 = *(float *)((int)((uVar8 - 0x8000 & 0xffffffff) << 2) + -0x7cc311b0);
    }
    else {
      fVar4 = *(float *)(-0x7cbf11b4 - (int)(uVar8 << 2));
    }
    fVar4 = -fVar4;
  }
  uVar8 = (ulonglong)(param_1[2] * 10430.378);
  if (param_1[2] < 0.0) {
    uVar8 = (uVar8 & 0xffff) - 1;
  }
  else {
    uVar8 = uVar8 & 0xffff;
  }
  uVar8 = uVar8 & 0xffff;
  if (uVar8 < 0x8000) {
    if (uVar8 < 0x4000) {
      fVar5 = *(float *)((int)(uVar8 << 2) + -0x7cc311b0);
    }
    else {
      fVar5 = *(float *)(-0x7cc111b4 - (int)(uVar8 << 2));
    }
  }
  else {
    if (uVar8 < 0xc000) {
      fVar5 = *(float *)((int)((uVar8 - 0x8000 & 0xffffffff) << 2) + -0x7cc311b0);
    }
    else {
      fVar5 = *(float *)(-0x7cbf11b4 - (int)(uVar8 << 2));
    }
    fVar5 = -fVar5;
  }
  uVar8 = uVar8 + 0x4000 & 0xffff;
  if (uVar8 < 0x8000) {
    iVar7 = (int)(uVar8 << 2);
    if (uVar8 < 0x4000) {
      fVar6 = *(float *)(iVar7 + -0x7cc311b0);
    }
    else {
      fVar6 = *(float *)(-0x7cc111b4 - iVar7);
    }
  }
  else {
    if (uVar8 < 0xc000) {
      fVar6 = *(float *)((int)((uVar8 - 0x8000 & 0xffffffff) << 2) + -0x7cc311b0);
    }
    else {
      fVar6 = *(float *)(-0x7cbf11b4 - (int)(uVar8 << 2));
    }
    fVar6 = -fVar6;
  }
  param_3[3] = 0.0;
  param_3[1] = fVar5 * fVar4;
  param_3[7] = 0.0;
  param_3[0xb] = 0.0;
  param_3[2] = -fVar3;
  *param_3 = fVar6 * fVar4;
  param_3[6] = fVar4 * fVar1;
  param_3[10] = fVar4 * fVar2;
  param_3[4] = fVar6 * fVar3 * fVar1 - fVar5 * fVar2;
  param_3[8] = fVar6 * fVar3 * fVar2 + fVar5 * fVar1;
  param_3[9] = fVar5 * fVar3 * fVar2 - fVar6 * fVar1;
  param_3[5] = fVar6 * fVar2 + fVar5 * fVar3 * fVar1;
  param_3[0xc] = *param_2;
  param_3[0xd] = param_2[1];
  param_3[0xe] = param_2[2];
  param_3[0xf] = 1.0;
  return;
}

