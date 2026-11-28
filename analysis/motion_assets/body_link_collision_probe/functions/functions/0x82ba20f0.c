// rea decompile_all
// name: FUN_82ba20f0
// address: 0x82ba20f0
// body: available
// range: 0x82ba20f0-0x82ba2347 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba20f0(undefined8 param_1,double param_2,double param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
                 undefined8 param_9,undefined4 param_10,uint param_11)

{
  int *piVar1;
  int iVar3;
  char cVar5;
  longlong lVar2;
  int iVar4;
  int iVar6;
  double extraout_f1;
  double dVar7;
  double dVar8;
  double dVar9;
  undefined4 in_stack_00000054;
  undefined4 local_70;
  int local_6c;
  int local_68 [26];
  
  FUN_82efc8fc();
  iVar3 = FUN_82efd1b8();
  dVar8 = extraout_f1;
  cVar5 = func_0x82904660(param_5);
  if (cVar5 == '\0') {
    FUN_82efcac0(iVar3 + 0x5934,param_5,0x50);
    *(undefined4 *)(iVar3 + 0x5bd4) = param_10;
    func_0x82b9d1e0(0,iVar3,8);
    iVar3 = *(int *)(iVar3 + 0x6f0c);
    *(undefined4 *)(iVar3 + 0x16e0) = 0;
    *(undefined4 *)(iVar3 + 0x16e4) = 0;
    FUN_82efd204();
    return;
  }
  dVar7 = (double)func_0x82b9d120(iVar3,8);
  dVar9 = 0.0;
  if (dVar7 == 0.0) {
    param_3 = dVar9;
  }
  local_70 = 0;
  func_0x82b9cb50(&local_6c,iVar3,param_5,&local_70,0);
  func_0x8223a598(local_68,0xffffffff82135178);
  if (local_6c != local_68[0]) {
    piVar1 = *(int **)(*(int *)(iVar3 + 0x6ee4) + 0x278);
    lVar2 = (**(code **)(*piVar1 + 0x18))(piVar1,local_6c,local_70);
    if ((int)lVar2 != 0) {
      iVar6 = (int)(lVar2 + -1) - ((int)lVar2 + -2 + (uint)(lVar2 + -1 == 0));
      goto LAB_82ba21d0;
    }
  }
  iVar6 = 0;
LAB_82ba21d0:
  iVar4 = func_0x82ba1950(iVar3,param_5,param_7,0,0);
  if (param_11 == 4) {
    param_11 = (uint)LZCOUNT(iVar6) >> 5;
  }
  FUN_82efcac0(iVar3 + 0x5934,param_5,0x50);
  if (iVar6 != 0) {
    param_10 = *(undefined4 *)(iVar3 + 0x6c64);
  }
  *(undefined4 *)(iVar3 + 0x5bd4) = param_10;
  *(undefined4 *)(iVar3 + 0x5f14) = 0;
  *(float *)(iVar3 + 0x5c14) = (float)dVar8;
  *(float *)(iVar3 + 0x5c54) = (float)param_3;
  *(undefined4 *)(iVar3 + 0x5d94) = 1;
  *(undefined4 *)(iVar3 + 0x5dd4) = 0;
  *(undefined4 *)(iVar3 + 0x5e94) = 0;
  *(uint *)(iVar3 + 0x5d54) = param_11;
  *(undefined4 *)(iVar3 + 0x5d14) = in_stack_00000054;
  *(undefined4 *)(iVar3 + 0x5cd4) = 0x3e000000;
  dVar8 = dVar9;
  if ((((dVar9 <= param_2) && (dVar8 = param_2, 1.0 < param_2)) && (dVar8 = dVar9, dVar9 <= param_2)
      ) && (dVar8 = param_2, 1.0 < param_2)) {
    dVar8 = 1.0;
  }
  func_0x82b9d1e0(dVar8,iVar3,8);
  if (((DAT_8333a548 == -1) || (DAT_8333a548 == *(int *)(iVar3 + 0x664))) && (-1 < DAT_8333a558)) {
    iVar4 = DAT_8333a558;
  }
  *(int *)(iVar3 + 0x5e14) = iVar4;
  *(int *)(iVar3 + 0x5e54) = *(int *)(iVar3 + 0x6ec0) + iVar4 * 0x38;
  iVar3 = *(int *)(iVar3 + 0x6f0c);
  *(undefined4 *)(iVar3 + 0x16e0) = 1;
  *(undefined4 *)(iVar3 + 0x16e4) = 1;
  FUN_82efd204();
  return;
}

