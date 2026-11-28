// rea decompile_all
// name: FUN_82ba2348
// address: 0x82ba2348
// body: available
// range: 0x82ba2348-0x82ba250b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba2348(undefined8 param_1,undefined8 param_2,int param_3)

{
  int *piVar1;
  int iVar3;
  char cVar4;
  longlong lVar2;
  undefined4 uVar5;
  int iVar6;
  double dVar7;
  double extraout_f1;
  double dVar8;
  double dVar9;
  undefined4 local_50;
  int local_4c;
  int local_48 [18];
  
  iVar3 = FUN_82efc904();
  dVar9 = extraout_f1;
  cVar4 = func_0x82904660(param_2);
  if (cVar4 == '\0') {
    FUN_82efcac0(iVar3 + 0x56b4,param_2,0x50);
    *(undefined4 *)(iVar3 + 0x5bb4) = 0;
    func_0x82b9d1e0(0,iVar3,0);
    *(int *)(iVar3 + 0x5df4) = param_3;
    *(int *)(iVar3 + 0x5e34) = *(int *)(iVar3 + 0x6ec0) + param_3 * 0x38;
    iVar3 = *(int *)(iVar3 + 0x6eec);
    *(undefined4 *)(iVar3 + 0x16e0) = 0;
    *(undefined4 *)(iVar3 + 0x16e4) = 0;
    return;
  }
  local_50 = 0;
  func_0x82b9cb50(&local_4c,iVar3,param_2,&local_50,0);
  func_0x8223a598(local_48,0xffffffff82135178);
  if (local_4c != local_48[0]) {
    piVar1 = *(int **)(*(int *)(iVar3 + 0x6ee4) + 0x278);
    lVar2 = (**(code **)(*piVar1 + 0x18))(piVar1,local_4c,local_50);
    if ((int)lVar2 != 0) {
      iVar6 = (int)(lVar2 + -1) - ((int)lVar2 + -2 + (uint)(lVar2 + -1 == 0));
      goto LAB_82ba23f4;
    }
  }
  iVar6 = 0;
LAB_82ba23f4:
  FUN_82efcac0(iVar3 + 0x56b4,param_2,0x50);
  if (iVar6 == 0) {
    uVar5 = 0;
  }
  else {
    uVar5 = *(undefined4 *)(iVar3 + 0x6c64);
  }
  *(undefined4 *)(iVar3 + 0x5bb4) = uVar5;
  *(undefined4 *)(iVar3 + 0x5cf4) = 1;
  *(undefined4 *)(iVar3 + 0x5d34) = 0;
  dVar7 = 0.0;
  *(undefined4 *)(iVar3 + 0x5db4) = 0;
  dVar8 = dVar7;
  if ((0.0 <= dVar9) &&
     ((1.0 < dVar9 ||
      ((((0.0 <= dVar9 && (dVar8 = dVar9, 1.0 < dVar9)) && (dVar8 = dVar7, 0.0 <= dVar9)) &&
       (dVar8 = dVar9, 1.0 < dVar9)))))) {
    dVar8 = 1.0;
  }
  func_0x82b9d1e0(dVar8,iVar3,0);
  *(int *)(iVar3 + 0x5df4) = param_3;
  *(int *)(iVar3 + 0x5e34) = *(int *)(iVar3 + 0x6ec0) + param_3 * 0x38;
  iVar3 = *(int *)(iVar3 + 0x6eec);
  *(undefined4 *)(iVar3 + 0x16e0) = 1;
  *(undefined4 *)(iVar3 + 0x16e4) = 1;
  return;
}

