// rea decompile_all
// name: FUN_82e341e8
// address: 0x82e341e8
// body: available
// range: 0x82e341e8-0x82e34b43 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa8a32a9fc50091bd66ac2f4487f92f104820d3b5b1fd9ed4aba0f3b1f18e3b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e34b40 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_octagon_probe/seeds.tsv (sha256 6de7f5b0ea2f9c11c5e4042694f7949d48f2e92d561597adb0313b3501aec78e: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e341e8(undefined8 param_1,undefined8 param_2)

{
  float fVar1;
  undefined8 uVar2;
  int *piVar5;
  int iVar6;
  char cVar11;
  undefined8 uVar3;
  undefined8 uVar4;
  int iVar7;
  undefined2 uVar10;
  undefined4 uVar8;
  int *piVar9;
  undefined4 *puVar12;
  longlong lVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 auStack_d0 [52];
  
  FUN_82efc8f0();
  uVar2 = FUN_82efd1b4();
  piVar9 = (int *)param_2;
  piVar5 = (int *)func_0x82ea1808(piVar9[1]);
  local_118 = 0;
  dVar17 = 0.0;
  local_110 = 0;
  local_120 = 0xffffffff;
  local_104 = 0;
  local_11c = 2;
  local_114 = 0xffffffff;
  local_10c = 0;
  local_108 = 0;
  local_100 = 8;
  local_fc = 1;
  local_f8 = 0;
  local_f4 = 0xffffffff;
  local_f0 = 0;
  local_ec = 0;
  local_e8 = 0;
  local_e4 = 0xffffffff;
  local_e0 = 0xffffffff;
  local_dc = 0xffffffff;
  local_d8 = 0;
  local_d4 = 0;
  if (DAT_8333b798 == 0) {
    if (piVar5[0x4b] == 1) goto LAB_82e342c0;
  }
  else if ((piVar5[0x4b] == 1) && ((float)piVar5[0x8a] <= 0.0)) {
LAB_82e342c0:
    func_0x82e31d98(param_2);
    iVar6 = func_0x82c8be68(piVar9[1]);
    if (*(int *)(iVar6 + 0x130) != 0) {
      fVar1 = (float)piVar9[0x33];
      if (fVar1 < 0.0) {
        fVar1 = -fVar1;
      }
      if (1.0 <= fVar1) {
        (**(code **)(*piVar9 + 0x10c))(auStack_d0,param_2);
        cVar11 = func_0x82904660(auStack_d0);
        if (cVar11 != '\0') {
          func_0x82e31050(piVar9[1]);
          iVar6 = (**(code **)(*(int *)piVar9[1] + 0xbc))();
          if ((iVar6 < 0) || (9 < iVar6)) {
            func_0x82e31050(0);
            puVar12 = auStack_d0;
          }
          else {
            func_0x82e31050(*(undefined4 *)((iVar6 + 0x5f) * 4 + DAT_83574a08));
            puVar12 = auStack_d0;
          }
          goto LAB_82e34b24;
        }
      }
    }
    iVar6 = func_0x82e319c0(param_2);
    if (iVar6 != 0) {
      uVar3 = func_0x82dbc590(*(undefined4 *)(piVar9[1] + 0x5528),0);
      uVar4 = (**(code **)(*piVar9 + 0xf0))(auStack_d0,param_2,uVar3);
      FUN_82efcac0(&local_120,uVar4,0x50);
      func_0x82e32010(param_2,uVar3);
    }
    iVar6 = func_0x82c8be68(piVar9[1]);
    if (*(int *)(iVar6 + 0x130) == 0) {
      func_0x82cf7bd8(piVar5 + 0x2a,piVar9[1]);
      func_0x82cf58c0(piVar5 + 0x2a,piVar9[1]);
    }
    else {
      iVar6 = (**(code **)(*(int *)piVar9[1] + 0xbc))();
      if ((iVar6 < 0) || (9 < iVar6)) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
      }
      iVar7 = (**(code **)(*piVar9 + 0x108))(param_2,piVar9[1]);
      if (iVar7 == 0) {
        if (dVar17 < (double)*(float *)(iVar6 + 0xf20)) {
          dVar14 = (double)DAT_8333b980;
        }
        else {
          dVar14 = (double)DAT_8333b984;
        }
      }
      else {
        dVar14 = (double)DAT_8333b988;
      }
      func_0x82cf5b58(dVar14,piVar5 + 0x2a,piVar9[1]);
      func_0x82cf55f0(piVar5 + 0x2a,piVar9[1]);
    }
    iVar6 = func_0x82c8be68(piVar9[1]);
    if (*(int *)(iVar6 + 0x130) != 0) {
      (**(code **)(*piVar5 + 4))(piVar5,piVar9[1]);
      iVar6 = *piVar5;
      uVar3 = func_0x82ec55c0(param_2);
      (**(code **)(iVar6 + 8))(piVar5,uVar3);
    }
    func_0x82c8be68(piVar9[1]);
    uVar8 = DAT_83576fd8;
    uVar10 = func_0x82c5d490(piVar9[1]);
    iVar6 = func_0x82c8be68(piVar9[1]);
    if (*(int *)(iVar6 + 0x130) == 0) {
      iVar7 = (**(code **)(*piVar9 + 0x108))(param_2,piVar9[1]);
      iVar6 = piVar9[1];
      if (iVar7 == 0) {
        uVar3 = func_0x82b9a478(iVar6,0);
        dVar14 = (double)func_0x82eddc80(uVar8,4,0x1b,uVar10,uVar3,iVar6,0);
        dVar18 = (double)DAT_8333b7cc;
        dVar15 = (double)func_0x82c73618(piVar9[1]);
        iVar6 = piVar5[0x51];
      }
      else {
        uVar3 = func_0x82b9a478(iVar6,0);
        dVar14 = (double)func_0x82eddc80(uVar8,4,0x21,uVar10,uVar3,iVar6,0);
        dVar18 = (double)DAT_8333b7d4;
        dVar15 = (double)func_0x82c73618(piVar9[1]);
        iVar6 = piVar5[0x50];
      }
      lVar13 = (longlong)iVar6;
      dVar16 = (double)(float)piVar5[0x53];
    }
    else {
      iVar6 = (**(code **)(*(int *)piVar9[1] + 0xbc))();
      if ((iVar6 < 0) || (9 < iVar6)) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
      }
      iVar7 = (**(code **)(*piVar9 + 0x108))(param_2,piVar9[1]);
      if (iVar7 == 0) {
        iVar7 = piVar9[1];
        if (dVar17 < (double)*(float *)(iVar6 + 0xf20)) {
          uVar3 = func_0x82b9a478(iVar7,0);
          dVar14 = (double)func_0x82eddc80(uVar8,4,0x1b,uVar10,uVar3,iVar7,0);
          dVar18 = (double)DAT_8333b7c0;
          dVar15 = (double)func_0x82c73618(piVar9[1]);
          dVar16 = (double)(float)piVar5[0x52];
          lVar13 = (longlong)piVar5[0x50];
        }
        else {
          lVar13 = func_0x82b9a478(iVar7,0);
          dVar14 = (double)func_0x82eddc80(uVar8,4,0x1b,uVar10,lVar13 + 2,iVar7,0);
          dVar18 = (double)DAT_8333b7c4;
          dVar15 = (double)func_0x82c73618(piVar9[1]);
          dVar16 = (double)(float)piVar5[0x52];
          lVar13 = (longlong)piVar5[0x50];
        }
      }
      else {
        iVar6 = piVar9[1];
        uVar3 = func_0x82b9a478(iVar6,0);
        dVar14 = (double)func_0x82eddc80(uVar8,4,0x21,uVar10,uVar3,iVar6,0);
        dVar18 = (double)DAT_8333b7c8;
        dVar15 = (double)func_0x82c73618(piVar9[1]);
        dVar16 = (double)(float)piVar5[0x52];
        lVar13 = (longlong)piVar5[0x50];
      }
    }
    func_0x82c79db8(-(double)(float)((double)((float)(dVar18 + dVar14) * (float)lVar13) * dVar15),
                    dVar16,piVar9[1]);
    iVar6 = func_0x82c8be68(piVar9[1]);
    if (*(int *)(iVar6 + 0x130) != 0) {
      func_0x82cf45c0(piVar5);
    }
    iVar6 = func_0x82c8be68(piVar9[1]);
    if (*(int *)(iVar6 + 0x130) != 0) {
      lVar13 = func_0x82c8be68(piVar9[1]);
      iVar6 = func_0x82cf35b8(lVar13 + 0xa8);
      if (iVar6 != 0) {
        func_0x82e31050(piVar9[1]);
        iVar6 = (**(code **)(*(int *)piVar9[1] + 0xbc))();
        if ((iVar6 < 0) || (9 < iVar6)) {
          uVar8 = 0;
        }
        else {
          uVar8 = *(undefined4 *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
        }
        func_0x82e31050(uVar8);
        local_11c = 0;
        local_114 = 0xffffffff;
        iVar6 = func_0x82e335a0(param_2,piVar9[1]);
        dVar14 = 0.009999999776482582;
        if (iVar6 != 0) {
          uVar3 = func_0x82d86578(auStack_d0,*(undefined4 *)(piVar9[1] + 0x552c),piVar9[1],
                                  0xffffffff82157880);
          FUN_82efcac0(&local_120,uVar3,0x50);
          func_0x82cf88c8(piVar5,6,0);
          cVar11 = func_0x82904660(&local_120);
          if (cVar11 != '\0') {
            uVar3 = func_0x82ec55c0(param_2);
            iVar6 = func_0x82b9c8a8(uVar3,&local_120);
            if (iVar6 != 0) {
              dVar15 = (double)func_0x82ef2470();
              dVar18 = (double)func_0x82c73618(piVar9[1]);
              func_0x82c79db8(-(double)(float)(dVar18 * dVar15),
                              (double)(float)((double)(*(ushort *)(iVar6 + 0x28) & 0x7f) * dVar14),
                              piVar9[1]);
              dVar15 = (double)func_0x82ef2378(iVar6);
              if (dVar15 <= dVar17) {
                dVar15 = (double)func_0x82ef2560(iVar6);
                func_0x82ec55c0(param_2);
                dVar18 = (double)func_0x82c73618();
                dVar16 = (double)(float)((double)(*(uint *)(iVar6 + 0x28) >> 9 & 0x7f) * dVar14);
                func_0x82ec55c0(param_2);
                func_0x82c79db8(-(double)(float)(dVar18 * dVar15),dVar16);
              }
            }
          }
        }
        cVar11 = func_0x82b6f5d8(&local_120);
        if (cVar11 != '\0') {
          uVar8 = *(undefined4 *)(piVar9[1] + 0x552c);
          uVar3 = func_0x82ec55c0(param_2);
          uVar3 = func_0x82d86578(auStack_d0,uVar8,uVar3,0xffffffff82157884);
          FUN_82efcac0(&local_120,uVar3,0x50);
          func_0x82cf88c8(piVar5,5,0);
          cVar11 = func_0x82904660(&local_120);
          if (cVar11 != '\0') {
            iVar6 = func_0x82ec55c0(param_2);
            local_114 = *(undefined4 *)(iVar6 + 0x664);
            uVar3 = func_0x82ec55c0(param_2);
            iVar6 = func_0x82b9c8a8(uVar3,&local_120);
            if (iVar6 != 0) {
              dVar15 = (double)func_0x82ef2470();
              func_0x82ec55c0(param_2);
              dVar18 = (double)func_0x82c73618();
              dVar16 = (double)(float)((double)(*(ushort *)(iVar6 + 0x28) & 0x7f) * dVar14);
              func_0x82ec55c0(param_2);
              func_0x82c79db8(-(double)(float)(dVar18 * dVar15),dVar16);
              dVar15 = (double)func_0x82ef2378(iVar6);
              if (dVar15 <= dVar17) {
                dVar17 = (double)func_0x82ef2560(iVar6);
                piVar9 = (int *)func_0x82ec55c0(param_2);
                iVar7 = (**(code **)(*piVar9 + 0xbc))();
                if ((iVar7 < 0) || (9 < iVar7)) {
                  uVar8 = 0;
                }
                else {
                  uVar8 = *(undefined4 *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
                }
                dVar15 = (double)func_0x82c73618(uVar8);
                dVar14 = (double)(float)((double)(*(uint *)(iVar6 + 0x28) >> 9 & 0x7f) * dVar14);
                piVar9 = (int *)func_0x82ec55c0(param_2);
                iVar6 = (**(code **)(*piVar9 + 0xbc))();
                if ((iVar6 < 0) || (9 < iVar6)) {
                  uVar8 = 0;
                }
                else {
                  uVar8 = *(undefined4 *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
                }
                func_0x82c79db8(-(double)(float)(dVar15 * dVar17),dVar14,uVar8);
              }
            }
          }
        }
        iVar6 = func_0x82edbf90(DAT_83576fd0,0x2b2);
        piVar5[0x83] = iVar6;
      }
    }
  }
  puVar12 = &local_120;
LAB_82e34b24:
  FUN_82efcac0(uVar2,puVar12,0x50);
  FUN_82efd200(uVar2);
  FUN_82efc940();
  return;
}

