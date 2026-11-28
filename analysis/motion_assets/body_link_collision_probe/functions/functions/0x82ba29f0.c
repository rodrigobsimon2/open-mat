// rea decompile_all
// name: FUN_82ba29f0
// address: 0x82ba29f0
// body: available
// range: 0x82ba29f0-0x82ba2bff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba29f0(undefined8 param_1,double param_2,double param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,uint param_7,undefined8 param_8,
                 undefined8 param_9,undefined4 param_10)

{
  int *piVar1;
  int iVar3;
  longlong lVar2;
  int iVar4;
  undefined4 uVar5;
  double extraout_f1;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  undefined4 local_80;
  int local_7c;
  int local_78 [30];
  
  FUN_82efc8fc();
  iVar3 = FUN_82efd1b4();
  dVar7 = extraout_f1;
  func_0x82b9d120(iVar3,7);
  dVar6 = (double)func_0x82b9d120(iVar3,7);
  dVar9 = 0.0;
  if (dVar6 == 0.0) {
    param_3 = dVar9;
  }
  local_80 = 0;
  func_0x82b9cb50(&local_7c,iVar3,param_5,&local_80,0);
  func_0x8223a598(local_78,0xffffffff82135178);
  if (local_7c != local_78[0]) {
    piVar1 = *(int **)(*(int *)(iVar3 + 0x6ee4) + 0x278);
    lVar2 = (**(code **)(*piVar1 + 0x18))(piVar1,local_7c,local_80);
    if ((int)lVar2 != 0) {
      iVar4 = (int)(lVar2 + -1) - ((int)lVar2 + -2 + (uint)(lVar2 + -1 == 0));
      goto LAB_82ba2ac0;
    }
  }
  iVar4 = 0;
LAB_82ba2ac0:
  FUN_82efcac0(iVar3 + 0x58e4,param_5,0x50);
  if (iVar4 == 0) {
    uVar5 = 0;
  }
  else {
    uVar5 = *(undefined4 *)(iVar3 + 0x6c64);
  }
  *(undefined4 *)(iVar3 + 0x5bd0) = uVar5;
  dVar8 = 1.0;
  dVar6 = dVar9;
  if ((((dVar9 <= param_2) && (dVar6 = param_2, 1.0 < param_2)) && (dVar6 = dVar9, dVar9 <= param_2)
      ) && (dVar6 = param_2, 1.0 < param_2)) {
    dVar6 = dVar8;
  }
  func_0x82b9d1e0(dVar6,iVar3,7);
  *(float *)(iVar3 + 0x5c10) = (float)dVar7;
  *(undefined4 *)(iVar3 + 0x5f10) = param_10;
  *(undefined4 *)(iVar3 + 0x5f10) = 0;
  *(float *)(iVar3 + 0x5c10) = (float)dVar9;
  *(float *)(iVar3 + 0x5c50) = (float)param_3;
  *(undefined4 *)(iVar3 + 0x5d90) = 1;
  *(undefined4 *)(iVar3 + 0x5dd0) = 0;
  *(undefined4 *)(iVar3 + 0x5e90) = 0;
  *(uint *)(iVar3 + 0x5d50) = (uint)(iVar4 == 0);
  *(undefined4 *)(iVar3 + 0x5d10) = 2;
  *(undefined4 *)(iVar3 + 0x5cd0) = 0x3e000000;
  dVar7 = dVar9;
  if (((dVar9 <= param_2) && (dVar7 = param_2, dVar8 < param_2)) &&
     ((dVar7 = dVar9, dVar9 <= param_2 && (dVar7 = param_2, dVar8 < param_2)))) {
    dVar7 = dVar8;
  }
  func_0x82b9d1e0(dVar7,iVar3,7);
  iVar4 = func_0x82b994e8(iVar3,param_5);
  if ((iVar4 != 0) && (*(byte *)(iVar4 + 0x1d) != 0xff)) {
    param_7 = (uint)*(byte *)(iVar4 + 0x1d);
  }
  *(uint *)(iVar3 + 0x5e10) = param_7;
  *(uint *)(iVar3 + 0x5e50) = *(int *)(iVar3 + 0x6ec0) + param_7 * 0x38;
  iVar3 = *(int *)(iVar3 + 0x6f08);
  *(undefined4 *)(iVar3 + 0x16e0) = 1;
  *(undefined4 *)(iVar3 + 0x16e4) = 1;
  FUN_82efd200();
  return;
}

