// rea decompile_all
// name: FUN_82ba2c00
// address: 0x82ba2c00
// body: available
// range: 0x82ba2c00-0x82ba2f73 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b665e2492bc3102890e22d4231c89e4f4126628f7f3fbb8439a143fc73e1a9a4
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_caller_probe/seeds.tsv (sha256 b07477f9797e3211e489b578c8ac17c81cf23af459cc4be88b107afdafe39485: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba2c00(undefined8 param_1,double param_2,double param_3,undefined8 param_4,
                 undefined8 param_5,ulonglong param_6,undefined8 param_7,ulonglong param_8,
                 undefined8 param_9,undefined8 param_10,undefined4 param_11)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  int iVar7;
  int iVar8;
  undefined8 uVar6;
  undefined4 uVar9;
  ulonglong uVar10;
  float *pfVar11;
  int iVar12;
  double dVar13;
  double extraout_f1;
  double dVar14;
  double dVar15;
  double dVar16;
  uint in_stack_00000054;
  undefined4 local_90;
  float local_8c;
  float local_88 [34];
  
  FUN_82efc8f0();
  lVar4 = FUN_82efd1b8();
  dVar15 = extraout_f1;
  dVar14 = (double)func_0x82b9d120(lVar4,param_6);
  dVar16 = 0.0;
  if (dVar14 == 0.0) {
    param_3 = dVar16;
  }
  local_90 = 0;
  func_0x82b9cb50(&local_8c,lVar4,param_5,&local_90,0);
  func_0x8223a598(local_88,0xffffffff82135178);
  iVar3 = (int)lVar4;
  if (local_8c == local_88[0]) {
LAB_82ba2cb4:
    iVar12 = 0;
  }
  else {
    piVar2 = *(int **)(*(int *)(iVar3 + 0x6ee4) + 0x278);
    lVar5 = (**(code **)(*piVar2 + 0x18))(piVar2,local_8c,local_90);
    if ((int)lVar5 == 0) goto LAB_82ba2cb4;
    iVar12 = (int)(lVar5 + -1) - ((int)lVar5 + -2 + (uint)(lVar5 + -1 == 0));
  }
  if (param_2 < dVar16) {
    param_2 = (double)*(float *)((int)((param_6 + 0x171d & 0xffffffff) << 2) + iVar3);
  }
  iVar7 = 0;
  if (*(int *)((int)param_5 + 4) == 3) {
    iVar8 = func_0x82b9c7e8(lVar4,param_5);
    if (iVar8 == 0) goto LAB_82ba2d54;
    if (*(int *)(iVar8 + 8) == 1) {
      uVar10 = (ulonglong)
               ((int)(*(uint *)(iVar8 + 0x48) << 0x14 | *(uint *)(iVar8 + 0x48) >> 0xc) >> 0x18);
    }
    else {
      if (*(int *)(iVar8 + 8) != 2) goto LAB_82ba2d54;
      uVar10 = (ulonglong)*(char *)(iVar8 + 0x38);
    }
    bVar1 = (int)uVar10 < 0x22;
  }
  else {
    iVar7 = func_0x82b994e8();
    if (iVar7 == 0) goto LAB_82ba2d54;
    uVar10 = (ulonglong)*(byte *)(iVar7 + 0x1d);
    bVar1 = uVar10 < 0x22;
  }
  if (bVar1) {
    param_8 = uVar10;
  }
LAB_82ba2d54:
  uVar6 = func_0x82ba1950(lVar4,param_5,param_8,iVar7,0);
  iVar7 = *(int *)((int)((param_6 + 0x177d & 0xffffffff) << 2) + iVar3);
  if (in_stack_00000054 == 4) {
    in_stack_00000054 = (uint)LZCOUNT(iVar12) >> 5;
  }
  FUN_82efcac0((param_6 + (param_6 & 0x3fffffff) * 4 & 0xfffffff) * 0x10 + lVar4 + 0x56b4,param_5,
               0x50);
  if (iVar12 == 0) {
    uVar9 = 0;
  }
  else {
    uVar9 = *(undefined4 *)(iVar3 + 0x6c64);
  }
  iVar12 = (int)((param_6 + 0x16fd & 0xffffffff) << 2);
  *(undefined4 *)((int)((param_6 + 0x16ed & 0xffffffff) << 2) + iVar3) = uVar9;
  *(float *)(iVar12 + iVar3) = (float)dVar15;
  *(undefined4 *)((int)((param_6 + 0x17bd & 0xffffffff) << 2) + iVar3) = param_11;
  *(undefined4 *)((int)((param_6 + 0x175d & 0xffffffff) << 2) + iVar3) = 1;
  *(float *)(iVar12 + iVar3) = (float)dVar15;
  *(float *)((int)((param_6 + 0x170d & 0xffffffff) << 2) + iVar3) = (float)param_3;
  *(undefined4 *)((int)((param_6 + 0x176d & 0xffffffff) << 2) + iVar3) = 0;
  *(undefined4 *)(iVar3 + 0x6038) = 0;
  *(undefined4 *)(iVar3 + 0x6040) = 0xffffffff;
  *(uint *)((int)((param_6 + 0x174d & 0xffffffff) << 2) + iVar3) = in_stack_00000054;
  dVar15 = 0.30000001192092896;
  *(undefined4 *)((int)((param_6 + 0x173d & 0xffffffff) << 2) + iVar3) = 2;
  if ((param_2 <= dVar16) || (1.0 <= param_2)) {
    *(undefined4 *)((int)((param_6 + 0x172d & 0xffffffff) << 2) + iVar3) = 0x3e000000;
  }
  else {
    dVar13 = (double)(float)(1.0 - param_2);
    dVar14 = dVar15;
    if ((0.30000001192092896 <= dVar13) && (dVar14 = dVar13, 1.0 < dVar13)) {
      dVar14 = 1.0;
    }
    local_88[0] = (float)dVar16;
    pfVar11 = local_88;
    local_8c = (float)(dVar14 * 0.125);
    if (dVar16 <= (double)local_8c) {
      pfVar11 = &local_8c;
    }
    *(float *)((int)((param_6 + 0x172d & 0xffffffff) << 2) + iVar3) = *pfVar11;
  }
  dVar13 = 0.125;
  dVar14 = dVar16;
  if ((((dVar16 <= param_2) && (dVar14 = param_2, 1.0 < param_2)) &&
      (dVar14 = dVar16, dVar16 <= param_2)) && (dVar14 = param_2, 1.0 < param_2)) {
    dVar14 = 1.0;
  }
  func_0x82b9d1e0(dVar14,lVar4,param_6);
  func_0x82b98c68(lVar4,param_6,uVar6);
  iVar12 = (int)((param_6 + 0x17ad & 0xffffffff) << 2);
  iVar8 = (int)((param_6 + 0x179d & 0xffffffff) << 2);
  *(float *)(iVar12 + iVar3) = (float)dVar15;
  *(undefined4 *)(iVar8 + iVar3) = 0;
  if ((int)uVar6 != iVar7) {
    *(float *)(iVar12 + iVar3) = (float)dVar13;
    *(undefined4 *)(iVar8 + iVar3) = 1;
  }
  iVar12 = *(int *)((int)param_5 + 0x48);
  iVar3 = *(int *)((int)((param_6 + 0x1bbb & 0xffffffff) << 2) + iVar3);
  *(int *)(iVar3 + 0x16e0) = iVar12;
  *(uint *)(iVar3 + 0x16e4) = (uint)(iVar12 != 0);
  FUN_82efd204();
  return;
}

