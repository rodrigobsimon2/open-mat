// rea decompile_all
// name: FUN_82ca64b0
// address: 0x82ca64b0
// body: available
// range: 0x82ca64b0-0x82ca69ff inclusive
// range: 0x82ca6a50-0x82ca747b inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82ca64b0(void)

{
  short sVar1;
  int *piVar2;
  uint uVar3;
  float fVar4;
  float *pfVar5;
  ulonglong in_r0;
  int *piVar7;
  int iVar8;
  undefined8 uVar6;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  uint uVar13;
  int iVar14;
  undefined4 *puVar15;
  int iVar16;
  undefined8 *puVar17;
  longlong lVar18;
  longlong lVar19;
  undefined4 *puVar20;
  longlong lVar21;
  bool bVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar27 [16];
  undefined4 in_register_00010250;
  undefined4 in_register_00010254;
  undefined4 in_register_00010258;
  undefined4 in_vr37;
  undefined4 in_register_00010260;
  undefined4 in_register_00010264;
  undefined4 in_register_00010268;
  undefined4 in_vr38;
  undefined4 in_register_00010270;
  undefined4 in_register_00010274;
  undefined4 in_register_00010278;
  undefined4 in_vr39;
  undefined4 in_register_00010280;
  undefined4 in_register_00010284;
  undefined4 in_register_00010288;
  undefined4 in_vr40;
  undefined4 in_register_00010290;
  undefined4 in_register_00010294;
  undefined4 in_register_00010298;
  undefined4 in_vr41;
  undefined4 in_register_000102a0;
  undefined4 in_register_000102a4;
  undefined4 in_register_000102a8;
  undefined4 in_vr42;
  undefined4 in_register_000102b0;
  undefined4 in_register_000102b4;
  undefined4 in_register_000102b8;
  undefined4 in_vr43;
  undefined4 in_register_000102c0;
  undefined4 in_register_000102c4;
  undefined4 in_register_000102c8;
  undefined4 in_vr44;
  undefined4 in_register_000102d0;
  undefined4 in_register_000102d4;
  undefined4 in_register_000102d8;
  undefined4 in_vr45;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_vr48;
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  undefined4 in_register_00010320;
  undefined4 in_register_00010324;
  undefined4 in_register_00010328;
  undefined4 in_vr50;
  undefined4 in_register_00010330;
  undefined4 in_register_00010334;
  undefined4 in_register_00010338;
  undefined4 in_vr51;
  undefined4 in_register_00010340;
  undefined4 in_register_00010344;
  undefined4 in_register_00010348;
  undefined4 in_vr52;
  undefined4 in_register_00010350;
  undefined4 in_register_00010354;
  undefined4 in_register_00010358;
  undefined4 in_vr53;
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  undefined4 in_register_00010370;
  undefined4 in_register_00010374;
  undefined4 in_register_00010378;
  undefined4 in_vr55;
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  undefined1 auVar28 [16];
  undefined8 local_160;
  undefined8 local_158;
  undefined4 local_150;
  undefined4 uStack_144;
  int local_140 [4];
  undefined8 local_130;
  undefined8 local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  int local_e4;
  int local_e0 [8];
  float local_c0;
  float fStack_bc;
  float local_b8;
  float fStack_b4;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined4 local_98;
  undefined4 uStack_94;
  
  FUN_82efc8e8();
  piVar7 = (int *)FUN_82efd1b8();
  iVar8 = func_0x82b97648();
  lVar18 = 0;
  dVar26 = 0.0;
  dVar24 = 1.0;
  if (iVar8 == 0) {
    FUN_82bed8d8(piVar7[0x2ed],0);
  }
  else {
    if (piVar7[0x1bcf] != 0) {
      dVar25 = (double)(DAT_833c80f0 * DAT_8333a044);
      iVar8 = (**(code **)(*piVar7 + 0xbc))(piVar7);
      if ((iVar8 < 0) || (9 < iVar8)) {
        uVar9 = 0;
      }
      else {
        uVar9 = *(undefined4 *)((iVar8 + 0x5f) * 4 + DAT_83574a08);
      }
      func_0x82d76228(dVar25,piVar7[0x1bcf],uVar9);
    }
    if (piVar7[0x1bce] != 0) {
      func_0x82e73790();
    }
    if (piVar7[0x2ed] != 0) {
      FUN_82be2598(piVar7[0x2ed],piVar7);
    }
    if ((((piVar7[0x3bc] == 0) && (piVar7[0x3c0] == 0)) && (piVar7[0xc1e] != 0)) &&
       ((piVar7[0xc21] == -1 && (piVar7[0x2ed] != 0)))) {
      func_0x82be6c68(dVar24,dVar24,dVar26,piVar7[0x2ed],4,8,0,10,0x3c0f0);
    }
    iVar8 = piVar7[0x2f2];
    if (iVar8 != 0) {
      iVar10 = *(int *)(iVar8 + 0xbc);
      func_0x82c22490(iVar8,piVar7[0x2fd]);
      if ((piVar7[0x2ed] != 0) && (lVar21 = 0, 0 < iVar10)) {
        lVar19 = 0;
        do {
          uVar6 = (**(code **)(*(int *)piVar7[0x2f2] + 8))((int *)piVar7[0x2f2],lVar21);
          FUN_82be1fa0((ulonglong)*(uint *)(piVar7[0x2ed] + 0xf8) + lVar19,uVar6);
          lVar21 = lVar21 + 1;
          lVar19 = lVar19 + 0x20;
        } while ((int)lVar21 < iVar10);
      }
      local_e0[0] = 0;
      iVar8 = piVar7[0x2ed];
      local_f0 = 0;
      local_ec = 0;
      local_140[2] = 0;
      local_e0[2] = 0;
      local_140[3] = 0;
      local_e0[3] = 0;
      local_e8 = 0;
      local_e4 = 0;
      if (iVar8 != 0) {
        local_e0[3] = *(undefined4 *)(iVar8 + 0xdce8);
        local_e0[2] = *(undefined4 *)(iVar8 + 0xdcec);
        local_e0[0] = *(int *)(iVar8 + 0xdcf4);
      }
      if ((piVar7[0xc61] == 0) || (piVar7[0xc62] != 0)) {
        lVar21 = 0;
        puVar20 = &uStack_144;
        do {
          uVar9 = func_0x82d7d7b0(piVar7,lVar21);
          lVar21 = lVar21 + 1;
          puVar20 = puVar20 + 1;
          *puVar20 = uVar9;
        } while ((int)lVar21 < 4);
        if (dVar26 < (double)(float)piVar7[0xfd5]) {
          local_140[3] = 1;
        }
        if (dVar26 < (double)(float)piVar7[0xfd6]) {
          local_140[2] = 1;
        }
      }
      else {
        local_140[0] = 0;
        local_140[2] = 0;
        local_140[3] = 0;
      }
      local_e0[5] = 0x16;
      local_e0[4] = 0x17;
      local_e0[6] = 0xd;
      lVar21 = 0;
      local_e0[7] = 0xc;
      piVar12 = piVar7 + 0xfb0;
      dVar25 = 20.0;
      iVar8 = 0;
      do {
        if ((*(int *)((int)local_e0 + iVar8) == 0) && (*(int *)((int)local_140 + iVar8) != 0)) {
          piVar2 = (int *)piVar7[0x2fd];
          iVar10 = (**(code **)(*piVar2 + 8))
                             (piVar2,piVar2[*(int *)((int)local_e0 + iVar8 + 0x10) + 0x54]);
          *(undefined8 *)piVar12 = *(undefined8 *)(iVar10 + 0x30);
          *(undefined8 *)(piVar12 + 2) = *(undefined8 *)(iVar10 + 0x38);
        }
        else if (*(int *)((int)local_140 + iVar8) != 0) {
          piVar2 = (int *)piVar7[0x2fd];
          dVar23 = (double)(float)((double)(float)piVar7[0x48] * dVar25);
          (**(code **)(*piVar2 + 8))(piVar2,piVar2[*(int *)((int)local_e0 + iVar8 + 0x10) + 0x54]);
          local_110 = *(undefined8 *)piVar12;
          local_108 = *(undefined8 *)(piVar12 + 2);
          auVar28 = vectorSplatImmediateSignedWord128(1);
          vectorSplatImmediateSignedWord128(0);
          in_vs61 = altv207_13(in_vs32,in_vs43);
          in_vs60 = altv207_13(in_vs35,in_vs41);
          iVar10 = (int)in_r0;
          pfVar5 = (float *)(iVar10 + (int)&local_a0 & 0xfffffff0);
          *pfVar5 = in_register_000103d0 - in_register_000103c0;
          pfVar5[1] = in_register_000103d4 - in_register_000103c4;
          pfVar5[2] = in_register_000103d8 - in_register_000103c8;
          pfVar5[3] = in_vr61 - in_vr60;
          auVar27 = vectorConvertFromSignedFixedPoint128(auVar28,1);
          _local_98 = CONCAT44(local_98,local_108._4_4_);
          altv207_13(in_vs32,in_vs39);
          puVar20 = (undefined4 *)((int)&local_110 + iVar10 & 0xfffffff0);
          *puVar20 = in_register_000103a0;
          puVar20[1] = in_register_000103a4;
          puVar20[2] = in_register_000103a8;
          puVar20[3] = in_vr58;
          local_100 = CONCAT44((int)((ulonglong)local_110 >> 0x20),(float)dVar26);
          altv207_13(in_vs32,in_vs36);
          fVar4 = auVar28._0_4_ * auVar28._0_4_ + auVar28._4_4_ * auVar28._4_4_ +
                  auVar28._8_4_ * auVar28._8_4_;
          in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
          in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
          in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
          pfVar5 = (float *)((int)&local_160 + iVar10 & 0xfffffff0);
          *pfVar5 = fVar4 * auVar27._0_4_;
          pfVar5[1] = fVar4 * auVar27._4_4_;
          pfVar5[2] = fVar4 * auVar27._8_4_;
          pfVar5[3] = fVar4 * auVar27._12_4_;
          local_f8 = local_108;
          if (dVar23 < (double)local_160._0_4_) {
            *(undefined4 *)((int)local_140 + iVar8) = 0;
            func_0x82d76590(piVar7,lVar21,&local_100,&local_110,&local_a0,&local_a0,0x30);
          }
        }
        iVar8 = iVar8 + 4;
        lVar21 = lVar21 + 1;
        piVar12 = piVar12 + 4;
      } while (iVar8 < 0x10);
      local_f0 = local_140[3];
      local_ec = local_140[2];
      local_e8 = 0;
      local_e4 = local_140[0];
      func_0x82d7e290((double)(DAT_833c80f0 * DAT_8333a044),piVar7);
      func_0x82d82630(piVar7);
      func_0x82d7ee38((double)(DAT_833c80f0 * DAT_8333a044),piVar7);
      iVar8 = func_0x82ba4bd8(piVar7);
      if (iVar8 == 0) {
        lVar21 = 0;
        do {
          FUN_82be19f8(piVar7[0x2ed],lVar21,0);
          FUN_82be1a48(piVar7[0x2ed],lVar21,0);
          lVar21 = lVar21 + 1;
        } while ((int)lVar21 < 2);
      }
      func_0x82c9ac50(piVar7);
      func_0x82d4f610(piVar7);
      func_0x82d4f800(piVar7);
      if ((piVar7[0x3bc] == 0) || (piVar7[0x1b0d] != 3)) {
        iVar8 = 0x184;
        lVar21 = 3;
        do {
          *(float *)(piVar7[0x2ed] + iVar8 + -4) = (float)dVar26;
          *(float *)(piVar7[0x2ed] + iVar8) = (float)dVar26;
          *(float *)(piVar7[0x2ed] + iVar8 + 4) = (float)dVar26;
          *(float *)(piVar7[0x2ed] + iVar8 + 8) = (float)dVar26;
          *(float *)(piVar7[0x2ed] + iVar8 + 0xc) = (float)dVar26;
          *(float *)(piVar7[0x2ed] + iVar8 + 0x10) = (float)dVar26;
          *(float *)(piVar7[0x2ed] + iVar8 + 0x14) = (float)dVar26;
          *(float *)(piVar7[0x2ed] + iVar8 + 0x18) = (float)dVar26;
          *(float *)(piVar7[0x2ed] + iVar8 + 0x1c) = (float)dVar26;
          iVar8 = iVar8 + 0x24;
          lVar21 = lVar21 + -1;
        } while (lVar21 != 0);
      }
      else {
        uVar13 = 0xffffffff;
        iVar8 = 0x180;
        lVar21 = 0x1b;
        do {
          if (uVar13 < 0x14) {
            in_r0 = ZEXT48((&switchD_82ca69fc::switchdataD_82ca6a00)[uVar13]);
            switch(uVar13) {
            default:
              *(float *)(piVar7[0x2ed] + iVar8) = (float)dVar24;
              break;
            case 5:
            case 6:
            case 7:
            case 8:
            case 0xc:
            case 0xd:
              goto switchD_82ca69fc_caseD_5;
            case 0xe:
            case 0xf:
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
              *(undefined4 *)(piVar7[0x2ed] + iVar8) = 0x3dcccccd;
            }
          }
          else {
switchD_82ca69fc_caseD_5:
            *(undefined4 *)(piVar7[0x2ed] + iVar8) = 0x3d4ccccd;
          }
          lVar21 = lVar21 + -1;
          iVar8 = iVar8 + 4;
          uVar13 = uVar13 + 1;
        } while (lVar21 != 0);
      }
      func_0x82bf1100(piVar7[0x2ed],1,piVar7[0xfd4],&local_f0,1,0);
      func_0x82b9bbe0(piVar7,piVar7[0xfd4],1);
    }
  }
  func_0x82b96450((double)*(float *)(piVar7[0x1bd2] + 0x34),piVar7 + 0x1bd5);
  if (1 < piVar7[0xfc1]) {
    func_0x82d82848(piVar7);
    iVar8 = piVar7[0xfc1];
    if (iVar8 < 0x14) {
      func_0x82b5cf40(piVar7);
      if (piVar7[0xfc1] < 0x13) {
        iVar8 = piVar7[0xfc1] + 1;
        piVar7[0xfc1] = iVar8;
        if (0x12 < iVar8) {
          if (*(int *)(piVar7[0x1bb9] + 0x334) == 3) {
            uVar6 = func_0x82b9c7e8(piVar7,piVar7[0x1bb9] + 0x330);
            iVar8 = func_0x82b97330(piVar7,uVar6);
          }
          else {
            uVar6 = func_0x82b994e8();
            iVar8 = func_0x82b99578(piVar7,uVar6);
          }
          if ((iVar8 == 0) || (*(short *)(iVar8 + 4) != 2000)) {
            iVar8 = piVar7[0x1bb9];
            dVar25 = (double)(*(float *)(iVar8 + 0x1d4) + *(float *)(iVar8 + 0x1d0));
            if (dVar25 < 0.0) {
              dVar25 = dVar26;
            }
            if ((double)*(float *)(iVar8 + 0x1cc) <= dVar25) goto LAB_82ca6cf8;
          }
          piVar7[0xfc1] = 0x12;
        }
LAB_82ca6cf8:
        uVar13 = piVar7[0x2ed];
        if ((ulonglong)uVar13 != 0) {
          lVar21 = 0;
          do {
            func_0x82bf37d0((ulonglong)uVar13 + 0xbd98,lVar21,1,0);
            lVar21 = lVar21 + 1;
          } while ((int)lVar21 < 0x1b);
        }
      }
      else {
        iVar8 = piVar7[0x2ed];
        if (iVar8 != 0) {
          lVar21 = 6;
          puVar20 = (undefined4 *)(iVar8 + 0xbd94);
          do {
            puVar15 = puVar20;
            puVar15[1] = 0;
            lVar21 = lVar21 + -1;
            puVar20 = puVar15 + 1;
          } while (lVar21 != 0);
          *(undefined2 *)(puVar15 + 2) = 0;
          *(undefined1 *)((int)puVar15 + 10) = 0;
          FUN_82efca20(iVar8 + 0xbdb4,0xff,0x6c);
        }
        iVar8 = DAT_83574a08;
        if ((piVar7[0xfc4] & 0x20000000U) == 0) goto LAB_82ca6d40;
        bVar22 = DAT_83574a08 == 0;
        iVar14 = DAT_83574a08 + -1;
        iVar10 = func_0x82ed4068();
        if ((iVar10 == 0) && (iVar8 != iVar14 + (uint)bVar22)) {
          if (*(int *)(piVar7[0x1bb9] + 0x334) == 3) {
            uVar6 = func_0x82b9c7e8(piVar7,piVar7[0x1bb9] + 0x330);
            iVar8 = func_0x82b97330(piVar7,uVar6);
          }
          else {
            uVar6 = func_0x82b994e8();
            iVar8 = func_0x82b99578(piVar7,uVar6);
          }
          iVar10 = DAT_83574a08;
          if ((iVar8 == 0) || (uVar9 = 1, *(short *)(iVar8 + 4) != 2000)) {
            uVar9 = 0;
          }
          *(undefined4 *)(DAT_83574a08 + 0xac) = 1;
          *(undefined4 *)(iVar10 + 0xb0) = uVar9;
        }
        piVar7[0xfc1] = 0x14;
        piVar7[0xfc4] = piVar7[0xfc4] & 0xdfffffff;
      }
    }
    else if (iVar8 < 0x17) {
      piVar7[0xfc1] = iVar8 + 1;
    }
    else {
LAB_82ca6d40:
      piVar7[0xfc1] = 0;
      func_0x82b98e48(piVar7);
    }
  }
  iVar8 = func_0x82b97648(piVar7);
  if ((iVar8 == 0) || (piVar7[0x2f2] == 0)) goto LAB_82ca7414;
  local_158 = 0;
  local_150 = 0;
  if (*(int *)(piVar7[0x1bb9] + 0x334) == 3) {
    uVar6 = func_0x82b9c7e8(piVar7,piVar7[0x1bb9] + 0x330);
    iVar8 = func_0x82b97330(piVar7,uVar6);
  }
  else {
    uVar6 = func_0x82b994e8();
    iVar8 = func_0x82b99578(piVar7,uVar6);
  }
  if (iVar8 != 0) {
    sVar1 = *(short *)(iVar8 + 2);
    if (sVar1 == 6) {
LAB_82ca6e30:
      local_160 = 0;
      local_158 = 0;
      local_150 = 0;
    }
    else if ((((sVar1 == 7) || (sVar1 == 8)) || (sVar1 == 9)) ||
            (((sVar1 == 5 || (sVar1 == 0xe)) || (sVar1 == 0xf)))) {
      if ((sVar1 == 6) || (sVar1 == 7)) goto LAB_82ca6e30;
      if ((sVar1 == 8) || (sVar1 == 9)) {
        local_160 = 0;
        local_158 = 0;
        local_150 = 0;
      }
      else if (sVar1 == 5) {
        local_158 = CONCAT44(local_158._0_4_,1);
        local_150 = 1;
      }
    }
    else {
      local_160 = 0;
      local_158 = 0;
      local_150 = 0;
    }
  }
  *(float *)(piVar7[0x2ed] + 0xd788) = local_160._0_4_;
  *(undefined4 *)(piVar7[0x2ed] + 0xd78c) = local_160._4_4_;
  *(undefined4 *)(piVar7[0x2ed] + 0xd790) = local_158._0_4_;
  *(undefined4 *)(piVar7[0x2ed] + 0xd794) = local_158._4_4_;
  *(undefined4 *)(piVar7[0x2ed] + 0xd798) = local_150;
  if (piVar7[0x1bcb] != 0) {
    func_0x82e30508();
  }
  local_100 = *(undefined8 *)(piVar7[0x2fd] + 0x50);
  local_f8 = *(undefined8 *)(piVar7[0x2fd] + 0x58);
  if (piVar7[0x1bb7] != 0) {
    func_0x82d93188();
  }
  iVar8 = piVar7[0x2f2];
  iVar14 = *(int *)(iVar8 + 0x150) * 0x20;
  iVar10 = *(int *)(iVar8 + 0x154);
  iVar8 = *(int *)(iVar8 + 0x15c);
  FUN_82be1f18(*(int *)(piVar7[0x2ed] + 0xf4) + iVar14);
  iVar10 = iVar10 * 0x20;
  FUN_82be1f18(*(int *)(piVar7[0x2ed] + 0xf4) + iVar10);
  FUN_82bee8a8((double)(DAT_833c80f0 * DAT_8333a044),piVar7[0x2ed]);
  if (piVar7[0x1bcc] != 0) {
    func_0x82e30670();
  }
  if (piVar7[0x2f1] != 0) {
    func_0x82e17768();
  }
  (**(code **)(*(int *)piVar7[0x2fd] + 4))((int *)piVar7[0x2fd],0xffffffffffffffff);
  iVar11 = (**(code **)(*(int *)piVar7[0x2f2] + 4))((int *)piVar7[0x2f2],0xffffffffffffffff);
  altv207_13(in_vs32,in_vs57);
  altv207_13(in_vs57,in_vs59);
  altv207_13(in_vs57,in_vs60);
  altv207_13(in_vs57,in_vs61);
  puVar20 = (undefined4 *)((int)in_r0 + iVar11 & 0xfffffff0);
  *puVar20 = in_register_00010380;
  puVar20[1] = in_register_00010384;
  puVar20[2] = in_register_00010388;
  puVar20[3] = in_vr56;
  puVar20 = (undefined4 *)(iVar11 + 0x20U & 0xfffffff0);
  *puVar20 = in_register_00010360;
  puVar20[1] = in_register_00010364;
  puVar20[2] = in_register_00010368;
  puVar20[3] = in_vr54;
  puVar20 = (undefined4 *)(iVar11 + 0x30U & 0xfffffff0);
  *puVar20 = in_register_00010350;
  puVar20[1] = in_register_00010354;
  puVar20[2] = in_register_00010358;
  puVar20[3] = in_vr53;
  puVar20 = (undefined4 *)(iVar11 + 0x10U & 0xfffffff0);
  *puVar20 = in_register_00010370;
  puVar20[1] = in_register_00010374;
  puVar20[2] = in_register_00010378;
  puVar20[3] = in_vr55;
  (**(code **)(*(int *)piVar7[0x2fd] + 8))((int *)piVar7[0x2fd],0xffffffffffffffff);
  iVar11 = (**(code **)(*(int *)piVar7[0x2f2] + 8))((int *)piVar7[0x2f2],0xffffffffffffffff);
  altv207_13(in_vs32,in_vs57);
  altv207_13(in_vs57,in_vs59);
  altv207_13(in_vs57,in_vs60);
  altv207_13(in_vs57,in_vs61);
  puVar20 = (undefined4 *)(iVar11 + 0x20U & 0xfffffff0);
  *puVar20 = in_register_00010320;
  puVar20[1] = in_register_00010324;
  puVar20[2] = in_register_00010328;
  puVar20[3] = in_vr50;
  puVar20 = (undefined4 *)(iVar11 + 0x30U & 0xfffffff0);
  *puVar20 = in_register_00010310;
  puVar20[1] = in_register_00010314;
  puVar20[2] = in_register_00010318;
  puVar20[3] = in_vr49;
  puVar20 = (undefined4 *)((int)in_r0 + iVar11 & 0xfffffff0);
  *puVar20 = in_register_00010340;
  puVar20[1] = in_register_00010344;
  puVar20[2] = in_register_00010348;
  puVar20[3] = in_vr52;
  puVar20 = (undefined4 *)(iVar11 + 0x10U & 0xfffffff0);
  *puVar20 = in_register_00010330;
  puVar20[1] = in_register_00010334;
  puVar20[2] = in_register_00010338;
  puVar20[3] = in_vr51;
  iVar11 = *(int *)(piVar7[0x2f2] + 0xbc);
  local_c0 = (float)dVar26;
  fStack_bc = (float)dVar26;
  local_b8 = (float)dVar26;
  fStack_b4 = (float)dVar24;
  local_130 = CONCAT44((float)dVar26,(float)dVar26);
  local_128 = CONCAT44((float)dVar26,(float)dVar24);
  iVar16 = *(int *)(piVar7[0x2ed] + 0xf4) + iVar10;
  local_108 = *(undefined8 *)(iVar16 + 0x18);
  *(float *)(iVar16 + 0x14) = (float)dVar26;
  *(float *)(iVar16 + 0x10) = (float)dVar26;
  *(float *)(iVar16 + 0x18) = (float)dVar26;
  *(float *)(iVar16 + 0x1c) = (float)dVar24;
  uVar6 = (**(code **)(*(int *)piVar7[0x2f2] + 4))((int *)piVar7[0x2f2],0xffffffffffffffff);
  FUN_82be1fa0(&local_c0,uVar6);
  local_a8 = local_108;
  local_128 = CONCAT44(local_b8,fStack_b4);
  local_130 = CONCAT44(local_c0,fStack_bc);
  local_118 = local_108;
  FUN_82be1fe8(&local_130);
  func_0x82be3f90(&local_130,&local_130,*(int *)(piVar7[0x2ed] + 0xf8) + iVar10);
  puVar17 = (undefined8 *)(*(int *)(piVar7[0x2ed] + 0xf4) + iVar10);
  *puVar17 = local_130;
  puVar17[1] = local_128;
  puVar17[2] = local_120;
  puVar17[3] = local_118;
  puVar17 = (undefined8 *)(*(int *)(piVar7[0x2ed] + 0xf8) + iVar10);
  local_130 = *puVar17;
  local_128 = puVar17[1];
  local_118 = puVar17[3];
  FUN_82be1fe8(&local_130);
  iVar8 = iVar8 * 0x20;
  func_0x82be3f90(&local_130,&local_130,*(int *)(piVar7[0x2ed] + 0xf8) + iVar8);
  puVar17 = (undefined8 *)(*(int *)(piVar7[0x2ed] + 0xf4) + iVar8);
  *puVar17 = local_130;
  puVar17[1] = local_128;
  puVar17[2] = local_120;
  puVar17[3] = local_118;
  puVar17 = (undefined8 *)(*(int *)(piVar7[0x2ed] + 0xf8) + iVar14);
  *puVar17 = CONCAT44(local_c0,fStack_bc);
  puVar17[1] = CONCAT44(local_b8,fStack_b4);
  puVar17[2] = local_110;
  puVar17[3] = local_a8;
  FUN_82be1f18(*(int *)(piVar7[0x2ed] + 0xf4) + iVar14);
  iVar8 = (int)in_r0;
  lVar21 = 0;
  if (0 < iVar11) {
    do {
      uVar13 = *(uint *)(piVar7[0x2ed] + 0xf4);
      uVar3 = *(uint *)(piVar7[0x2ed] + 0xf8);
      uVar6 = (**(code **)(*(int *)piVar7[0x2f2] + 4))((int *)piVar7[0x2f2],lVar21);
      FUN_82be1f50((ulonglong)uVar13 + lVar18,uVar6);
      uVar6 = (**(code **)(*(int *)piVar7[0x2f2] + 8))((int *)piVar7[0x2f2],lVar21);
      FUN_82be1f50((ulonglong)uVar3 + lVar18,uVar6);
      iVar8 = (int)in_r0;
      lVar21 = lVar21 + 1;
      lVar18 = lVar18 + 0x20;
    } while ((int)lVar21 < iVar11);
  }
  func_0x82c1f040(piVar7[0x2f2],piVar7[0x2fd]);
  iVar10 = piVar7[0x2fd];
  altv207_13(in_vs32,in_vs43);
  altv207_13(in_vs32,in_vs42);
  pfVar5 = (float *)((int)&local_100 + iVar8 & 0xfffffff0);
  *pfVar5 = in_register_00010300 - in_register_000102f0;
  pfVar5[1] = in_register_00010304 - in_register_000102f4;
  pfVar5[2] = in_register_00010308 - in_register_000102f8;
  pfVar5[3] = in_vr48 - in_vr47;
  altv207_13(in_vs32,in_vs40);
  puVar20 = (undefined4 *)((int)&local_160 + iVar8 & 0xfffffff0);
  *puVar20 = in_register_000102d0;
  puVar20[1] = in_register_000102d4;
  puVar20[2] = in_register_000102d8;
  puVar20[3] = in_vr45;
  local_a0 = local_160;
  _local_98 = local_158;
  func_0x82756648(iVar10,&local_a0);
  func_0x822489e8(piVar7[0x2fd]);
  (**(code **)(*(int *)piVar7[0x2fd] + 4))((int *)piVar7[0x2fd],0xffffffffffffffff);
  iVar10 = (**(code **)(*piVar7 + 4))(piVar7,0xffffffffffffffff);
  altv207_13(in_vs32,in_vs62);
  altv207_13(in_vs62,in_vs59);
  altv207_13(in_vs62,in_vs60);
  altv207_13(in_vs62,in_vs61);
  puVar20 = (undefined4 *)(iVar8 + iVar10 & 0xfffffff0);
  *puVar20 = in_register_000102c0;
  puVar20[1] = in_register_000102c4;
  puVar20[2] = in_register_000102c8;
  puVar20[3] = in_vr44;
  puVar20 = (undefined4 *)(iVar10 + 0x10U & 0xfffffff0);
  *puVar20 = in_register_000102b0;
  puVar20[1] = in_register_000102b4;
  puVar20[2] = in_register_000102b8;
  puVar20[3] = in_vr43;
  puVar20 = (undefined4 *)(iVar10 + 0x20U & 0xfffffff0);
  *puVar20 = in_register_000102a0;
  puVar20[1] = in_register_000102a4;
  puVar20[2] = in_register_000102a8;
  puVar20[3] = in_vr42;
  puVar20 = (undefined4 *)(iVar10 + 0x30U & 0xfffffff0);
  *puVar20 = in_register_00010290;
  puVar20[1] = in_register_00010294;
  puVar20[2] = in_register_00010298;
  puVar20[3] = in_vr41;
  (**(code **)(*(int *)piVar7[0x2fd] + 8))((int *)piVar7[0x2fd],0xffffffffffffffff);
  iVar10 = (**(code **)(*piVar7 + 8))(piVar7,0xffffffffffffffff);
  altv207_13(in_vs32,in_vs62);
  altv207_13(in_vs62,in_vs59);
  altv207_13(in_vs62,in_vs60);
  altv207_13(in_vs62,in_vs61);
  puVar20 = (undefined4 *)(iVar8 + iVar10 & 0xfffffff0);
  *puVar20 = in_register_00010280;
  puVar20[1] = in_register_00010284;
  puVar20[2] = in_register_00010288;
  puVar20[3] = in_vr40;
  puVar20 = (undefined4 *)(iVar10 + 0x10U & 0xfffffff0);
  *puVar20 = in_register_00010270;
  puVar20[1] = in_register_00010274;
  puVar20[2] = in_register_00010278;
  puVar20[3] = in_vr39;
  puVar20 = (undefined4 *)(iVar10 + 0x20U & 0xfffffff0);
  *puVar20 = in_register_00010260;
  puVar20[1] = in_register_00010264;
  puVar20[2] = in_register_00010268;
  puVar20[3] = in_vr38;
  puVar20 = (undefined4 *)(iVar10 + 0x30U & 0xfffffff0);
  *puVar20 = in_register_00010250;
  puVar20[1] = in_register_00010254;
  puVar20[2] = in_register_00010258;
  puVar20[3] = in_vr37;
  if (piVar7[0x30d] != 0) {
    func_0x822395d0();
  }
  piVar7[0x1ca6] = 1;
  (**(code **)(*piVar7 + 0x10))(piVar7);
  iVar8 = (**(code **)(*piVar7 + 0x128))(piVar7);
  if (iVar8 != 0) {
    piVar12 = (int *)(**(code **)(*piVar7 + 0x128))(piVar7);
    (**(code **)(*piVar12 + 4))();
  }
LAB_82ca7414:
  if (piVar7[0x1c88] != 0) {
    func_0x82c008f0();
  }
  if (piVar7[0x1c89] != 0) {
    func_0x82c008f0();
  }
  (**(code **)(*piVar7 + 0x1d0))(piVar7);
  (**(code **)(*(int *)piVar7[0x1c8a] + 4))();
  if (piVar7[0x3b9] != 0) {
    func_0x82b69d28();
  }
  FUN_82efd204();
  return;
}

