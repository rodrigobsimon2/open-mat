// rea decompile_all
// name: FUN_82e41f80
// address: 0x82e41f80
// body: available
// range: 0x82e41f80-0x82e42467 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cf064b07e42c829b7bdcad9ffd93d636101dde04ce812a6fb84dbb4b571f1e60
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e42464 to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/post_bout3_probe/seeds.tsv (sha256 53e6e9c2f634a92f9120652fb741ef5398471a9bdf9b08ddc7470947aa3466a9: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e41f80(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  uint uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  int iVar6;
  int iVar7;
  char cVar8;
  longlong lVar5;
  int *piVar9;
  ulonglong uVar10;
  undefined8 uVar11;
  int local_150 [24];
  int local_f0;
  int local_ec;
  undefined1 auStack_a0 [160];
  
  uVar3 = FUN_82efc8fc();
  piVar9 = (int *)param_2;
  iVar6 = piVar9[1];
  local_150[2] = 0;
  local_150[0] = -1;
  local_150[4] = 0;
  local_150[7] = 0;
  local_150[1] = 2;
  local_150[3] = 0xffffffff;
  local_150[5] = 0;
  local_150[6] = 0;
  local_150[8] = 8;
  local_150[9] = 1;
  local_150[10] = 0;
  local_150[0xb] = 0xffffffff;
  local_150[0xc] = 0;
  local_150[0xd] = 0;
  local_150[0xe] = 0;
  local_150[0xf] = 0xffffffff;
  local_150[0x10] = 0xffffffff;
  local_150[0x11] = 0xffffffff;
  local_150[0x12] = 0;
  local_150[0x13] = 0;
  FUN_82efcac0(&local_f0,(ulonglong)*(uint *)(iVar6 + 0x6ee4) + 0x330,0x50);
  if (local_ec == 3) {
    uVar4 = func_0x82b9c7e8(iVar6,&local_f0);
    iVar6 = func_0x82b97330(iVar6,uVar4);
  }
  else {
    uVar4 = func_0x82b994e8();
    iVar6 = func_0x82b99578(iVar6,uVar4);
  }
  if (iVar6 != 0) {
    if ((((*(short *)(iVar6 + 10) == 0x25e) || (*(short *)(iVar6 + 10) == 0x26e)) ||
        (*(short *)(iVar6 + 2) == 8)) ||
       (((*(short *)(iVar6 + 2) == 9 || (sVar1 = *(short *)(iVar6 + 6), sVar1 == 0x192)) ||
        ((sVar1 == 0x19e || (sVar1 == 0x19f)))))) {
      piVar9 = &local_f0;
      goto LAB_82e42448;
    }
    iVar7 = (**(code **)(*(int *)piVar9[1] + 0xbc))();
    if ((iVar7 < 0) || (9 < iVar7)) {
      uVar10 = 0;
    }
    else {
      uVar10 = (ulonglong)*(uint *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
    }
    cVar8 = func_0x82904660(uVar10 + 0x59d4);
    if (((cVar8 != '\0') && (iVar7 = func_0x82b8f880(uVar10,10), iVar7 != 0)) &&
       ((*(short *)(iVar7 + 4) == 0x17 || (*(short *)(iVar7 + 4) == 0x22)))) {
      func_0x82baa568(uVar10,10,0);
    }
    sVar1 = *(short *)(iVar6 + 4);
    if (sVar1 == 1) {
      iVar6 = (**(code **)(*(int *)piVar9[1] + 0xbc))();
      if ((iVar6 < 0) || (9 < iVar6)) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
      }
      if (*(int *)(piVar9[1] + 0x39d0) == 1) {
        (**(code **)(*piVar9 + 0xd8))(param_2);
        uVar2 = *(uint *)(piVar9[1] + 0x39d4);
        uVar4 = 0x400921fb60000000;
        uVar11 = 0x4059000000000000;
        if (((uVar2 == 0) ||
            ((uVar2 != 1 &&
             ((2 < uVar2 ||
              ((*(int *)(iVar6 + 0x39d8) == 0 &&
               (iVar7 = (**(code **)(*piVar9 + 300))
                                  (0x4059000000000000,0x400921fb60000000,param_2,iVar6), iVar7 != 0)
               ))))))) &&
           (iVar7 = (**(code **)(*piVar9 + 300))(uVar11,uVar4,param_2,piVar9[1]), iVar7 == 0)) {
          uVar4 = 0x389;
          if (*(int *)(iVar6 + 0x39d8) == 0) {
            uVar4 = 0x38a;
          }
          func_0x82b7fe00(auStack_a0,local_150,uVar4);
          *(undefined4 *)(piVar9[1] + 0x39d8) = 1;
        }
        else {
LAB_82e42400:
          uVar4 = 0x388;
LAB_82e42404:
          func_0x82b7fe00(auStack_a0,local_150,uVar4);
        }
      }
      else if (*(int *)(piVar9[1] + 0x39d0) == 2) {
        if (*(int *)(iVar6 + 0x39dc) == -1) {
          uVar10 = func_0x82ecf7e8(0xe,0);
          if ((uVar10 & 1) == 0) {
            *(undefined4 *)(piVar9[1] + 0x39dc) = 1;
            *(undefined4 *)(iVar6 + 0x39dc) = 0;
          }
          else {
            *(undefined4 *)(piVar9[1] + 0x39dc) = 0;
            *(undefined4 *)(iVar6 + 0x39dc) = 1;
          }
        }
        *(undefined4 *)(piVar9[1] + 0x39d4) = 0;
        if ((*(int *)(piVar9[1] + 0xefc) != 0) || (*(int *)(iVar6 + 0xefc) == 0)) goto LAB_82e42400;
        uVar4 = func_0x82d68000(piVar9[1]);
        uVar4 = FUN_82b96cc8(piVar9[1],uVar4);
        goto LAB_82e42404;
      }
    }
    else if (sVar1 == 0x14) {
      if (((local_ec == 2) && (0x385 < local_f0)) && (local_f0 < 0x388)) {
        iVar6 = piVar9[1];
        local_150[0x14] = 0x386;
        local_150[0x15] = 0x387;
        func_0x82b7fe00(auStack_a0,local_150,local_150[*(int *)(iVar6 + 0x39dc) + 0x14]);
        if (((*(int *)(iVar6 + 0x39d0) == 1) &&
            (iVar6 = func_0x82b7baa8(DAT_83574a08,0), iVar6 != 0)) &&
           ((*(int *)(*(int *)(iVar6 + 0x6ee4) + 0x4f0) != 0 && (*(int *)(iVar6 + 0x76a8) == 0)))) {
          lVar5 = (**(code **)(*(int *)piVar9[1] + 0x180))();
          func_0x82b7fe00(auStack_a0,local_150,0x38b);
          iVar6 = piVar9[1];
          if (*(int *)(iVar6 + 0xf70) == 1) {
            local_150[2] = (int)((int)lVar5 == 0);
            FUN_82c5ec60(iVar6,0);
          }
          else {
            local_150[2] = (int)(lVar5 != 0);
            FUN_82c5ec60(iVar6,0);
          }
        }
      }
    }
    else if (sVar1 == 0x18) {
      FUN_82efcac0(local_150,&local_f0,0x50);
    }
    cVar8 = func_0x82904660(local_150);
    if (cVar8 != '\0') {
      local_150[6] = (**(code **)(*(int *)piVar9[1] + 0x180))();
    }
  }
  piVar9 = local_150;
LAB_82e42448:
  FUN_82efcac0(uVar3,piVar9,0x50);
  FUN_82efc94c(uVar3);
  return;
}

