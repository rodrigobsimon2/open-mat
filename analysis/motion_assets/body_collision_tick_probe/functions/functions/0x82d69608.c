// rea decompile_all
// name: FUN_82d69608
// address: 0x82d69608
// body: available
// range: 0x82d69608-0x82d6a143 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d69608(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  short sVar1;
  uint uVar2;
  code *pcVar3;
  float *pfVar4;
  undefined4 *puVar5;
  undefined8 in_r0;
  int *piVar7;
  int iVar8;
  undefined8 uVar6;
  int iVar9;
  int iVar10;
  int iVar11;
  longlong lVar12;
  ulonglong uVar13;
  longlong lVar14;
  int *piVar15;
  float *pfVar16;
  int iVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar25 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar26 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs52 [16];
  undefined1 in_vs54 [16];
  undefined1 in_vs55 [16];
  undefined1 in_vs62 [16];
  float in_register_00010220;
  float in_register_00010224;
  float in_register_00010228;
  undefined4 in_register_00010240;
  undefined4 in_register_00010244;
  undefined4 in_register_00010248;
  undefined4 in_vr36;
  float in_register_00010250;
  float in_register_00010254;
  float in_register_00010258;
  float in_register_00010270;
  float in_register_00010274;
  float in_register_00010278;
  float in_vr39;
  float in_register_00010280;
  float in_register_00010284;
  float in_register_00010288;
  float in_vr40;
  float in_register_000102a0;
  float in_register_000102a4;
  float in_register_000102a8;
  float in_vr42;
  float in_register_000102c0;
  undefined1 auVar27 [16];
  undefined4 in_register_000102f0;
  undefined4 in_register_000102f4;
  undefined4 in_register_000102f8;
  undefined4 in_vr47;
  float in_register_00010320;
  float in_register_00010324;
  float in_register_00010328;
  float in_vr50;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  undefined4 in_register_00010350;
  undefined4 in_register_00010354;
  undefined4 in_register_00010358;
  undefined4 in_vr53;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  float fVar28;
  float fVar30;
  float fVar31;
  float fVar32;
  undefined1 auVar29 [16];
  undefined1 auStack_200 [4];
  float local_1fc;
  float local_1f4;
  undefined8 local_1f0 [2];
  undefined1 local_1e0 [8];
  undefined8 local_1d8;
  undefined1 auStack_1d0 [12];
  float local_1c4;
  int local_1c0;
  int local_1bc;
  undefined4 local_1b8;
  int local_1b4;
  undefined4 local_1b0;
  int local_1ac;
  undefined4 local_1a8;
  int local_1a4;
  undefined4 local_1a0;
  float local_19c [3];
  undefined4 local_190;
  int local_18c;
  undefined4 local_188;
  int local_184;
  undefined4 local_180;
  int local_17c;
  undefined4 local_178;
  int local_174;
  undefined4 local_170;
  int local_16c;
  undefined4 local_168;
  int local_164;
  undefined4 local_160;
  int local_15c;
  undefined4 local_158;
  int local_154;
  undefined4 local_150;
  int local_14c;
  undefined8 local_140;
  undefined8 local_138;
  undefined1 local_130 [8];
  undefined8 local_128;
  undefined1 local_120 [8];
  undefined8 local_118;
  undefined1 auStack_110 [12];
  undefined4 local_104;
  
  FUN_82efc8d4();
  piVar7 = (int *)FUN_82efd1a0();
  iVar11 = DAT_8344ac50;
  fVar28 = (float)piVar7[0xf6b];
  dVar24 = 0.0;
  piVar7[0xf39] = 0;
  if (0.0 < fVar28) {
    piVar7[0xf5d] =
         (int)(((float)piVar7[0xf64] - (float)piVar7[0xf5d]) /
               (fVar28 / (DAT_833c80f0 * DAT_8333a044)) + (float)piVar7[0xf5d]);
    piVar7[0xf5e] =
         (int)(((float)piVar7[0xf65] - (float)piVar7[0xf5e]) /
               (fVar28 / (DAT_833c80f0 * DAT_8333a044)) + (float)piVar7[0xf5e]);
    piVar7[0xf5f] =
         (int)(((float)piVar7[0xf66] - (float)piVar7[0xf5f]) /
               (fVar28 / (DAT_833c80f0 * DAT_8333a044)) + (float)piVar7[0xf5f]);
    piVar7[0xf60] =
         (int)(((float)piVar7[0xf67] - (float)piVar7[0xf60]) /
               (fVar28 / (DAT_833c80f0 * DAT_8333a044)) + (float)piVar7[0xf60]);
    piVar7[0xf61] =
         (int)(((float)piVar7[0xf68] - (float)piVar7[0xf61]) /
               (fVar28 / (DAT_833c80f0 * DAT_8333a044)) + (float)piVar7[0xf61]);
    piVar7[0xf62] =
         (int)(((float)piVar7[0xf69] - (float)piVar7[0xf62]) /
               (fVar28 / (DAT_833c80f0 * DAT_8333a044)) + (float)piVar7[0xf62]);
    piVar7[0xf63] =
         (int)(((float)piVar7[0xf6a] - (float)piVar7[0xf63]) /
               (fVar28 / (DAT_833c80f0 * DAT_8333a044)) + (float)piVar7[0xf63]);
    fVar28 = -(DAT_833c80f0 * DAT_8333a044 - fVar28);
    piVar7[0xf6b] = (int)fVar28;
    if (fVar28 <= 0.0) {
      piVar7[0xf5d] = piVar7[0xf64];
      piVar7[0xf5e] = piVar7[0xf65];
      piVar7[0xf5f] = piVar7[0xf66];
      piVar7[0xf60] = piVar7[0xf67];
      piVar7[0xf61] = piVar7[0xf68];
      piVar7[0xf62] = piVar7[0xf69];
      piVar7[0xf63] = piVar7[0xf6a];
    }
  }
  lVar14 = 0xb;
  local_18c = piVar7[0xf60];
  local_17c = piVar7[0xf62];
  local_16c = piVar7[0xf63];
  local_19c[0] = (float)piVar7[0xf61];
  local_15c = piVar7[0xf5f];
  local_154 = piVar7[0xf5e];
  local_14c = piVar7[0xf5d];
  local_188 = 0xb;
  local_1a0 = 0xc;
  local_19c[1] = 1.82169e-44;
  local_190 = 10;
  local_180 = 0x16;
  local_178 = 0x17;
  lVar12 = 0;
  local_170 = 0x14;
  pfVar16 = local_19c;
  local_168 = 0x15;
  local_160 = 6;
  local_158 = 7;
  local_150 = 1;
  local_19c[2] = local_19c[0];
  local_184 = local_18c;
  local_174 = local_17c;
  local_164 = local_16c;
  do {
    dVar22 = (double)*pfVar16;
    if (dVar24 < dVar22) {
      iVar8 = (**(code **)(*piVar7 + 8))(piVar7,piVar7[(int)pfVar16[-1] + 0x164]);
      local_1d8 = *(undefined8 *)(iVar8 + 0x38);
      altv207_13(in_vs32,in_vs52);
      in_vs62 = altv207_13(in_vs32,in_vs55);
      altv207_13(in_vs32,in_vs37);
      iVar8 = (int)in_r0;
      pfVar4 = (float *)((uint)(auStack_110 + iVar8) & 0xfffffff0);
      *pfVar4 = in_register_000103d0 + in_register_000103f0;
      pfVar4[1] = in_register_000103d4 + in_register_000103f4;
      pfVar4[2] = in_register_000103d8 + in_register_000103f8;
      pfVar4[3] = in_vr61 + in_vr63;
      local_104 = local_1d8._4_4_;
      altv207_13(in_vs32,in_vs40);
      pfVar4 = (float *)((uint)(local_1e0 + iVar8) & 0xfffffff0);
      *pfVar4 = in_register_000103f0;
      pfVar4[1] = in_register_000103f4;
      pfVar4[2] = in_register_000103f8;
      pfVar4[3] = in_vr63;
      pfVar4 = (float *)((int)&local_1c0 + iVar8 & 0xfffffff0);
      *pfVar4 = in_register_000103f0 + in_register_000103e0;
      pfVar4[1] = in_register_000103f4 + in_register_000103e4;
      pfVar4[2] = in_register_000103f8 + in_register_000103e8;
      pfVar4[3] = in_vr63 + in_vr62;
      local_1b4 = (int)local_1d8._4_4_;
      pfVar4 = (float *)((int)&local_1c0 + iVar8 & 0xfffffff0);
      fVar28 = *pfVar4;
      fVar30 = pfVar4[1];
      fVar31 = pfVar4[2];
      fVar32 = pfVar4[3];
      pfVar4 = (float *)((int)local_1f0 + iVar8 & 0xfffffff0);
      *pfVar4 = fVar28;
      pfVar4[1] = fVar30;
      pfVar4[2] = fVar31;
      pfVar4[3] = fVar32;
      local_128 = local_1f0[1];
      iVar8 = func_0x82c06130(dVar22,iVar11,local_130,local_1f0[0],0,0,auStack_110);
      if (iVar8 != 0) {
        altv207_13(in_vs32,in_vs55);
        local_1f4 = *(float *)((int)param_3 + 0xc);
        altv207_13(in_vs32,in_vs43);
        lVar12 = lVar12 + 1;
        iVar8 = (int)in_r0;
        pfVar4 = (float *)((uint)(auStack_1d0 + iVar8) & 0xfffffff0);
        *pfVar4 = in_register_00010390 - fVar28;
        pfVar4[1] = in_register_00010394 - fVar30;
        pfVar4[2] = in_register_00010398 - fVar31;
        pfVar4[3] = in_vr57 - fVar32;
        local_1c4 = local_128._4_4_;
        in_vs55 = altv207_13(in_vs32,in_vs41);
        pfVar4 = (float *)((uint)(auStack_200 + iVar8) & 0xfffffff0);
        *pfVar4 = in_register_000103a0 + in_register_00010370;
        pfVar4[1] = in_register_000103a4 + in_register_00010374;
        pfVar4[2] = in_register_000103a8 + in_register_00010378;
        pfVar4[3] = in_vr58 + in_vr55;
        altv207_13(in_vs32,in_vs39);
        puVar5 = (undefined4 *)(iVar8 + (int)param_3 & 0xfffffff0);
        *puVar5 = in_register_00010350;
        puVar5[1] = in_register_00010354;
        puVar5[2] = in_register_00010358;
        puVar5[3] = in_vr53;
      }
    }
    lVar14 = lVar14 + -1;
    pfVar16 = pfVar16 + 2;
  } while (lVar14 != 0);
  if ((int)lVar12 != 0) {
    if (piVar7[0x1b0e] == 0) {
      if ((piVar7[0xfc1] != 0) && ((piVar7[0xfc4] & 0x10000000U) != 0)) {
        iVar8 = (**(code **)(*piVar7 + 0xbc))(piVar7);
        if ((-1 < iVar8) &&
           (((iVar8 < 10 && (iVar8 = *(int *)((iVar8 + 0x5f) * 4 + DAT_83574a08), iVar8 != 0)) &&
            (FUN_82d685f0(iVar8,param_3), *(int *)(iVar8 + 0x4214) != 0)))) {
          *(undefined4 *)(iVar8 + 0x4210) = 1;
        }
        if (piVar7[0x1085] != 0) {
          piVar7[0x1084] = 1;
        }
      }
    }
    else {
      iVar8 = (**(code **)(*piVar7 + 0xbc))(piVar7);
      if ((iVar8 < 0) || (9 < iVar8)) {
        FUN_82d685f0(0,param_3);
      }
      else {
        FUN_82d685f0(*(undefined4 *)((iVar8 + 0x5f) * 4 + DAT_83574a08),param_3);
      }
    }
  }
  piVar7[0xf39] = (uint)(lVar12 != 0);
  if (*(int *)(piVar7[0x1bb9] + 0x334) == 3) {
    uVar6 = func_0x82b9c7e8(piVar7,piVar7[0x1bb9] + 0x330);
    func_0x82b97330(piVar7,uVar6);
  }
  else {
    uVar6 = func_0x82b994e8();
    func_0x82b99578(piVar7,uVar6);
  }
  local_1ac = piVar7[0xf61];
  uVar2 = piVar7[0xf38];
  local_1bc = piVar7[0xf5d];
  local_1b8 = 7;
  local_1b4 = piVar7[0xf5e];
  local_1c0 = 1;
  uVar13 = 1;
  dVar22 = 1.0;
  piVar15 = &local_1c0;
  dVar23 = 1.7000000476837158;
  local_1b0 = 0xc;
  lVar12 = 4;
  piVar7[0xf2f] = 0;
  local_1a8 = 0xd;
  piVar7[0xf38] = 0;
  local_1a4 = local_1ac;
  do {
    iVar8 = *piVar15;
    iVar9 = (**(code **)(*piVar7 + 8))(piVar7,piVar7[iVar8 + 0x164]);
    local_1d8 = *(undefined8 *)(iVar9 + 0x38);
    in_vs52 = altv207_13(in_vs32,in_vs52);
    altv207_13(in_vs32,in_vs55);
    altv207_13(in_vs32,in_vs38);
    iVar10 = (int)in_r0;
    pfVar16 = (float *)((uint)(auStack_200 + iVar10) & 0xfffffff0);
    *pfVar16 = in_register_00010320 + in_register_00010340;
    pfVar16[1] = in_register_00010324 + in_register_00010344;
    pfVar16[2] = in_register_00010328 + in_register_00010348;
    pfVar16[3] = in_vr50 + in_vr52;
    local_1f4 = local_1d8._4_4_;
    altv207_13(in_vs32,in_vs42);
    pfVar16 = (float *)((uint)(auStack_1d0 + iVar10) & 0xfffffff0);
    *pfVar16 = in_register_000103f0 + in_register_00010330;
    pfVar16[1] = in_register_000103f4 + in_register_00010334;
    pfVar16[2] = in_register_000103f8 + in_register_00010338;
    pfVar16[3] = in_vr63 + in_vr51;
    pfVar16 = (float *)((uint)(local_1e0 + iVar10) & 0xfffffff0);
    *pfVar16 = in_register_000103f0;
    pfVar16[1] = in_register_000103f4;
    pfVar16[2] = in_register_000103f8;
    pfVar16[3] = in_vr63;
    local_1c4 = local_1d8._4_4_;
    altv207_13(in_vs32,in_vs54);
    puVar5 = (undefined4 *)((int)local_1f0 + iVar10 & 0xfffffff0);
    *puVar5 = in_register_000102f0;
    puVar5[1] = in_register_000102f4;
    puVar5[2] = in_register_000102f8;
    puVar5[3] = in_vr47;
    local_118 = local_1f0[1];
    if ((iVar8 != 7) && (piVar7[0xf2f] == 0)) {
      iVar8 = func_0x82c0a610((double)(float)piVar15[1],iVar11,local_120,local_1e0,local_1e0,
                              local_1f0[0],local_1f0[1],iVar9 + 0x30,auStack_200);
      piVar7[0xf2f] = iVar8;
    }
    dVar21 = dVar22;
    if ((uVar13 & uVar2) != 0) {
      dVar21 = dVar23;
    }
    iVar8 = func_0x82c0a640(dVar24,dVar21,iVar11,local_120);
    if (iVar8 != 0) {
      piVar7[0xf38] = piVar7[0xf38] | (uint)uVar13;
    }
    lVar12 = lVar12 + -1;
    piVar15 = piVar15 + 2;
    uVar13 = (uVar13 & 0x7fffffff) << 1 | uVar13 >> 0x1f;
  } while (lVar12 != 0);
  uVar13 = 0xffffffffffffffff;
  if (*(int *)(piVar7[0x1bb9] + 0x334) == 3) {
    uVar6 = func_0x82b9c7e8(piVar7,piVar7[0x1bb9] + 0x330);
    iVar8 = func_0x82b97330(piVar7,uVar6);
  }
  else {
    uVar6 = func_0x82b994e8();
    iVar8 = func_0x82b99578(piVar7,uVar6);
  }
  if ((iVar8 != 0) && ((*(short *)(iVar8 + 2) == 8 || (*(short *)(iVar8 + 2) == 9)))) {
    uVar13 = (ulonglong)(uint)piVar7[0x16a];
  }
  iVar10 = func_0x82c005c0(iVar11,piVar7,uVar13);
  iVar8 = (int)in_r0;
  piVar7[0xf30] = iVar10;
  dVar21 = 0.5;
  dVar23 = 3.1415927410125732;
  if (((piVar7[0xf39] != 0) && (piVar7[0xf34] != 0)) && (piVar7[0xf35] == 0)) {
    local_1f0[1] = *(undefined8 *)(piVar7 + 0x16);
    dVar18 = (double)func_0x82d67938(piVar7);
    iVar8 = (int)in_r0;
    iVar9 = 0;
    if (0 < *(int *)(iVar11 + 0x34)) {
      iVar17 = 0;
      do {
        dVar20 = (double)*(float *)(iVar11 + 0x2c);
        dVar19 = (double)func_0x8279e090(local_1f0,*(int *)(iVar11 + 0x3c) + iVar17 + 0x20);
        if (dVar19 <= dVar20) {
          dVar19 = (double)func_0x827a47f8((double)(float)(dVar18 - (double)*(float *)(*(int *)(
                                                  iVar11 + 0x3c) + iVar17)));
          dVar20 = (double)(float)(dVar18 - (double)*(float *)(*(int *)(iVar11 + 0x3c) + iVar17));
          if (dVar24 <= dVar19) {
            dVar19 = (double)func_0x827a47f8(dVar20);
          }
          else {
            dVar19 = (double)func_0x827a47f8(dVar20);
            dVar19 = -dVar19;
          }
          iVar8 = (int)in_r0;
          dVar20 = (double)(float)piVar7[0xf36];
          if (dVar20 < dVar24) {
            dVar20 = -dVar20;
            dVar19 = (double)(float)(dVar23 - dVar19);
          }
          if (dVar19 < (double)(float)(dVar20 * dVar21)) goto LAB_82d69e84;
        }
        iVar8 = (int)in_r0;
        iVar9 = iVar9 + 1;
        iVar17 = iVar17 + 0x30;
      } while (iVar9 < *(int *)(iVar11 + 0x34));
    }
    dVar19 = (double)func_0x827a47f8((double)(float)(dVar18 - (double)*(float *)(iVar10 * 0x30 +
                                                                                *(int *)(iVar11 + 
                                                  0x38))));
    dVar18 = (double)(float)(dVar18 - (double)*(float *)(iVar10 * 0x30 + *(int *)(iVar11 + 0x38)));
    if (dVar24 <= dVar19) {
      dVar18 = (double)func_0x827a47f8(dVar18);
    }
    else {
      dVar18 = (double)func_0x827a47f8(dVar18);
      dVar18 = -dVar18;
    }
    dVar19 = (double)(float)piVar7[0xf37];
    if (dVar19 < dVar24) {
      dVar19 = -dVar19;
      dVar18 = (double)(float)(dVar23 - dVar18);
    }
    if (dVar18 < (double)(float)(dVar19 * dVar21)) {
LAB_82d69e84:
      piVar7[0xf35] = 1;
    }
  }
  if (*(int *)(piVar7[0x1bb9] + 0x334) == 3) {
    uVar6 = func_0x82b9c7e8(piVar7,piVar7[0x1bb9] + 0x330);
    iVar11 = func_0x82b97330(piVar7,uVar6);
  }
  else {
    uVar6 = func_0x82b994e8();
    iVar11 = func_0x82b99578(piVar7,uVar6);
  }
  piVar7[0x1d0d] = 0;
  iVar10 = DAT_8344ac50;
  if ((iVar11 != 0) &&
     ((((sVar1 = *(short *)(iVar11 + 2), sVar1 == 8 || (sVar1 == 9)) && (sVar1 != 9)) ||
      (sVar1 == 5)))) {
    iVar11 = (**(code **)(*piVar7 + 8))(piVar7,piVar7[0x16a]);
    local_140 = *(undefined8 *)(iVar11 + 0x30);
    local_138 = *(undefined8 *)(iVar11 + 0x38);
    dVar18 = (double)func_0x82c06598(dVar24,iVar10,&local_140);
    iVar11 = func_0x82c005c0(iVar10,piVar7,piVar7[0x16a]);
    iVar11 = func_0x82c00480((double)*(float *)(iVar11 * 0x30 + *(int *)(iVar10 + 0x38)),auStack_200
                            );
    auVar27 = vectorSplatImmediateSignedWord128(1);
    local_1f0[1] = *(undefined8 *)(iVar11 + 8);
    vectorSplatImmediateSignedWord128(0);
    auVar29 = vectorConvertFromSignedFixedPoint128(auVar27,1);
    altv300_21(in_vs32,in_vs42);
    altv207_13(in_vs32,in_vs40);
    fVar28 = in_register_000103f0 * in_register_000103f0 +
             in_register_000103f4 * in_register_000103f4 +
             in_register_000103f8 * in_register_000103f8;
    pcVar3 = *(code **)(*piVar7 + 8);
    iVar11 = piVar7[0x169];
    auVar27 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
    vectorConditionalSelect(auVar27,in_vs43,in_vs41);
    pfVar16 = (float *)((uint)(auStack_200 + iVar8) & 0xfffffff0);
    *pfVar16 = fVar28 * auVar29._0_4_;
    pfVar16[1] = fVar28 * auVar29._4_4_;
    pfVar16[2] = fVar28 * auVar29._8_4_;
    pfVar16[3] = fVar28 * auVar29._12_4_;
    local_1f4 = (float)dVar24;
    auVar26 = altv207_13(auVar27,in_vs62);
    pfVar16 = (float *)((uint)(auStack_1d0 + iVar8) & 0xfffffff0);
    *pfVar16 = in_register_000102a0 * in_register_000102c0;
    pfVar16[1] = in_register_000102a4 * in_register_000102c0;
    pfVar16[2] = in_register_000102a8 * in_register_000102c0;
    pfVar16[3] = in_vr42 * in_register_000102c0;
    local_1c4 = (float)dVar24;
    iVar11 = (*pcVar3)(piVar7,iVar11);
    uVar6 = *(undefined8 *)(iVar11 + 0x30);
    local_1f0[1] = *(undefined8 *)(iVar11 + 0x38);
    auVar25 = altv207_13(auVar27,in_vs41);
    altv207_13(auVar27,in_vs41);
    altv207_13(auVar27,auVar25);
    pfVar16 = (float *)((uint)(auStack_200 + iVar8) & 0xfffffff0);
    *pfVar16 = in_register_00010280 - in_register_00010270;
    pfVar16[1] = in_register_00010284 - in_register_00010274;
    pfVar16[2] = in_register_00010288 - in_register_00010278;
    pfVar16[3] = in_vr40 - in_vr39;
    altv207_13(auVar27,in_vs38);
    puVar5 = (undefined4 *)((uint)(auStack_200 + iVar8) & 0xfffffff0);
    *puVar5 = in_register_00010240;
    puVar5[1] = in_register_00010244;
    puVar5[2] = in_register_00010248;
    puVar5[3] = in_vr36;
    local_1fc = (float)dVar24;
    altv207_13(auVar27,in_vs35);
    fVar28 = in_register_000103f0 * in_register_000103f0 +
             in_register_000103f4 * in_register_000103f4 +
             in_register_000103f8 * in_register_000103f8;
    auVar27 = vectorMultiplyAddFloatingPoint(auVar27,auVar26,auVar27);
    vectorConditionalSelect(auVar27,in_vs43,in_vs41);
    pfVar16 = (float *)((uint)(auStack_200 + iVar8) & 0xfffffff0);
    *pfVar16 = fVar28 * auVar29._0_4_;
    pfVar16[1] = fVar28 * auVar29._4_4_;
    pfVar16[2] = fVar28 * auVar29._8_4_;
    pfVar16[3] = fVar28 * auVar29._12_4_;
    local_1f4 = (float)dVar24;
    altv207_13(auVar27,auVar26);
    fVar28 = in_register_00010220 * in_register_00010250 +
             in_register_00010224 * in_register_00010254 +
             in_register_00010228 * in_register_00010258;
    pfVar16 = (float *)(iVar8 + (int)local_1f0 & 0xfffffff0);
    *pfVar16 = fVar28;
    pfVar16[1] = fVar28;
    pfVar16[2] = fVar28;
    pfVar16[3] = fVar28;
    local_1f0[0]._0_4_ = (float)((ulonglong)uVar6 >> 0x20);
    if (ABS((double)local_1f0[0]._0_4_) < dVar22) {
      dVar24 = (double)FUN_82efd428(auStack_200,auStack_200,local_1f0,auStack_200,auStack_200,
                                    local_1f0,auStack_1d0,auStack_200);
      dVar23 = (double)(float)dVar24;
    }
    else if (dVar24 < (double)local_1f0[0]._0_4_) {
      dVar23 = dVar24;
    }
    if ((dVar18 <= (double)DAT_8333b6f8) &&
       ((float)(dVar23 * 57.2957763671875) < (float)((double)DAT_8333b6f4 * dVar21))) {
      piVar7[0x1d0d] = 1;
    }
  }
  FUN_82efd1ec();
  return;
}

