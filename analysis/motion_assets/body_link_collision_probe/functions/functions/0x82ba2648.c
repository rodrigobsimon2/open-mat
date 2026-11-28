// rea decompile_all
// name: FUN_82ba2648
// address: 0x82ba2648
// body: available
// range: 0x82ba2648-0x82ba289b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba2648(undefined8 param_1,double param_2,double param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,ulonglong param_7,undefined8 param_8,
                 undefined8 param_9,undefined4 param_10)

{
  bool bVar1;
  int *piVar2;
  int iVar4;
  longlong lVar3;
  int iVar5;
  undefined4 uVar7;
  ulonglong uVar6;
  double extraout_f1;
  double dVar8;
  double dVar9;
  double dVar10;
  undefined4 local_70;
  int local_6c;
  int local_68 [26];
  
  FUN_82efc900();
  iVar4 = FUN_82efd1b8();
  dVar9 = extraout_f1;
  dVar8 = (double)func_0x82b9d120(iVar4,10);
  dVar10 = 0.0;
  if (dVar8 == 0.0) {
    param_3 = dVar10;
  }
  local_70 = 0;
  func_0x82b9cb50(&local_6c,iVar4,param_5,&local_70,0);
  func_0x8223a598(local_68,0xffffffff82135178);
  if ((local_6c == local_68[0]) ||
     (piVar2 = *(int **)(*(int *)(iVar4 + 0x6ee4) + 0x278),
     lVar3 = (**(code **)(*piVar2 + 0x18))(piVar2,local_6c,local_70), (int)lVar3 == 0)) {
    lVar3 = 0;
  }
  else {
    lVar3 = (lVar3 + -1) - (lVar3 + -2 + (ulonglong)(lVar3 + -1 == 0));
  }
  FUN_82efcac0(iVar4 + 0x59d4,param_5,0x50);
  if ((int)lVar3 == 0) {
    uVar7 = 0;
  }
  else {
    uVar7 = *(undefined4 *)(iVar4 + 0x6c64);
  }
  *(undefined4 *)(iVar4 + 0x5bdc) = uVar7;
  dVar8 = dVar10;
  if ((((dVar10 <= param_2) && (dVar8 = param_2, 1.0 < param_2)) &&
      (dVar8 = dVar10, dVar10 <= param_2)) && (dVar8 = param_2, 1.0 < param_2)) {
    dVar8 = 1.0;
  }
  func_0x82b9d1e0(dVar8,iVar4,10);
  *(float *)(iVar4 + 0x5c1c) = (float)dVar9;
  *(undefined4 *)(iVar4 + 0x5f1c) = param_10;
  *(undefined4 *)(iVar4 + 0x5d1c) = 2;
  *(uint *)(iVar4 + 0x5d5c) = -(uint)(lVar3 == 0) & 2;
  *(undefined4 *)(iVar4 + 0x5d9c) = 1;
  *(float *)(iVar4 + 0x5c1c) = (float)dVar9;
  *(float *)(iVar4 + 0x5c5c) = (float)param_3;
  *(undefined4 *)(iVar4 + 0x5ddc) = 0;
  if ((int)param_7 == -1) {
    if (*(int *)((int)param_5 + 4) == 3) {
      iVar5 = func_0x82b9c7e8(iVar4,param_5);
      if (iVar5 == 0) goto LAB_82ba282c;
      if (*(int *)(iVar5 + 8) == 1) {
        uVar6 = (ulonglong)
                ((int)(*(uint *)(iVar5 + 0x48) << 0x14 | *(uint *)(iVar5 + 0x48) >> 0xc) >> 0x18);
      }
      else {
        if (*(int *)(iVar5 + 8) != 2) goto LAB_82ba282c;
        uVar6 = (ulonglong)*(char *)(iVar5 + 0x38);
      }
      bVar1 = (int)uVar6 == 0xff;
    }
    else {
      iVar5 = func_0x82b994e8();
      if (iVar5 == 0) goto LAB_82ba282c;
      uVar6 = (ulonglong)*(byte *)(iVar5 + 0x1d);
      bVar1 = uVar6 == 0xff;
    }
    if ((!bVar1) && ((int)uVar6 != -1)) {
      param_7 = uVar6;
    }
  }
LAB_82ba282c:
  iVar5 = func_0x82ba1950(iVar4,param_5,param_7,0,0);
  if (((DAT_8333a548 == -1) || (DAT_8333a548 == *(int *)(iVar4 + 0x664))) && (-1 < DAT_8333a54c)) {
    iVar5 = DAT_8333a54c;
  }
  *(int *)(iVar4 + 0x5e1c) = iVar5;
  *(int *)(iVar4 + 0x5e5c) = *(int *)(iVar4 + 0x6ec0) + iVar5 * 0x38;
  *(undefined4 *)(iVar4 + 0x5e9c) = 0;
  FUN_82efd204();
  return;
}

