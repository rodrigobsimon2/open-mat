// rea decompile_all
// name: FUN_82bec6e0
// address: 0x82bec6e0
// body: available
// range: 0x82bec6e0-0x82bed01b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void FUN_82bec6e0(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined8 uVar10;
  uint *puVar11;
  uint uVar12;
  undefined8 in_r0;
  int iVar13;
  uint *puVar14;
  undefined4 *puVar15;
  int iVar16;
  float *pfVar17;
  ulonglong uVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  ulonglong uVar23;
  double dVar24;
  double dVar25;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined4 in_register_00010350;
  undefined4 in_register_00010354;
  undefined4 in_register_00010358;
  undefined4 in_vr53;
  uint in_register_00010370;
  uint in_register_00010374;
  uint in_register_00010378;
  uint in_vr55;
  undefined1 auVar26 [16];
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  undefined1 in_vr62 [16];
  float fVar27;
  float fVar28;
  float fVar29;
  undefined1 in_vr63 [16];
  float fVar30;
  undefined4 local_1f0;
  int local_1ec;
  uint local_1e8;
  int local_1e0 [10];
  undefined1 local_1b8;
  undefined1 local_1b7;
  int local_1b4;
  uint local_1b0;
  uint local_1ac;
  int local_1a0 [10];
  undefined1 local_178;
  undefined1 local_177;
  int local_174;
  uint local_170;
  uint local_16c;
  int local_168 [2];
  undefined1 auStack_160 [16];
  undefined1 auStack_150 [16];
  undefined1 auStack_140 [16];
  undefined4 local_130;
  undefined4 uStack_12c;
  undefined4 local_128;
  undefined4 uStack_124;
  undefined1 auStack_120 [16];
  undefined1 auStack_110 [16];
  undefined1 auStack_100 [16];
  undefined1 auStack_f0 [24];
  undefined4 local_d8;
  float fStack_d4;
  undefined4 local_c8;
  float fStack_c4;
  undefined1 auStack_c0 [16];
  undefined1 auStack_b0 [16];
  undefined1 auStack_a0 [16];
  undefined8 local_90;
  undefined8 local_88;
  
  iVar13 = FUN_82efc8e8();
  if (((*(int *)(iVar13 + 0x104) != 0) && (*(int *)(iVar13 + 0x108) != 0)) &&
     (*(int *)(iVar13 + 0x10c) != 0)) {
    iVar16 = *(int *)(*(int *)(iVar13 + 0xe8) + 0xbc) << 5;
    func_0x827a4840(*(undefined4 *)(iVar13 + 0xf4),*(int *)(iVar13 + 0x108),iVar16);
    func_0x827a4840(*(undefined4 *)(iVar13 + 0xf8),*(undefined4 *)(iVar13 + 0x10c),iVar16);
    return;
  }
  local_1a0[0] = *(int *)(iVar13 + 0x24);
  local_174 = 0;
  local_1a0[3] = 0x80000000;
  local_1a0[6] = 0x80000000;
  local_1a0[9] = 0x80000000;
  local_170 = 0;
  local_16c = 0x80000000;
  local_1a0[1] = 0;
  local_1a0[2] = 0;
  local_1a0[4] = 0;
  local_1a0[5] = 0;
  local_1a0[7] = 0;
  local_1a0[8] = 0;
  local_178 = 0;
  local_177 = 0;
  iVar16 = *(int *)(local_1a0[0] + 0x1c);
  uVar2 = iVar16 + 3U & 0xfffffffc;
  if (0 < (int)uVar2) {
    func_0x824b39d0(0xffffffff8327bccc,local_1a0 + 4,uVar2,0x30);
  }
  if ((int)(local_1a0[3] & 0x3fffffffU) < (int)uVar2) {
    func_0x824b39d0(0xffffffff8327bccc,local_1a0 + 1,uVar2,0x30);
  }
  if ((int)(local_1a0[9] & 0x3fffffffU) < (int)uVar2) {
    func_0x824b39d0(0xffffffff8327bccc,local_1a0 + 7,uVar2,4);
  }
  if ((int)(local_1a0[6] & 0x3fffffffU) < iVar16) {
    iVar21 = (local_1a0[6] & 0x3fffffffU) << 1;
    if (iVar21 <= iVar16) {
      iVar21 = iVar16;
    }
    func_0x824b39d0(0xffffffff8327bccc,local_1a0 + 4,iVar21,0x30);
  }
  local_1a0[5] = iVar16;
  if ((int)(local_1a0[3] & 0x3fffffffU) < iVar16) {
    iVar21 = (local_1a0[3] & 0x3fffffffU) << 1;
    if (iVar21 <= iVar16) {
      iVar21 = iVar16;
    }
    func_0x824b39d0(0xffffffff8327bccc,local_1a0 + 1,iVar21,0x30);
  }
  local_1a0[2] = iVar16;
  if ((int)(local_1a0[9] & 0x3fffffffU) < iVar16) {
    iVar21 = (local_1a0[9] & 0x3fffffffU) << 1;
    if (iVar21 <= iVar16) {
      iVar21 = iVar16;
    }
    func_0x824b39d0(0xffffffff8327bccc,local_1a0 + 7,iVar21,4);
  }
  uVar2 = *(uint *)(local_1a0[0] + 0x40);
  uVar23 = (ulonglong)uVar2;
  uVar18 = uVar23 + 3 & 0xfffffffc;
  local_1a0[8] = iVar16;
  if ((int)(local_16c & 0x3fffffff) < (int)uVar18) {
    func_0x824b39d0(0xffffffff8327bccc,&local_174,uVar18,4);
  }
  if ((int)(local_16c & 0x3fffffff) < (int)uVar2) {
    uVar18 = ((ulonglong)local_16c & 0x3fffffff) << 1;
    if ((int)uVar18 <= (int)uVar2) {
      uVar18 = uVar23;
    }
    func_0x824b39d0(0xffffffff8327bccc,&local_174,uVar18,4);
  }
  uVar23 = uVar23 - local_170;
  if (0 < (longlong)uVar23) {
    puVar15 = (undefined4 *)(local_170 * 4 + local_174 + -4);
    uVar18 = uVar23 & 0xffffffff;
    while (uVar18 != 0) {
      puVar15 = puVar15 + 1;
      *puVar15 = 0;
      uVar23 = uVar23 - 1;
      uVar18 = uVar23;
    }
  }
  local_1e0[0] = *(int *)(iVar13 + 0x28);
  local_1e0[1] = 0;
  local_1e0[4] = 0;
  local_1e0[5] = 0;
  local_1e0[7] = 0;
  local_1b0 = 0;
  local_1e0[8] = 0;
  local_1e0[3] = 0x80000000;
  local_1b8 = 0;
  local_1e0[6] = 0x80000000;
  local_1b7 = 0;
  local_1e0[9] = 0x80000000;
  local_1b4 = 0;
  local_1ac = 0x80000000;
  local_1e0[2] = 0;
  iVar16 = *(int *)(local_1e0[0] + 0x1c);
  uVar12 = iVar16 + 3U & 0xfffffffc;
  local_170 = uVar2;
  if (0 < (int)uVar12) {
    func_0x824b39d0(0xffffffff8327bccc,local_1e0 + 4,uVar12,0x30);
  }
  if ((int)(local_1e0[3] & 0x3fffffffU) < (int)uVar12) {
    func_0x824b39d0(0xffffffff8327bccc,local_1e0 + 1,uVar12,0x30);
  }
  if ((int)(local_1e0[9] & 0x3fffffffU) < (int)uVar12) {
    func_0x824b39d0(0xffffffff8327bccc,local_1e0 + 7,uVar12,4);
  }
  if ((int)(local_1e0[6] & 0x3fffffffU) < iVar16) {
    iVar21 = (local_1e0[6] & 0x3fffffffU) << 1;
    if (iVar21 <= iVar16) {
      iVar21 = iVar16;
    }
    func_0x824b39d0(0xffffffff8327bccc,local_1e0 + 4,iVar21,0x30);
  }
  local_1e0[5] = iVar16;
  if ((int)(local_1e0[3] & 0x3fffffffU) < iVar16) {
    iVar21 = (local_1e0[3] & 0x3fffffffU) << 1;
    if (iVar21 <= iVar16) {
      iVar21 = iVar16;
    }
    func_0x824b39d0(0xffffffff8327bccc,local_1e0 + 1,iVar21,0x30);
  }
  local_1e0[2] = iVar16;
  if ((int)(local_1e0[9] & 0x3fffffffU) < iVar16) {
    iVar21 = (local_1e0[9] & 0x3fffffffU) << 1;
    if (iVar21 <= iVar16) {
      iVar21 = iVar16;
    }
    func_0x824b39d0(0xffffffff8327bccc,local_1e0 + 7,iVar21,4);
  }
  uVar2 = *(uint *)(local_1e0[0] + 0x40);
  uVar23 = (ulonglong)uVar2;
  uVar18 = uVar23 + 3 & 0xfffffffc;
  local_1e0[8] = iVar16;
  if ((int)(local_1ac & 0x3fffffff) < (int)uVar18) {
    func_0x824b39d0(0xffffffff8327bccc,&local_1b4,uVar18,4);
  }
  if ((int)(local_1ac & 0x3fffffff) < (int)uVar2) {
    uVar18 = ((ulonglong)local_1ac & 0x3fffffff) << 1;
    if ((int)uVar18 <= (int)uVar2) {
      uVar18 = uVar23;
    }
    func_0x824b39d0(0xffffffff8327bccc,&local_1b4,uVar18,4);
  }
  uVar23 = uVar23 - local_1b0;
  if (0 < (longlong)uVar23) {
    puVar15 = (undefined4 *)(local_1b0 * 4 + local_1b4 + -4);
    uVar18 = uVar23 & 0xffffffff;
    while (uVar18 != 0) {
      puVar15 = puVar15 + 1;
      *puVar15 = 0;
      uVar23 = uVar23 - 1;
      uVar18 = uVar23;
    }
  }
  iVar16 = *(int *)(*(int *)(iVar13 + 0x28) + 0x1c);
  local_1f0 = 0;
  local_1ec = 0;
  local_1e8 = 0x80000000;
  local_1b0 = uVar2;
  if (iVar16 == 0) {
    local_1f0 = 0;
  }
  else {
    local_168[0] = iVar16 * 0x30;
    local_1f0 = (**(code **)(PTR_DAT_8327bccc + 0xc))(0xffffffff8327bccc,local_168);
    local_1e8 = local_168[0] / 0x30;
    if (local_1e8 != 0) goto LAB_82becb90;
  }
  local_1e8 = 0x80000000;
