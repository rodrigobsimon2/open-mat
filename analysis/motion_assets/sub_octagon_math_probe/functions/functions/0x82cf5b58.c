// rea decompile_all
// name: FUN_82cf5b58
// address: 0x82cf5b58
// body: available
// range: 0x82cf5b58-0x82cf5d4b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7525d0bfcebf58f46aaa85865c852f9b14a4ad94f245d355c3ab6a18b73a672b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_octagon_math_probe/seeds.tsv (sha256 3247db60c20dee5c1f49b8edb8d7b6a98416c8cbb33a8bb76367bea5fde590b1: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf5b58(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  float fVar1;
  byte bVar2;
  int iVar4;
  undefined8 uVar3;
  int iVar5;
  float *pfVar6;
  float *pfVar7;
  double extraout_f1;
  double dVar8;
  undefined8 extraout_f1_00;
  undefined8 extraout_f1_01;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  float local_80 [2];
  ulonglong local_78 [15];
  
  FUN_82efc908();
  iVar4 = FUN_82efd1a8();
  fVar1 = (float)((double)*(float *)(iVar4 + 4) - extraout_f1);
  *(float *)(iVar4 + 4) = fVar1;
  dVar15 = 0.0;
  *(float *)(iVar4 + 0x70) = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar4 + 0x70);
  if (fVar1 <= *(float *)(iVar4 + 8)) {
    *(float *)(iVar4 + 4) = *(float *)(iVar4 + 8);
    fVar1 = -(DAT_833c80f0 * DAT_8333a044 - *(float *)(iVar4 + 0x74));
    *(float *)(iVar4 + 0x74) = fVar1;
    if (fVar1 < 0.0) {
      *(undefined4 *)(iVar4 + 0x74) = 0;
    }
  }
  iVar5 = (int)param_4;
  dVar14 = dVar15;
  if (0.0 < *(float *)(iVar5 + 0xf1c)) {
    dVar14 = (double)(*(float *)(iVar5 + 0xf20) / *(float *)(iVar5 + 0xf1c));
  }
  bVar2 = *(byte *)(iVar5 + 0xdc4);
  dVar13 = (double)DAT_8333b7ec;
  uVar3 = func_0x82b9a478(param_4,0);
  dVar8 = (double)func_0x82cf35d8(iVar4,*(undefined4 *)(iVar5 + 0x5638),uVar3);
  dVar11 = (double)(float)((double)DAT_8333b7f0 * dVar14);
  dVar12 = (double)*(float *)(iVar4 + 0x24);
  dVar10 = (double)((float)bVar2 * DAT_8333b7f4);
  dVar14 = dVar15;
  dVar16 = dVar15;
  local_78[0] = (ulonglong)bVar2;
  iVar5 = func_0x82c8be68(param_4);
  uVar3 = extraout_f1_00;
  if (*(int *)(iVar5 + 0x98) != 0) {
    dVar14 = (double)DAT_8333b7f8;
    iVar5 = func_0x82c8be68(param_4);
    dVar15 = (double)(*(float *)(iVar5 + 0xa0) * DAT_8333b7fc);
    uVar3 = extraout_f1_01;
  }
  pfVar6 = local_80;
  fVar1 = *(float *)(iVar4 + 4) - DAT_8333b978;
  local_78[0] = CONCAT44(fVar1,local_78[0]._4_4_);
  local_80[0] = (float)dVar16;
  if (dVar16 <= (double)fVar1) {
    pfVar6 = (float *)local_78;
  }
  local_80[0] = DAT_8333b97c - DAT_8333b978;
  pfVar7 = (float *)local_78;
  local_78[0] = CONCAT44((float)dVar16,local_78[0]._4_4_);
  if (dVar16 <= (double)(DAT_8333b97c - DAT_8333b978)) {
    pfVar7 = local_80;
  }
  dVar9 = dVar16;
  if (dVar16 < (double)*pfVar7) {
    dVar9 = (double)(float)((double)*pfVar6 / (double)*pfVar7);
  }
  local_78[0] = CONCAT44((float)dVar16,local_78[0]._4_4_);
  fVar1 = (float)((double)(float)((double)(float)((double)(float)((double)(float)((double)(float)((
                                                  double)(float)((double)(float)((double)(float)((
                                                  double)DAT_8333b800 - (double)DAT_8333b804) *
                                                  dVar9 + (double)DAT_8333b804) + dVar15) + dVar14)
                                                  + dVar10) + dVar11) + dVar12) + dVar8) + dVar13);
  dVar15 = (double)fVar1;
  *(float *)(iVar4 + 0x20) = fVar1;
  if (dVar16 <= dVar15) {
    *(undefined4 *)(iVar4 + 0x20) = *(undefined4 *)(iVar4 + 0x20);
    FUN_82efd1f4(uVar3,param_2,dVar15);
  }
  else {
    *(float *)(iVar4 + 0x20) = (float)dVar16;
    FUN_82efd1f4(uVar3,param_2,dVar15);
  }
  return;
}

