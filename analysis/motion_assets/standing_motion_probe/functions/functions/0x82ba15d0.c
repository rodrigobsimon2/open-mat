// rea decompile_all
// name: FUN_82ba15d0
// address: 0x82ba15d0
// body: available
// range: 0x82ba15d0-0x82ba194f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dddc5ce4ca8f964318d624b406208110f4f8e3b7c290a2809aa2005dad07db68
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_motion_probe/seeds.tsv (sha256 3873f7bbb40af25ae26284a44b1671d7a517c79e8a52821fcfb1038f5c8348cc: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba15d0(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  bool bVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  undefined4 local_50;
  int local_4c;
  int local_48 [18];
  
  iVar6 = FUN_82efc8fc();
  local_50 = 0;
  func_0x82b9cb50(&local_4c,iVar6,param_2,&local_50,0);
  func_0x8223a598(local_48,0xffffffff82135178);
  if (local_4c == local_48[0]) {
    return;
  }
  piVar2 = *(int **)(*(int *)(iVar6 + 0x6ee4) + 0x278);
  iVar7 = (**(code **)(*piVar2 + 0x18))(piVar2,local_4c,local_50);
  if (iVar7 == 0) {
    return;
  }
  if (iVar7 == 1) {
    return;
  }
  iVar7 = *(int *)(iVar6 + 0x2ee4);
  if (iVar7 < 0) {
    return;
  }
  if (9 < iVar7) {
    return;
  }
  iVar7 = *(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
  if (iVar7 == 0) {
    return;
  }
  iVar12 = 0;
  iVar11 = 0x17c;
  iVar9 = DAT_83574a08;
  do {
    if ((((iVar12 != *(int *)(iVar6 + 0x664)) && (-1 < iVar12)) && (iVar12 < 10)) &&
       (((iVar8 = *(int *)(iVar11 + iVar9), iVar8 != 0 && (*(int *)(iVar8 + 0x6c38) != 0)) &&
        ((*(int *)(iVar6 + 0x664) == *(int *)(iVar8 + 0x6c60) &&
         (iVar8 = func_0x82ba1540(iVar8,param_2), iVar9 = DAT_83574a08, iVar8 != 0)))))) break;
    iVar11 = iVar11 + 4;
    iVar12 = iVar12 + 1;
  } while (iVar11 < 0x188);
  if (iVar12 == 3) {
    return;
  }
  iVar9 = func_0x822c1278(iVar6,param_2);
  uVar3 = *(undefined4 *)(iVar6 + 0x664);
  uVar4 = *(undefined4 *)(iVar6 + 0x2ee4);
  *(undefined4 *)(iVar6 + 0x6c38) = 1;
  *(undefined4 *)(iVar6 + 0x6c6c) = uVar3;
  *(undefined4 *)(iVar6 + 0x6c74) = uVar4;
  if (iVar9 == 0) {
LAB_82ba1910:
    *(undefined4 *)(iVar6 + 0x6c3c) = uVar4;
    *(undefined4 *)(iVar6 + 0x3dc8) = 0;
    *(undefined4 *)(iVar6 + 0x6c40) = 0x41800000;
    *(undefined4 *)(iVar7 + 0x6c3c) = 0xffffffff;
LAB_82ba192c:
    *(undefined4 *)(iVar7 + 0x6c40) = 0x41800000;
  }
  else {
    if (((*(short *)(iVar9 + 4) != 0xc) && (sVar1 = *(short *)(iVar9 + 8), sVar1 != 0x1fc)) &&
       ((sVar1 != 0x1fd && ((sVar1 != 0x520 && (sVar1 != 0x521)))))) {
      if (*(short *)(iVar9 + 4) != 0xe) {
        sVar1 = *(short *)(iVar9 + 2);
        if ((((sVar1 == 0x10) || (sVar1 == 0x11)) || (sVar1 == 7)) || (sVar1 == 9)) {
          *(undefined4 *)(iVar6 + 0x6c3c) = uVar4;
          *(int *)(iVar6 + 0x3dc8) = iVar7;
          *(undefined4 *)(iVar6 + 0x6c40) = 0x41800000;
          *(undefined4 *)(iVar7 + 0x6c3c) = 0xffffffff;
          *(undefined4 *)(iVar7 + 0x6c40) = 0x41800000;
          *(undefined4 *)(iVar7 + 0x3dc8) = 0;
          return;
        }
        if ((sVar1 == 8) || (sVar1 == 9)) {
          *(undefined4 *)(iVar6 + 0x6c3c) = uVar4;
          *(int *)(iVar6 + 0x3dc8) = iVar7;
          *(undefined4 *)(iVar6 + 0x6c40) = 0x41800000;
          *(undefined4 *)(iVar7 + 0x6c3c) = 0xffffffff;
          *(undefined4 *)(iVar7 + 0x6c40) = 0x41800000;
          *(undefined4 *)(iVar7 + 0x3dc8) = 0;
          goto LAB_82ba1934;
        }
        if (sVar1 != 6) goto LAB_82ba1910;
        if (*(int *)(iVar6 + 0x72fc) == 0) {
          uVar10 = *(uint *)(iVar6 + 0x72f8);
          if (uVar10 != 0xffffffff) {
            uVar10 = (int)((ulonglong)uVar10 - 2) -
                     ((uVar10 - 3) + (uint)((ulonglong)uVar10 - 2 == 0));
LAB_82ba18c0:
            if (uVar10 != 1) goto LAB_82ba18f0;
          }
        }
        else if (*(int *)(iVar6 + 0x72fc) == 1) {
          if (*(int *)(iVar7 + 0x72f8) != -1) {
            uVar10 = (uint)LZCOUNT(*(int *)(iVar7 + 0x72f8) + -2) >> 5;
            goto LAB_82ba18c0;
          }
LAB_82ba18f0:
          *(undefined4 *)(iVar6 + 0x3dc8) = 0;
          *(undefined4 *)(iVar6 + 0x6c3c) = 0xffffffff;
          *(undefined4 *)(iVar6 + 0x6c40) = 0x41800000;
          *(undefined4 *)(iVar7 + 0x6c3c) = uVar3;
          goto LAB_82ba192c;
        }
        *(undefined4 *)(iVar6 + 0x6c3c) = uVar4;
        *(int *)(iVar6 + 0x3dc8) = iVar7;
        *(undefined4 *)(iVar6 + 0x6c40) = 0x41800000;
        *(undefined4 *)(iVar7 + 0x6c3c) = 0xffffffff;
        *(undefined4 *)(iVar7 + 0x6c40) = 0x41800000;
        *(undefined4 *)(iVar7 + 0x3dc8) = 0;
        goto LAB_82ba1934;
      }
      uVar3 = *(undefined4 *)(iVar7 + 0x6c38);
      uVar4 = *(undefined4 *)(iVar7 + 0x6c60);
      *(undefined4 *)(iVar7 + 0x6c38) = 0;
      bVar5 = false;
      *(undefined4 *)(iVar7 + 0x6c60) = 0xffffffff;
      iVar9 = func_0x82ba1090(iVar6);
      if ((0 < iVar9) && (iVar9 < 3)) {
        bVar5 = true;
      }
      *(undefined4 *)(iVar7 + 0x6c38) = uVar3;
      *(undefined4 *)(iVar7 + 0x6c60) = uVar4;
      *(undefined4 *)(iVar6 + 0x6c3c) = *(undefined4 *)(iVar6 + 0x2ee4);
      *(undefined4 *)(iVar6 + 0x6c40) = 0x41800000;
      if (bVar5) {
        *(int *)(iVar6 + 0x3dc8) = iVar7;
        *(undefined4 *)(iVar7 + 0x6c3c) = 0xffffffff;
      }
      else {
        *(undefined4 *)(iVar6 + 0x3dc8) = 0;
        *(undefined4 *)(iVar7 + 0x6c3c) = 0xffffffff;
      }
      goto LAB_82ba192c;
    }
    *(undefined4 *)(iVar6 + 0x3dc8) = 0;
    *(undefined4 *)(iVar6 + 0x6c3c) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x6c3c) = uVar3;
  }
  *(int *)(iVar7 + 0x3dc8) = iVar6;
LAB_82ba1934:
  if (*(int *)(iVar6 + 0x668c) == 3) {
    *(undefined4 *)(iVar6 + 0x668c) = 0;
    *(undefined4 *)(iVar7 + 0x668c) = 0;
  }
  return;
}