LAB_82becb90:
  local_1ec = iVar16;
  func_0x82649a60(*(undefined4 *)(iVar13 + 0xc));
  func_0x8262bd78(local_1e0,&local_1f0);
  func_0x8262c928(local_1e0);
  func_0x82be9818(iVar13,local_1e0);
  func_0x8262c048(local_1a0);
  func_0x826192e0(*(undefined4 *)(iVar13 + 0x2c),local_1e0,local_1a0,2);
  func_0x8262c340(local_1a0);
  puVar14 = (uint *)func_0x8262cb78(local_1a0);
  iVar16 = (int)in_r0;
  iVar21 = 0;
  uVar2 = *(uint *)(*(int *)(iVar13 + 0xe8) + 0xbc);
  uVar18 = (ulonglong)uVar2;
  dVar25 = 0.0;
  if (0 < (int)uVar2) {
    iVar22 = 0;
    iVar19 = 0;
    iVar20 = 0;
    dVar24 = 1.0;
    do {
      sVar1 = *(short *)(iVar20 + *(int *)(iVar13 + 0xf0));
      if ((iVar21 < 0) || (*(int *)(*(int *)(iVar13 + 0xe8) + 0xbc) <= iVar21)) {
        iVar16 = 0;
      }
      else {
        iVar16 = *(int *)(*(int *)(iVar13 + 0xe8) + 0xb8) + iVar19;
      }
      iVar16 = *(int *)(iVar16 + 0x30);
      if (sVar1 == -1) {
        iVar3 = *(int *)(iVar13 + 0xf8);
        if (iVar16 == -1) {
          pfVar17 = (float *)(iVar22 + iVar3);
          *pfVar17 = (float)dVar25;
          pfVar17[1] = (float)dVar25;
          pfVar17[2] = (float)dVar25;
          pfVar17[3] = (float)dVar24;
          pfVar17[6] = (float)dVar25;
          pfVar17[5] = (float)dVar25;
          pfVar17[4] = (float)dVar25;
          pfVar17[7] = (float)dVar24;
        }
        else {
          func_0x82be3f90(iVar3 + iVar22,iVar16 * 0x20 + iVar3,*(int *)(iVar13 + 0xf4) + iVar22);
        }
      }
      else {
        if (iVar16 == -1) {
          in_vr63 = vectorSplatImmediateSignedWord128(0);
          in_vr62 = vectorUnpackD3D128(in_vr63,4);
          in_register_000103c0 = in_vr62._8_4_;
          in_register_000103c4 = in_vr62._12_4_;
          iVar16 = (int)in_r0;
          uVar10 = in_vr62._8_8_;
          auVar9._0_8_ = uVar10;
          auVar9._8_4_ = in_register_000103c4;
          auVar9._12_4_ = in_register_000103c4;
          *(undefined1 (*) [16])((uint)(auStack_160 + iVar16) & 0xfffffff0) = auVar9;
          auVar8._0_8_ = uVar10;
          auVar8._8_4_ = in_register_000103c4;
          auVar8._12_4_ = in_register_000103c0;
          *(undefined1 (*) [16])((uint)(auStack_150 + iVar16) & 0xfffffff0) = auVar8;
          auVar7._0_8_ = uVar10;
          auVar7._8_4_ = in_register_000103c4;
          auVar7._12_4_ = in_register_000103c0;
          *(undefined1 (*) [16])((uint)(auStack_140 + iVar16) & 0xfffffff0) = auVar7;
          auVar26._0_8_ = uVar10;
          auVar26._8_4_ = in_register_000103c4;
          auVar26._12_4_ = in_register_000103c0;
          *(undefined1 (*) [16])((int)&local_130 + iVar16 & 0xfffffff0) = auVar26;
          in_register_000103c8 = in_register_000103c4;
          in_vr60 = in_register_000103c0;
          in_register_000103d0 = in_register_000103c0;
          in_register_000103d4 = in_register_000103c4;
          in_register_000103d8 = in_register_000103c4;
          in_vr61 = in_register_000103c4;
        }
        else {
          iVar16 = iVar16 * 0x20 + *(int *)(iVar13 + 0xf8);
          func_0x827a3bb8(iVar16,auStack_160);
          local_130 = *(undefined4 *)(iVar16 + 0x10);
          uStack_12c = *(undefined4 *)(iVar16 + 0x14);
          local_128 = *(undefined4 *)(iVar16 + 0x18);
        }
        func_0x824b47d8(((longlong)sVar1 + ((longlong)sVar1 & 0x7fffffffU) * 2 & 0xfffffff) * 0x10 +
                        (ulonglong)*puVar14,auStack_c0);
        auVar26 = vectorSplatImmediateSignedWord128(0xff);
        altv207_13(in_vs32,in_vs42);
        altv207_13(in_vs32,in_vs41);
        puVar15 = (undefined4 *)((uint)(auStack_a0 + (int)in_r0) & 0xfffffff0);
        *puVar15 = in_register_00010350;
        puVar15[1] = in_register_00010354;
        puVar15[2] = in_register_00010358;
        puVar15[3] = in_vr53;
        puVar11 = (uint *)((uint)(auStack_b0 + (int)in_r0) & 0xfffffff0);
        *puVar11 = in_register_00010370 ^ auVar26._0_4_ << (uint)(auVar26[3] & 0x1f);
        puVar11[1] = in_register_00010374 ^ auVar26._4_4_ << (uint)(auVar26[7] & 0x1f);
        puVar11[2] = in_register_00010378 ^ auVar26._8_4_ << (uint)(auVar26[0xb] & 0x1f);
        puVar11[3] = in_vr55 ^ auVar26._12_4_ << (uint)(auVar26[0xf] & 0x1f);
        func_0x8279e918(auStack_160,auStack_160);
        func_0x82221ea8(auStack_160,auStack_160,auStack_c0);
        iVar16 = *(int *)(iVar13 + 0xf4) + iVar22;
        func_0x827a3f78(iVar16,auStack_160);
        *(ulonglong *)(iVar16 + 0x10) = CONCAT44(local_130,uStack_12c);
        *(ulonglong *)(iVar16 + 0x18) = CONCAT44(local_128,uStack_124);
        iVar16 = iVar22 + *(int *)(iVar13 + 0xf8);
        func_0x827a3f78(iVar16,auStack_c0);
        *(undefined8 *)(iVar16 + 0x10) = local_90;
        *(undefined8 *)(iVar16 + 0x18) = local_88;
      }
      iVar16 = (int)in_r0;
      iVar21 = iVar21 + 1;
      iVar20 = iVar20 + 2;
      iVar19 = iVar19 + 0x50;
      iVar22 = iVar22 + 0x20;
    } while (iVar21 < (int)uVar2);
  }
  auVar26 = vectorSplatImmediateSignedWord128(0);
  auVar26 = vectorUnpackD3D128(auVar26,4);
  uVar4 = auVar26._12_4_;
  uVar5 = auVar26._0_4_;
  uVar6 = auVar26._8_4_;
  puVar15 = (undefined4 *)((uint)(auStack_120 + iVar16) & 0xfffffff0);
  *puVar15 = uVar4;
  puVar15[1] = uVar5;
  puVar15[2] = uVar4;
  puVar15[3] = uVar4;
  puVar15 = (undefined4 *)((uint)(auStack_110 + iVar16) & 0xfffffff0);
  *puVar15 = uVar4;
  puVar15[1] = uVar5;
  puVar15[2] = uVar4;
  puVar15[3] = uVar6;
  puVar15 = (undefined4 *)((uint)(auStack_100 + iVar16) & 0xfffffff0);
  *puVar15 = uVar4;
  puVar15[1] = uVar5;
  puVar15[2] = uVar4;
  puVar15[3] = uVar6;
  puVar15 = (undefined4 *)((uint)(auStack_f0 + iVar16) & 0xfffffff0);
  *puVar15 = uVar4;
  puVar15[1] = uVar5;
  puVar15[2] = uVar4;
  puVar15[3] = uVar6;
  func_0x8279e868(0x4059000000000000,auStack_120);
  if (0 < (int)uVar2) {
    iVar21 = 0;
    do {
      iVar19 = *(int *)(iVar13 + 0xf4) + iVar21;
      altv207_13(in_vs32,in_vs38);
      altv207_13(in_vs32,in_vs37);
      altv207_13(in_vs32,in_vs36);
      altv207_13(in_vs32,in_vs35);
      fVar27 = in_vr63._0_4_;
      fVar28 = in_vr63._4_4_;
      fVar29 = in_vr63._8_4_;
      fVar30 = in_vr63._12_4_;
      _local_d8 = CONCAT44((int)((ulonglong)*(undefined8 *)(iVar19 + 0x18) >> 0x20),(float)dVar25);
      altv207_13(in_vs32,in_vs38);
      uVar18 = uVar18 - 1;
      pfVar17 = (float *)(iVar16 + iVar19 + 0x10 & 0xfffffff0);
      *pfVar17 = fVar27 * fVar27 + fVar28 * in_register_000103d0 + fVar29 * in_vr62._0_4_ +
                 fVar30 * in_register_000103c0;
      pfVar17[1] = fVar27 * fVar28 + fVar28 * in_register_000103d4 + fVar29 * in_vr62._4_4_ +
                   fVar30 * in_register_000103c4;
      pfVar17[2] = fVar27 * fVar29 + fVar28 * in_register_000103d8 + fVar29 * in_vr62._8_4_ +
                   fVar30 * in_register_000103c8;
      pfVar17[3] = fVar27 * fVar30 + fVar28 * in_vr61 + fVar29 * in_vr62._12_4_ + fVar30 * in_vr60;
      altv207_13(in_vs32,in_vs37);
      iVar19 = iVar21 + *(int *)(iVar13 + 0xf8);
      auVar26 = altv207_13(in_vs32,in_vs36);
      altv207_13(in_vs32,in_vs35);
      altv207_13(in_vs32,in_vs39);
      _local_c8 = CONCAT44((int)((ulonglong)*(undefined8 *)(iVar19 + 0x18) >> 0x20),(float)dVar25);
      altv207_13(in_vs32,auVar26);
      iVar21 = iVar21 + 0x20;
      pfVar17 = (float *)(iVar16 + iVar19 + 0x10 & 0xfffffff0);
      *pfVar17 = fVar27 * fVar27 + fVar28 * in_register_000103d0 + fVar29 * in_vr62._0_4_ +
                 fVar30 * in_register_000103c0;
      pfVar17[1] = fVar27 * fVar28 + fVar28 * in_register_000103d4 + fVar29 * in_vr62._4_4_ +
                   fVar30 * in_register_000103c4;
      pfVar17[2] = fVar27 * fVar29 + fVar28 * in_register_000103d8 + fVar29 * in_vr62._8_4_ +
                   fVar30 * in_register_000103c8;
      pfVar17[3] = fVar27 * fVar30 + fVar28 * in_vr61 + fVar29 * in_vr62._12_4_ + fVar30 * in_vr60;
    } while (uVar18 != 0);
  }
  if ((*(int *)(iVar13 + 0x108) != 0) && (*(int *)(iVar13 + 0x10c) != 0)) {
    func_0x827a4840(*(int *)(iVar13 + 0x108),*(undefined4 *)(iVar13 + 0xf4),uVar2 << 5);
    func_0x827a4840(*(undefined4 *)(iVar13 + 0x10c),*(undefined4 *)(iVar13 + 0xf8),uVar2 << 5);
    *(undefined4 *)(iVar13 + 0x104) = 1;
  }
  local_1ec = 0;
  if ((local_1e8 & 0x80000000) == 0) {
    (**(code **)(PTR_DAT_8327bccc + 0x10))
              (0xffffffff8327bccc,local_1f0,
               ((local_1e8 & 0x3fffffff) + (local_1e8 & 0x3fffffff) * 2) * 0x10);
  }
  local_1f0 = 0;
  local_1e8 = 0x80000000;
  func_0x8273a730(local_1e0);
  func_0x8273a730(local_1a0);
  return;
}

