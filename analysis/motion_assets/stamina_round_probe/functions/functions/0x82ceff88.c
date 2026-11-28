// rea decompile_all
// name: FUN_82ceff88
// address: 0x82ceff88
// body: available
// range: 0x82ceff88-0x82cf086f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cf0154 to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cf01e8 to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cf020c to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cf0834 to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cf0854 to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cf086c to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ceff88(undefined8 param_1,int param_2)

{
  undefined4 uVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  undefined8 uVar7;
  int *piVar8;
  int iVar9;
  uint uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  double dVar14;
  
  piVar3 = (int *)FUN_82efc8f4();
  uVar13 = 0x68;
  uVar12 = 0x6a;
  uVar11 = 0x74;
  iVar4 = func_0x82cef120();
  dVar14 = 0.0;
  if (iVar4 == 0) {
    iVar5 = func_0x82b7baa8(*piVar3,0);
    iVar4 = *piVar3;
    uVar10 = *(uint *)(iVar4 + 0x3d70);
    if (iVar5 == 0) {
      *(uint *)(iVar4 + 0x3d70) = uVar10 | 0x8000;
    }
    else {
      if ((uVar10 & 0x20000) == 0) {
        *(uint *)(iVar4 + 0x3d70) = uVar10 | 0x20000;
        if (param_2 < 0x130) {
          uVar1 = DAT_8333a58c;
          if (((param_2 == 0x12f) || (uVar1 = DAT_8333a57c, param_2 == 0x67)) ||
             (uVar1 = DAT_8333a584, param_2 == 0xcb)) {
LAB_82cf0044:
            *(undefined4 *)(*piVar3 + 0x3d18) = uVar1;
          }
        }
        else {
          uVar1 = DAT_8333a57c;
          if (param_2 == 0x1f7) goto LAB_82cf0044;
        }
      }
      iVar4 = func_0x82b44708(*piVar3,1);
      if ((iVar4 != 0) && (iVar4 = *piVar3, (*(ushort *)(iVar4 + 0x3d70) & 1) == 0)) {
        *(uint *)(iVar4 + 0x3d70) = *(uint *)(iVar4 + 0x3d70) | 0x10000;
        iVar4 = func_0x82cb7198();
        *(float *)(*piVar3 + 0x3d18) = (float)(longlong)iVar4;
        iVar4 = param_2;
        if (param_2 < 0) {
          iVar4 = *(int *)(*piVar3 + 0x3d10);
        }
        if ((iVar4 < 500) || (uVar7 = 1, 0x1fa < iVar4)) {
          uVar7 = 0;
        }
        func_0x82b6b558(*piVar3,0,uVar7);
      }
    }
    iVar4 = *piVar3;
    if ((*(uint *)(iVar4 + 0x3d70) & 0x8000) == 0) {
      if (DAT_8333a6c8 != 0) goto LAB_82cf0860;
      *(float *)(iVar4 + 0x3d18) = -(DAT_833c80f0 * DAT_8333a044 - *(float *)(iVar4 + 0x3d18));
      iVar4 = *piVar3;
      if ((double)*(float *)(iVar4 + 0x3d18) <= dVar14) {
        *(uint *)(iVar4 + 0x3d70) = *(uint *)(iVar4 + 0x3d70) | 0x8000;
      }
      if (dVar14 < (double)*(float *)(*piVar3 + 0x3d18)) {
        FUN_82efc944(0);
        return;
      }
    }
  }
  else {
    *(undefined4 *)(*piVar3 + 0x3d18) = 0;
  }
  if ((DAT_8333a3b4 != 0) || (DAT_8333a6c8 != 0)) goto LAB_82cf0860;
  *(uint *)(*piVar3 + 0x3d70) = *(uint *)(*piVar3 + 0x3d70) & 0xfffff7ff;
  iVar4 = *piVar3;
  if (*(int *)(iVar4 + 0x344) == 0) {
    if (*(int *)(iVar4 + 0x340) != 0) {
      iVar4 = func_0x82b7b140();
      if (iVar4 == 0) goto LAB_82cf0860;
      if (*(int *)(*piVar3 + 0x340) == 1) {
        func_0x82b7b098();
      }
      else if (*(int *)(*piVar3 + 0x340) == 2) {
        func_0x82b7b0f8();
        *(undefined4 *)(*piVar3 + 0x344) = 1;
        *(undefined4 *)(*piVar3 + 0x348) = 1;
        FUN_82efc944(0);
        return;
      }
    }
    *(undefined4 *)(*piVar3 + 0x344) = 1;
    *(undefined4 *)(*piVar3 + 0x348) = 1;
    FUN_82efc944(0);
    return;
  }
  *(float *)(iVar4 + 0x3d18) = -(DAT_833c80f0 * DAT_8333a044 - *(float *)(iVar4 + 0x3d18));
  iVar4 = DAT_8344ac48;
  if (((dVar14 < (double)*(float *)(*piVar3 + 0x3d18)) ||
      ((DAT_8344ac48 != 0 &&
       ((iVar5 = func_0x82b3ed90(DAT_8344ac48), iVar5 == 0 ||
        (iVar5 = func_0x82ce00e0(*(undefined4 *)(iVar4 + 0x298)), iVar5 == 0)))))) ||
     ((iVar5 = func_0x82ed07a8(), iVar5 != 0 &&
      ((piVar3[1] != 0 && (iVar5 = func_0x82cf1e50(piVar3[1],0), iVar5 == 0)))))) goto LAB_82cf0860;
  iVar5 = param_2;
  if (param_2 < 0) {
    iVar5 = *(int *)(*piVar3 + 0x3d10);
  }
  if ((iVar5 < 500) || (uVar7 = 1, 0x1fa < iVar5)) {
    uVar7 = 0;
  }
  func_0x82b6b558(*piVar3,1,uVar7);
  if (*(int **)(*piVar3 + 0x3e28) != (int *)0x0) {
    (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x70))();
  }
  bVar2 = false;
  *(float *)(*piVar3 + 0x3d18) = (float)dVar14;
  *(undefined4 *)(*piVar3 + 0x3d28) = 3;
  if (iVar4 != 0) {
    func_0x82b42700(iVar4,0);
  }
  func_0x82b449b8(*piVar3);
  if (param_2 < 0x1f8) {
    if (param_2 == 0x1f7) {
      uVar13 = 0x1f8;
      uVar11 = 0x1fa;
      goto LAB_82cf07e4;
    }
    if (param_2 == 0x67) {
      uVar13 = 0x68;
      uVar12 = 0x6a;
      iVar5 = func_0x82ed07a8();
      if (iVar5 == 0) {
        FUN_82b7de60(*piVar3);
        if (*(int **)(*piVar3 + 0x3e28) != (int *)0x0) {
          (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x70))();
        }
      }
      if (DAT_8344add0 != 0) {
        func_0x82bdec70(DAT_8344add0,0);
      }
      if (*(int **)(*piVar3 + 0x3e28) != (int *)0x0) {
        (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x24))();
      }
      if (iVar4 != 0) {
        func_0x82b40fa0(iVar4,piVar3 + 10);
      }
      iVar4 = 0;
      iVar5 = 0;
      piVar8 = piVar3 + 10;
      do {
        if (*piVar8 == -1) break;
        iVar5 = iVar5 + 1;
        iVar4 = iVar4 + 1;
        piVar8 = piVar8 + 1;
      } while (iVar5 < 10);
      piVar3[7] = iVar4;
      if (DAT_83574a10 != (int *)0x0) {
        (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,6,1);
        (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
      }
    }
    else if (param_2 == 0xcb) {
      cVar6 = func_0x82b43f60(*piVar3);
      if (cVar6 < '\0') {
        cVar6 = func_0x82b43fd8(*piVar3);
      }
      if (((((cVar6 == DAT_83541eac) && (*(int *)(*piVar3 + 0x3a48) == 3)) &&
           (uVar10 = (int)DAT_83541eac ^ 1, -1 < (int)uVar10)) &&
          (((int)uVar10 < 10 && (iVar5 = *(int *)((uVar10 + 0x5f) * 4 + *piVar3), iVar5 != 0)))) &&
         (3 < *(int *)(iVar5 + 0x3944))) {
        uVar7 = func_0x82337a08();
        func_0x82337a08();
        func_0x82337ea8(uVar7,0x14);
      }
      uVar13 = 0xcc;
      uVar12 = 0xce;
      func_0x82b7afd8(*piVar3);
      if ((((DAT_83574960 & 0x20000) != 0) && (*(int *)(*piVar3 + 0x3a48) == 5)) ||
         ((*(int *)(*piVar3 + 0x3a48) == 5 &&
          ((cVar6 = func_0x82ee8980(DAT_83574a00), cVar6 == '\x06' ||
           (cVar6 = func_0x82ee8980(DAT_83574a00), cVar6 == '\a')))))) {
        piVar3[0x14] = 1;
      }
      if (*(int **)(*piVar3 + 0x3e28) != (int *)0x0) {
        (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x24))();
      }
      if (iVar4 != 0) {
        piVar8 = piVar3 + 10;
        func_0x82b40fa0(iVar4,piVar8);
        iVar5 = 0;
        iVar9 = 0;
        do {
          if (*piVar8 == -1) break;
          iVar9 = iVar9 + 1;
          iVar5 = iVar5 + 1;
          piVar8 = piVar8 + 1;
        } while (iVar9 < 10);
        piVar3[7] = iVar5;
        iVar4 = func_0x82b3f170(iVar4);
        if (iVar4 < 1) {
          piVar3[0x14] = 1;
        }
      }
      iVar4 = func_0x82ed0da8();
      if (iVar4 != 0) {
        func_0x82b43e78(*piVar3);
        func_0x82b46058(*piVar3,1);
      }
      if (DAT_83574a10 != (int *)0x0) {
        (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,7,1);
        (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,2,1);
        iVar4 = func_0x82ed0cc8();
        if (iVar4 != 0) {
          (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,0x2d,1);
        }
        (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
      }
    }
    else if (param_2 == 0x12f) {
      uVar13 = 0x130;
      uVar12 = 0x132;
      if (*(int **)(*piVar3 + 0x3e28) != (int *)0x0) {
        (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x24))();
      }
      if (iVar4 != 0) {
        piVar8 = piVar3 + 10;
        func_0x82b40fa0(iVar4,piVar8);
        func_0x82b3ed38(iVar4,0);
        iVar5 = 0;
        iVar9 = 0;
        do {
          if (*piVar8 == -1) break;
          iVar9 = iVar9 + 1;
          iVar5 = iVar5 + 1;
          piVar8 = piVar8 + 1;
        } while (iVar9 < 10);
        piVar3[7] = iVar5;
        iVar4 = func_0x82b3f170(iVar4);
        if (iVar4 < 1) {
          piVar3[0x14] = 1;
        }
      }
      iVar4 = func_0x82ed0da8();
      if (iVar4 != 0) {
        func_0x82b43e78(*piVar3);
        func_0x82b46058(*piVar3,1);
      }
      if (DAT_83574a10 != (int *)0x0) {
        (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,7,1);
        (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,2,1);
        iVar4 = func_0x82ed0cc8();
        if (iVar4 != 0) {
          (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,0x2d,1);
        }
        (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
      }
    }
  }
  else {
    if (param_2 == 0x2713) {
      uVar13 = 0x2714;
      uVar11 = 0x2716;
    }
    else {
      if (param_2 != 0x2777) goto LAB_82cf07e8;
      uVar13 = 0x2778;
      uVar11 = 0x277a;
    }
LAB_82cf07e4:
    bVar2 = true;
  }
LAB_82cf07e8:
  func_0x8279f798();
  func_0x827d9238((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848);
  func_0x82b46c30(*piVar3,0,0);
  iVar5 = func_0x82ed07a8();
  iVar4 = *piVar3;
  if (iVar5 != 0) {
    *(undefined4 *)(iVar4 + 0x3d10) = uVar13;
    *(float *)(iVar4 + 0x3d14) = (float)dVar14;
    FUN_82efc944(0);
    return;
  }
  if (bVar2) {
    *(undefined4 *)(iVar4 + 0x3d10) = uVar11;
    *(float *)(iVar4 + 0x3d14) = (float)dVar14;
    FUN_82efc944(0);
    return;
  }
  *(undefined4 *)(iVar4 + 0x3d10) = uVar12;
  *(float *)(iVar4 + 0x3d14) = (float)dVar14;
LAB_82cf0860:
  FUN_82efc944(0);
  return;
}

