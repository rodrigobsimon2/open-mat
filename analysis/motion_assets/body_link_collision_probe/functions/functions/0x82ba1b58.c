// rea decompile_all
// name: FUN_82ba1b58
// address: 0x82ba1b58
// body: available
// range: 0x82ba1b58-0x82ba1e83 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba1b58(undefined8 param_1,double param_2,double param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,ulonglong param_7,undefined8 param_8,
                 undefined8 param_9,undefined4 param_10,uint param_11)

{
  bool bVar1;
  int *piVar2;
  int iVar4;
  longlong lVar3;
  int iVar5;
  int iVar6;
  ulonglong uVar7;
  undefined4 uVar8;
  float *pfVar9;
  int iVar10;
  double dVar11;
  double extraout_f1;
  double dVar12;
  double dVar13;
  double dVar14;
  int in_stack_00000054;
  undefined4 local_80;
  float local_7c;
  float local_78 [30];
  
  FUN_82efc8f4();
  iVar4 = FUN_82efd1b8();
  dVar13 = extraout_f1;
  dVar12 = (double)func_0x82b9d120(iVar4,10);
  dVar14 = 0.0;
  if (dVar12 == 0.0) {
    param_3 = dVar14;
  }
  local_80 = 0;
  func_0x82b9cb50(&local_7c,iVar4,param_5,&local_80,0);
  func_0x8223a598(local_78,0xffffffff82135178);
  if (local_7c == local_78[0]) {
LAB_82ba1c0c:
    iVar10 = 0;
  }
  else {
    piVar2 = *(int **)(*(int *)(iVar4 + 0x6ee4) + 0x278);
    lVar3 = (**(code **)(*piVar2 + 0x18))(piVar2,local_7c,local_80);
    if ((int)lVar3 == 0) goto LAB_82ba1c0c;
    iVar10 = (int)(lVar3 + -1) - ((int)lVar3 + -2 + (uint)(lVar3 + -1 == 0));
  }
  if (param_2 < dVar14) {
    param_2 = (double)*(float *)(iVar4 + 0x5c9c);
  }
  iVar5 = 0;
  if (in_stack_00000054 != 0) {
    if (*(int *)((int)param_5 + 4) == 3) {
      iVar6 = func_0x82b9c7e8(iVar4,param_5);
      if (iVar6 == 0) goto LAB_82ba1cb0;
      if (*(int *)(iVar6 + 8) == 1) {
        uVar7 = (ulonglong)
                ((int)(*(uint *)(iVar6 + 0x48) << 0x14 | *(uint *)(iVar6 + 0x48) >> 0xc) >> 0x18);
      }
      else {
        if (*(int *)(iVar6 + 8) != 2) goto LAB_82ba1cb0;
        uVar7 = (ulonglong)*(char *)(iVar6 + 0x38);
      }
      bVar1 = (int)uVar7 < 0x22;
    }
    else {
      iVar5 = func_0x82b994e8();
      if (iVar5 == 0) goto LAB_82ba1cb0;
      uVar7 = (ulonglong)*(byte *)(iVar5 + 0x1d);
      bVar1 = uVar7 < 0x22;
    }
    if (bVar1) {
      param_7 = uVar7;
    }
  }
LAB_82ba1cb0:
  iVar6 = func_0x82ba1950(iVar4,param_5,param_7,iVar5,0);
  iVar5 = *(int *)(iVar4 + 0x5e1c);
  if (param_11 == 4) {
    param_11 = (uint)LZCOUNT(iVar10) >> 5;
  }
  FUN_82efcac0(iVar4 + 0x59d4,param_5,0x50);
  if (iVar10 == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = *(undefined4 *)(iVar4 + 0x6c64);
  }
  *(undefined4 *)(iVar4 + 0x5bdc) = uVar8;
  *(float *)(iVar4 + 0x5c1c) = (float)dVar13;
  *(undefined4 *)(iVar4 + 0x5f1c) = param_10;
  *(undefined4 *)(iVar4 + 0x5d9c) = 1;
  *(float *)(iVar4 + 0x5c1c) = (float)dVar13;
  *(float *)(iVar4 + 0x5c5c) = (float)param_3;
  *(undefined4 *)(iVar4 + 0x5ddc) = 0;
  *(undefined4 *)(iVar4 + 0x6038) = 0;
  *(undefined4 *)(iVar4 + 0x6040) = 0xffffffff;
  *(uint *)(iVar4 + 0x5d5c) = param_11;
  dVar13 = 0.30000001192092896;
  *(undefined4 *)(iVar4 + 0x5d1c) = 2;
  if ((param_2 <= dVar14) || (1.0 <= param_2)) {
    *(undefined4 *)(iVar4 + 0x5cdc) = 0x3e000000;
  }
  else {
    dVar11 = (double)(float)(1.0 - param_2);
    dVar12 = dVar13;
    if ((0.30000001192092896 <= dVar11) && (dVar12 = dVar11, 1.0 < dVar11)) {
      dVar12 = 1.0;
    }
    local_78[0] = (float)dVar14;
    pfVar9 = local_78;
    local_7c = (float)(dVar12 * 0.125);
    if (dVar14 <= (double)local_7c) {
      pfVar9 = &local_7c;
    }
    *(float *)(iVar4 + 0x5cdc) = *pfVar9;
  }
  dVar11 = 0.125;
  dVar12 = dVar14;
  if ((((dVar14 <= param_2) && (dVar12 = param_2, 1.0 < param_2)) &&
      (dVar12 = dVar14, dVar14 <= param_2)) && (dVar12 = param_2, 1.0 < param_2)) {
    dVar12 = 1.0;
  }
  func_0x82b9d1e0(dVar12,iVar4,10);
  iVar10 = iVar6;
  if (((DAT_8333a548 == -1) || (DAT_8333a548 == *(int *)(iVar4 + 0x664))) && (-1 < DAT_8333a54c)) {
    iVar10 = DAT_8333a54c;
  }
  *(int *)(iVar4 + 0x5e1c) = iVar10;
  *(float *)(iVar4 + 0x5edc) = (float)dVar13;
  *(int *)(iVar4 + 0x5e5c) = *(int *)(iVar4 + 0x6ec0) + iVar10 * 0x38;
  *(undefined4 *)(iVar4 + 0x5e9c) = 0;
  if (iVar6 != iVar5) {
    *(float *)(iVar4 + 0x5edc) = (float)dVar11;
    *(undefined4 *)(iVar4 + 0x5e9c) = 1;
  }
  iVar10 = *(int *)((int)param_5 + 0x48);
  iVar4 = *(int *)(iVar4 + 0x6f14);
  *(int *)(iVar4 + 0x16e0) = iVar10;
  *(uint *)(iVar4 + 0x16e4) = (uint)(iVar10 != 0);
  FUN_82efd204();
  return;
}

