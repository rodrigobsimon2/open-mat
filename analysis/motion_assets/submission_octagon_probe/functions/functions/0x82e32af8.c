// rea decompile_all
// name: FUN_82e32af8
// address: 0x82e32af8
// body: available
// range: 0x82e32af8-0x82e330f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa8a32a9fc50091bd66ac2f4487f92f104820d3b5b1fd9ed4aba0f3b1f18e3b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_octagon_probe/seeds.tsv (sha256 6de7f5b0ea2f9c11c5e4042694f7949d48f2e92d561597adb0313b3501aec78e: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e32af8(undefined8 param_1,undefined8 param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar5;
  undefined8 uVar2;
  int iVar6;
  undefined8 uVar3;
  undefined4 uVar7;
  char cVar11;
  int iVar8;
  longlong lVar4;
  int iVar9;
  int *piVar10;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  ulonglong local_c0;
  undefined4 local_b8;
  undefined1 auStack_b0 [176];
  
  FUN_82efc900();
  puVar5 = (undefined4 *)FUN_82efd1b4();
  puVar5[2] = 0;
  *puVar5 = 0xffffffff;
  dVar16 = 0.0;
  puVar5[4] = 0;
  puVar5[1] = 2;
  puVar5[7] = 0;
  puVar5[3] = 0xffffffff;
  puVar5[5] = 0;
  puVar5[6] = 0;
  puVar5[8] = 8;
  puVar5[9] = 1;
  puVar5[10] = 0;
  puVar5[0xb] = 0xffffffff;
  puVar5[0xc] = 0;
  puVar5[0xd] = 0;
  puVar5[0xe] = 0;
  puVar5[0xf] = 0xffffffff;
  puVar5[0x10] = 0xffffffff;
  puVar5[0x11] = 0xffffffff;
  puVar5[0x12] = 0;
  puVar5[0x13] = 0;
  iVar9 = (int)param_2;
  uVar2 = func_0x82ea1808(*(undefined4 *)(iVar9 + 4));
  if ((((DAT_83574a08 == 0) ||
       ((((*(int *)(DAT_83574a08 + 0x3a50) == -1 && (*(int *)(DAT_83574a08 + 0x3a48) == 0)) &&
         (iVar6 = func_0x82b44780(), iVar6 == 0)) &&
        ((*(int *)(DAT_83574a08 + 0x3d10) == -1 && (iVar6 = func_0x82b446c0(), iVar6 == 0)))))) &&
      (*(int *)(*(int *)(iVar9 + 4) + 0x39ec) == 0)) &&
     (((double)*(float *)(*(int *)(iVar9 + 4) + 0x39f0) <= dVar16 &&
      (iVar6 = func_0x82cf3450(uVar2), iVar6 != 0)))) {
    iVar6 = func_0x82cf3490(uVar2);
    if (iVar6 != 0) {
      uVar3 = func_0x82d855c8(*(undefined4 *)(*(int *)(iVar9 + 4) + 0x552c),0);
      func_0x82b7fe00(auStack_b0,puVar5,uVar3);
      uVar7 = (**(code **)(**(int **)(iVar9 + 4) + 0x180))();
      puVar5[6] = uVar7;
      func_0x82cf88c8(uVar2,2,0);
      puVar1 = *(undefined4 **)(*(int *)(iVar9 + 4) + 0x6ea8);
      func_0x82b7fe80(puVar1);
      uVar7 = (**(code **)(**(int **)(iVar9 + 4) + 0xbc))();
      *puVar1 = uVar7;
      puVar1[1] = *(undefined4 *)(*(int *)(iVar9 + 4) + 0x664);
      puVar1[0x1d] = 1;
      iVar6 = func_0x82c8be68(*(undefined4 *)(iVar9 + 4));
      if (*(int *)(iVar6 + 0x13c) == 0) {
        uVar7 = 5;
        if (*(int *)(iVar6 + 0x9c) == 0) {
          uVar7 = 3;
        }
      }
      else {
        uVar7 = 4;
      }
      local_b8 = 0;
      *(undefined4 *)(*(int *)(iVar9 + 4) + 0x6ea4) = uVar7;
      piVar10 = *(int **)(iVar9 + 4);
      local_c0 = ZEXT48(piVar10);
      (**(code **)(*piVar10 + 0xc0))(piVar10,8,&local_c0);
      FUN_82efd200(puVar5);
      return;
    }
    iVar6 = func_0x82c8be68(*(undefined4 *)(iVar9 + 4));
    if (*(int *)(iVar6 + 0x130) != 0) {
      (**(code **)(**(int **)(iVar9 + 4) + 0xbc))();
    }
    uVar3 = func_0x82ec55c0(param_2);
    iVar6 = func_0x82e32158(param_2,uVar3);
    if (iVar6 != 0) {
      uVar7 = *(undefined4 *)(*(int *)(iVar9 + 4) + 0x552c);
      uVar3 = func_0x82ec55c0(param_2);
      uVar3 = func_0x82d86578(auStack_b0,uVar7,uVar3,0xffffffff82157880);
      FUN_82efcac0(puVar5,uVar3,0x50);
      cVar11 = func_0x82904660(puVar5);
      if (cVar11 != '\0') {
        func_0x82cf88c8(uVar2,4,puVar5);
        cVar11 = func_0x82ee8980(DAT_83574a00);
        if (((((cVar11 == '\x03') && (*(int *)(DAT_83574a08 + 0x3e1c) == 0)) &&
             (*(int *)(*(int *)(iVar9 + 4) + 0x674) < 0)) &&
            (((iVar6 = func_0x82ec55c0(param_2), -1 < *(int *)(iVar6 + 0x674) && (DAT_83574a68 != 0)
              ) && ((iVar6 = *(int *)(*(int *)(iVar9 + 4) + 0x664), -1 < iVar6 &&
                    ((iVar6 < 2 && (iVar6 = *(int *)((iVar6 + 1) * 4 + DAT_83574a68), iVar6 != 0))))
                   )))) &&
           ((iVar6 = *(int *)(iVar6 + 0x3bf8), 1 < iVar6 &&
            (((iVar6 < 5 && (iVar6 = func_0x82eda3e8(0xffffffff83574900), iVar6 == 0)) &&
             (DAT_83574964 == 0)))))) {
          iVar6 = func_0x82ec55c0(param_2);
          iVar6 = *(int *)(iVar6 + 0x664);
          iVar8 = func_0x82b43f60(DAT_83574a08);
          if (iVar8 == iVar6) {
            uVar3 = func_0x82337a08();
            func_0x82337a08();
            func_0x82337ea8(uVar3,0x19);
          }
        }
        uVar3 = func_0x82ec55c0(param_2);
        iVar6 = func_0x82b9c8a8(uVar3,puVar5);
        if ((iVar6 != 0) && ((*(uint *)(iVar6 + 0x3c) & 0xfc000000) == 0x10000000)) {
          lVar4 = func_0x82b33760();
          func_0x82cce168(lVar4 + 0x80,0xd,*(uint *)(iVar6 + 0x3c) >> 0xe & 0x3f);
        }
      }
    }
    cVar11 = func_0x82b6f5d8(puVar5);
    if (cVar11 != '\0') {
      uVar7 = *(undefined4 *)(*(int *)(iVar9 + 4) + 0x552c);
      uVar3 = func_0x82ec55c0(param_2);
      uVar3 = func_0x82d86578(auStack_b0,uVar7,uVar3,0xffffffff8215787c);
      FUN_82efcac0(puVar5,uVar3,0x50);
      func_0x82cf88c8(uVar2,3,puVar5);
      lVar4 = func_0x82b33760();
      func_0x82cce168(lVar4 + 0x80,0xd,0);
    }
    cVar11 = func_0x82904660(puVar5);
    if (cVar11 != '\0') {
      iVar9 = func_0x82ec55c0(param_2);
      puVar5[3] = *(undefined4 *)(iVar9 + 0x664);
      uVar2 = func_0x82ec55c0(param_2);
      iVar9 = func_0x82b9c8a8(uVar2,puVar5);
      if (iVar9 != 0) {
        dVar12 = (double)func_0x82ef2470();
        func_0x82ec55c0(param_2);
        dVar13 = (double)func_0x82c73618();
        local_c0 = (ulonglong)*(ushort *)(iVar9 + 0x28) & 0x7f;
        dVar15 = 0.009999999776482582;
        dVar14 = (double)(float)((double)local_c0 * 0.009999999776482582);
        func_0x82ec55c0(param_2);
        func_0x82c79db8(-(double)(float)(dVar13 * dVar12),dVar14);
        dVar12 = (double)func_0x82ef2378(iVar9);
        if (dVar12 <= dVar16) {
          dVar16 = (double)func_0x82ef2560(iVar9);
          piVar10 = (int *)func_0x82ec55c0(param_2);
          iVar6 = (**(code **)(*piVar10 + 0xbc))();
          if ((iVar6 < 0) || (9 < iVar6)) {
            uVar7 = 0;
          }
          else {
            uVar7 = *(undefined4 *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
          }
          dVar12 = (double)func_0x82c73618(uVar7);
          local_c0 = (ulonglong)(*(uint *)(iVar9 + 0x28) >> 9) & 0x7f;
          dVar13 = (double)(float)((double)local_c0 * dVar15);
          piVar10 = (int *)func_0x82ec55c0(param_2);
          iVar9 = (**(code **)(*piVar10 + 0xbc))();
          if ((iVar9 < 0) || (9 < iVar9)) {
            uVar7 = 0;
          }
          else {
            uVar7 = *(undefined4 *)((iVar9 + 0x5f) * 4 + DAT_83574a08);
          }
          func_0x82c79db8(-(double)(float)(dVar12 * dVar16),dVar13,uVar7);
        }
      }
    }
  }
  FUN_82efd200(puVar5);
  return;
}

