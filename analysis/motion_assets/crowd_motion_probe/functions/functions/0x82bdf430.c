// rea decompile_all
// name: FUN_82bdf430
// address: 0x82bdf430
// body: available
// range: 0x82bdf430-0x82bdfae7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bdf430(undefined8 param_1,int *param_2)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  bool bVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  undefined4 local_80 [2];
  ulonglong local_78 [15];
  
  iVar3 = FUN_82efc8ec();
  func_0x8324bda4();
  *(undefined4 *)(iVar3 + 0x1c) = 1;
  iVar5 = DAT_8344ac84;
  if ((*(int *)(iVar3 + 0x24) == 0) ||
     (((DAT_83574a08 != 0 && (*(int *)(DAT_83574a08 + 0x3a4c) == 0x194)) && (param_2[1] == 9)))) {
    *(undefined4 *)(iVar3 + 0x1c) = 0;
    func_0x8324bdb4(iVar3);
    return;
  }
  if (DAT_8344ac84 != 0) {
    iVar4 = param_2[1];
    uVar10 = 0xffffffffffffffff;
    uVar9 = 0xffffffffffffffff;
    uVar8 = 0xffffffffffffffff;
    if (iVar4 - 3U < 7) {
      if (iVar4 == 4) {
        uVar6 = 0x16;
LAB_82bdf56c:
        func_0x82b6fe40(DAT_8344ac84,uVar6);
      }
      else if (iVar4 == 5) {
        func_0x82b6fe40(DAT_8344ac84,0x17);
        uVar10 = 0xb;
        uVar9 = 9;
        uVar8 = 10;
      }
      else if (iVar4 == 6) {
        func_0x82b6fe40(DAT_8344ac84,0x18);
        uVar10 = 0xe;
        uVar9 = 0xc;
        uVar8 = 0xd;
      }
      else {
        if (iVar4 != 7) {
          if (iVar4 == 8) {
            uVar6 = 0x1a;
          }
          else if (iVar4 == 3) {
            uVar6 = 0x15;
          }
          else {
            uVar6 = 0x1b;
          }
          goto LAB_82bdf56c;
        }
        func_0x82b6fe40(DAT_8344ac84,0x19);
        uVar10 = 0x11;
        uVar9 = 0xf;
        uVar8 = 0x10;
      }
    }
    func_0x828d5820(iVar5,param_2[1]);
    if (param_2[2] != 0) {
      uVar2 = param_2[3];
      if (uVar2 != 0xffffffff) {
        iVar4 = 0;
        if (DAT_8344ac98 == 0) goto LAB_82bdf60c;
        if (uVar2 == 0) {
          iVar4 = func_0x82b87848(DAT_8344ac98);
LAB_82bdf5d4:
          if (iVar4 == 1) goto LAB_82bdf604;
        }
        else {
          if (uVar2 == 1) {
            iVar4 = func_0x82b878c8();
            goto LAB_82bdf5d4;
          }
          if (uVar2 < 3) {
            iVar4 = func_0x82b87948();
            goto LAB_82bdf5d4;
          }
        }
        uVar10 = uVar9;
        if ((iVar4 != 2) && (uVar10 = uVar8, iVar4 != 3)) goto LAB_82bdf60c;
      }
LAB_82bdf604:
      func_0x82b6fe40(iVar5,uVar10);
    }
LAB_82bdf60c:
    if (param_2[8] == 1) {
      func_0x82b6fe40(iVar5,0x1c);
    }
  }
  iVar5 = DAT_833dfa84;
  if ((param_2[2] != 0) && (DAT_833dfa84 != 0)) {
    bVar11 = true;
    local_80[0] = 0;
    if ((((DAT_83574a08 != 0) &&
         (((iVar4 = func_0x82b7b860(DAT_83574a08), iVar4 != 0 ||
           (*(int *)(DAT_83574a08 + 0x3d10) != -1)) && (iVar4 = *param_2, iVar4 != 0x2354)))) &&
        (((iVar4 != 0x2355 && (iVar4 != 0x2356)) && (iVar4 != 0x235c)))) && (iVar4 != 0x2362)) {
      bVar11 = iVar4 == 0x2363;
    }
    iVar4 = func_0x82b7ef98(DAT_83574a08);
    if ((bVar11) && (0 < iVar4)) {
      local_80[0] = func_0x827d26f8(iVar5,param_2[2],3);
      if (param_2[2] == 0xe050392) {
        func_0x82b33760();
        func_0x82b39470();
      }
      else if (param_2[2] == -0x1aa4830a) {
        func_0x82b33760();
        func_0x82b39510();
      }
    }
    iVar5 = param_2[8];
    if (iVar5 != -1) {
      if (iVar5 == 0) {
        func_0x82252780(iVar3 + 0xa4,local_80);
        iVar5 = iVar3 + 0xb4;
      }
      else {
        if (iVar5 != 1) goto LAB_82bdf754;
        func_0x82252780(iVar3 + 0xb4,local_80);
        iVar5 = iVar3 + 0xa4;
      }
      func_0x82bdea40(iVar5);
    }
LAB_82bdf754:
    if (param_2[1] == 8) {
      local_78[0] = local_78[0] & 0xffffffff;
      func_0x82252780(iVar3 + 0x94,local_78);
    }
    else if (param_2[1] == 9) {
      func_0x82252780(iVar3 + 0x94,local_80);
    }
    iVar5 = param_2[1];
    if (((iVar5 == 5) || (iVar5 == 6)) || (iVar5 == 7)) {
      func_0x82252780(iVar3 + 0xc4,local_80);
    }
  }
  iVar5 = param_2[1];
  if ((iVar5 == 0) || (iVar5 == 1)) {
    if (*(int *)(iVar3 + 0x5c) == 0) {
      *(int *)(iVar3 + 0x3c) = (int)*(short *)(iVar5 * 2 + *(int *)(iVar3 + 0x34));
    }
    goto LAB_82bdfa44;
  }
  if (iVar5 == 8) {
    sVar1 = *(short *)(*(int *)(iVar3 + 0x34) + 0x10);
    if ((*(int *)(iVar3 + 0x44) == 0) &&
       (*(int *)(iVar3 + 0x4c) = *(int *)(iVar3 + 0x3c), *(int *)(iVar3 + 0x3c) < 500)) {
      *(undefined4 *)(iVar3 + 0x4c) = 500;
    }
    *(int *)(iVar3 + 0x54) = (int)sVar1;
    *(undefined4 *)(iVar3 + 0x58) = 0;
    *(undefined4 *)(iVar3 + 0x50) = 900;
    *(undefined4 *)(iVar3 + 0x44) = 1;
    *(undefined4 *)(iVar3 + 0x48) = 0;
    local_78[0] = local_78[0] & 0xffffffff;
    func_0x82252780(iVar3 + 0x94,local_78);
    goto LAB_82bdfa44;
  }
  if (iVar5 == 9) {
    sVar1 = *(short *)(*(int *)(iVar3 + 0x34) + 0x12);
    if ((*(int *)(iVar3 + 0x44) == 0) &&
       (*(int *)(iVar3 + 0x4c) = *(int *)(iVar3 + 0x3c), *(int *)(iVar3 + 0x3c) < 500)) {
      *(undefined4 *)(iVar3 + 0x4c) = 500;
    }
    *(int *)(iVar3 + 0x54) = (int)sVar1;
    *(undefined4 *)(iVar3 + 0x58) = 0;
    *(undefined4 *)(iVar3 + 0x50) = 1000;
    *(undefined4 *)(iVar3 + 0x44) = 1;
    *(undefined4 *)(iVar3 + 0x48) = 1;
    goto LAB_82bdfa44;
  }
  if (iVar5 == 10) goto LAB_82bdfa44;
  uVar2 = param_2[3];
  uVar10 = 0xffffffffffffffff;
  local_78[0] = (ulonglong)*(short *)(iVar5 * 2 + *(int *)(iVar3 + 0x34));
  dVar15 = (double)(longlong)local_78[0];
  if (uVar2 != 0xffffffff) {
    if (DAT_8344ac98 != 0) {
      if (uVar2 == 0) {
        iVar5 = func_0x82b87848(DAT_8344ac98,0xffffffffffffffff);
LAB_82bdf8f4:
        if ((iVar5 != 2) && (uVar10 = 1, iVar5 == 3)) goto LAB_82bdf90c;
      }
      else {
        if (uVar2 == 1) {
          iVar5 = func_0x82b878c8();
          goto LAB_82bdf8f4;
        }
        if (uVar2 < 3) {
          iVar5 = func_0x82b87948();
          goto LAB_82bdf8f4;
        }
      }
      uVar10 = 0;
    }
LAB_82bdf90c:
    dVar12 = (double)func_0x82bde590(iVar3,uVar10);
    dVar15 = (double)(float)(dVar12 * dVar15);
  }
  uVar7 = (ulonglong)*(byte *)(param_2 + 4);
  if (uVar7 != 0) {
    dVar12 = 1.0;
    dVar14 = dVar12;
    if (((*(byte *)(param_2 + 4) & 1) != 0) &&
       (dVar13 = (double)func_0x82bde6a8(iVar3), dVar14 < dVar13)) {
      dVar12 = dVar13;
    }
    if (((uVar7 & 2) != 0) && (dVar13 = (double)func_0x82bde720(iVar3), dVar12 < dVar13)) {
      dVar12 = dVar13;
    }
    if (((uVar7 & 4) != 0) && (dVar13 = (double)func_0x82bde798(iVar3), dVar12 < dVar13)) {
      dVar12 = dVar13;
    }
    if (((uVar7 & 8) != 0) && (dVar12 < dVar14)) {
      dVar12 = dVar14;
    }
    if (((uVar7 & 0x10) != 0) && (dVar12 < dVar14)) {
      dVar12 = dVar14;
    }
    dVar15 = (double)(float)(dVar12 * dVar15);
  }
  if (param_2[5] != 0) {
    dVar12 = (double)func_0x82bde840(iVar3);
    dVar15 = (double)(float)(dVar12 * dVar15);
  }
  if (param_2[6] != 0) {
    dVar12 = (double)func_0x82bde910(iVar3);
    dVar15 = (double)(float)(dVar12 * dVar15);
  }
  if (param_2[7] != 0) {
    dVar12 = (double)func_0x82bde9b0(iVar3);
    dVar15 = (double)(float)(dVar12 * dVar15);
  }
  local_78[0] = (ulonglong)(int)dVar15;
  func_0x82bdde78(iVar3 + 0x3c,(int)dVar15);
LAB_82bdfa44:
  if (((DAT_8344ac84 != 0) && (iVar5 = param_2[8], iVar5 != -1)) && (param_2[2] != 0)) {
    if (param_2[1] == 8) {
      if (iVar5 == 0) {
        func_0x82b78900(DAT_8344ac84,0);
      }
      else if (iVar5 == 1) {
        func_0x82b78a28(DAT_8344ac84,0);
      }
    }
    else if (iVar5 == 0) {
      func_0x82b78878(DAT_8344ac84,*(undefined1 *)(param_2 + 9),0);
    }
    else if (iVar5 == 1) {
      func_0x82b789a8(DAT_8344ac84,*(undefined1 *)(param_2 + 9),0);
    }
  }
  *(undefined4 *)(iVar3 + 0x1c) = 0;
  func_0x8324bdb4(iVar3);
  return;
}

