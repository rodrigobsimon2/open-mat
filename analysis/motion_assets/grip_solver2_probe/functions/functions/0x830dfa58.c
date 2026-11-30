// rea decompile_all
// name: FUN_830dfa58
// address: 0x830dfa58
// body: available
// range: 0x830dfa58-0x830e11e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 3ef092077fb0faf72140051974fd7cfdfa70b1bfe280e54746b89dafc823f5e2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver2_probe/seeds.tsv (sha256 3af75285fb61eb6e716716d36bdf506bef232449fa05d1256926125e07d3e96e: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_830dfa58(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  short *psVar12;
  int *piVar13;
  float *pfVar14;
  uint uVar15;
  undefined4 *puVar16;
  undefined1 auVar17 [12];
  undefined1 auVar18 [12];
  undefined1 auVar19 [12];
  undefined1 auVar20 [12];
  int iVar21;
  float *pfVar22;
  float *pfVar23;
  int iVar24;
  int iVar25;
  undefined8 in_r0;
  ulonglong uVar26;
  undefined1 *puVar27;
  int iVar28;
  int iVar29;
  longlong lVar30;
  ulonglong uVar31;
  longlong lVar32;
  int *in_r13;
  int *piVar33;
  ushort *puVar34;
  int *piVar35;
  longlong lVar36;
  longlong lVar37;
  longlong lVar38;
  int iVar40;
  longlong lVar39;
  double dVar41;
  double dVar42;
  undefined1 in_vs32 [16];
  undefined1 auVar43 [16];
  undefined1 in_vs33 [16];
  undefined1 in_vs34 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 auVar44 [16];
  undefined1 auVar45 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar46 [16];
  undefined1 in_vs47 [16];
  undefined1 in_vs49 [16];
  undefined1 in_vs51 [16];
  undefined1 in_vs52 [16];
  undefined1 in_vs53 [16];
  undefined1 in_vs54 [16];
  undefined1 in_vs55 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 in_vs63 [16];
  float fVar47;
  float fVar49;
  float fVar50;
  undefined4 uVar51;
  float fVar52;
  undefined4 uVar53;
  undefined1 auVar48 [16];
  undefined4 uVar54;
  undefined4 uVar55;
  undefined1 in_vr2 [16];
  undefined1 auVar56 [16];
  undefined1 auVar57 [16];
  float fVar59;
  float fVar60;
  float fVar61;
  undefined1 auVar62 [16];
  undefined1 auVar63 [16];
  undefined1 auVar65 [16];
  undefined1 auVar66 [16];
  undefined1 in_vr8 [16];
  undefined1 auVar68 [16];
  undefined1 auVar70 [16];
  undefined1 auVar72 [16];
  undefined1 auVar73 [16];
  undefined1 auVar75 [16];
  undefined1 auVar76 [16];
  float in_register_00010094;
  float in_register_00010098;
  undefined1 in_vr10 [16];
  undefined1 auVar78 [16];
  undefined1 auVar79 [16];
  undefined1 auVar81 [16];
  undefined1 auVar82 [16];
  undefined1 auVar84 [16];
  float fVar86;
  float fVar88;
  float fVar89;
  undefined1 in_vr11 [16];
  undefined1 auVar87 [16];
  float fVar90;
  float fVar94;
  float fVar95;
  undefined1 auVar91 [16];
  undefined1 auVar92 [16];
  undefined1 auVar93 [16];
  float fVar96;
  undefined4 uVar114;
  undefined4 uVar115;
  undefined1 auVar97 [16];
  undefined1 auVar99 [16];
  undefined1 auVar100 [16];
  undefined1 auVar102 [16];
  undefined1 auVar104 [16];
  undefined1 auVar106 [16];
  undefined1 auVar108 [16];
  undefined1 auVar110 [16];
  undefined1 auVar112 [16];
  undefined4 uVar116;
  float in_register_00010100;
  float in_register_00010104;
  float in_register_00010108;
  float in_vr16;
  float in_register_00010110;
  float in_register_00010114;
  float in_register_00010118;
  float in_vr17;
  float in_register_00010120;
  float in_register_00010124;
  float in_register_00010128;
  float in_vr18;
  undefined1 in_vr20 [16];
  undefined8 uVar122;
  undefined1 auVar117 [16];
  undefined1 auVar118 [16];
  undefined1 auVar120 [16];
  float in_register_00010150;
  float in_register_00010154;
  float in_register_00010158;
  float in_vr21;
  float in_register_00010160;
  float in_register_00010164;
  float in_register_00010168;
  float in_vr22;
  float in_register_00010170;
  float in_register_00010174;
  float in_register_00010178;
  float in_vr23;
  float fVar123;
  float fVar124;
  float fVar125;
  undefined1 in_vr25 [16];
  undefined8 uVar129;
  undefined1 auVar126 [16];
  undefined1 auVar127 [16];
  undefined1 auVar128 [16];
  float in_register_000101a0;
  float in_register_000101a4;
  float in_register_000101a8;
  float in_vr26;
  float in_register_000101c0;
  float in_register_000101c4;
  float in_vr28;
  undefined1 auVar130 [16];
  float in_register_000102d0;
  float in_register_000102d4;
  float in_register_000102d8;
  float in_vr45;
  undefined1 auVar131 [16];
  undefined1 in_vr55 [16];
  undefined1 auVar132 [16];
  undefined1 in_vr57 [16];
  undefined1 auVar133 [16];
  undefined1 auVar135 [16];
  undefined1 auVar136 [16];
  undefined1 auVar137 [16];
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  uint in_register_000103d0;
  uint in_register_000103d4;
  uint in_register_000103d8;
  uint in_vr61;
  float fVar138;
  float fVar139;
  float fVar140;
  float fVar141;
  float fVar142;
  float fVar143;
  undefined1 auVar144 [12];
  float fVar145;
  float fVar146;
  float fVar147;
  float fVar148;
  undefined8 uVar149;
  undefined1 auVar150 [16];
  undefined1 auVar152 [16];
  undefined8 uVar158;
  undefined1 auVar154 [16];
  undefined1 auVar156 [16];
  float fVar159;
  float fVar160;
  undefined1 in_vr125 [16];
  undefined1 auVar161 [16];
  undefined1 auVar163 [16];
  undefined1 auVar164 [16];
  undefined1 auVar165 [16];
  undefined1 auVar166 [16];
  undefined1 auVar168 [16];
  float fVar170;
  float fVar178;
  float fVar179;
  undefined1 in_vr126 [16];
  undefined1 auVar171 [16];
  undefined1 auVar172 [16];
  undefined1 auVar174 [16];
  undefined1 auVar176 [16];
  undefined1 auVar180 [16];
  float local_26c;
  float local_254;
  float local_250;
  undefined1 local_240 [8];
  undefined8 local_238;
  undefined1 auStack_230 [16];
  undefined1 auStack_220 [16];
  undefined1 auStack_210 [16];
  undefined1 auStack_200 [16];
  undefined1 auStack_1f0 [16];
  undefined4 local_1e0 [4];
  undefined1 auStack_1d0 [16];
  undefined1 auStack_1c0 [16];
  undefined1 auStack_1b0 [16];
  undefined1 auStack_1a0 [16];
  undefined1 auStack_190 [16];
  undefined1 auStack_180 [16];
  undefined1 auStack_170 [368];
  undefined1 auVar58 [16];
  undefined1 auVar64 [16];
  undefined1 auVar67 [16];
  undefined1 auVar69 [16];
  undefined1 auVar71 [16];
  undefined1 auVar74 [16];
  undefined1 auVar77 [16];
  undefined1 auVar80 [16];
  undefined1 auVar83 [16];
  undefined1 auVar85 [16];
  undefined1 auVar98 [16];
  undefined1 auVar101 [16];
  undefined1 auVar103 [16];
  undefined1 auVar105 [16];
  undefined1 auVar107 [16];
  undefined1 auVar109 [16];
  undefined1 auVar111 [16];
  undefined1 auVar113 [16];
  undefined1 auVar119 [16];
  undefined1 auVar121 [16];
  undefined1 auVar134 [16];
  undefined1 auVar151 [16];
  undefined1 auVar153 [16];
  undefined1 auVar155 [16];
  undefined1 auVar157 [16];
  undefined1 auVar162 [16];
  undefined1 auVar167 [16];
  undefined1 auVar169 [16];
  undefined1 auVar173 [16];
  undefined1 auVar175 [16];
  undefined1 auVar177 [16];
  
  uVar26 = ZEXT48(&stack0x00000000);
  FUN_82efc8d0();
  puVar27 = (undefined1 *)FUN_82efd664();
  piVar33 = (int *)(*in_r13 + 0xc);
  iVar40 = *piVar33;
  puVar4 = *(undefined4 **)(iVar40 + 4);
  if (puVar4 < *(undefined4 **)(iVar40 + 0xc)) {
    *puVar4 = "LtTWOJOINTSOLVER";
    puVar4[3] = "StINIT";
    uVar122 = TBLr;
    puVar4[1] = (int)uVar122;
    *(undefined4 **)(iVar40 + 4) = puVar4 + 4;
  }
  psVar12 = (short *)param_2;
  if ((*(char *)(psVar12 + 0x40) == '\0') && (*(char *)((int)psVar12 + 0x81) == '\0')) {
    *puVar27 = 1;
  }
  else {
    sVar1 = psVar12[3];
    auVar180 = vectorSplatImmediateSignedWord128(0);
    iVar40 = (int)in_r0;
    fVar140 = *(float *)((int)local_1e0 + iVar40 & 0xfffffff0);
    auVar48 = *(undefined1 (*) [16])((uint)(&DAT_820681d0 + iVar40) & 0xfffffff0);
    local_1e0[0] = 0x3f800000;
    auVar91 = *(undefined1 (*) [16])((int)local_1e0 + iVar40 & 0xfffffff0);
    fVar145 = auVar91._0_4_;
    piVar13 = (int *)param_3;
    fVar141 = fVar140;
    fVar142 = fVar140;
    fVar143 = fVar140;
    auVar45 = auVar48;
    auVar43 = auVar180;
    if (sVar1 < 0) {
      auVar97 = *(undefined1 (*) [16])((uint)(&DAT_82068200 + iVar40) & 0xfffffff0);
      auVar62 = *(undefined1 (*) [16])((uint)(&DAT_82068180 + iVar40) & 0xfffffff0);
      fVar146 = fVar145;
      fVar147 = fVar145;
      fVar148 = fVar145;
      auVar130 = auVar180;
      auVar44 = auVar48;
    }
    else {
      auVar91 = auVar180;
      auVar130 = auVar48;
      if ((*(uint *)(sVar1 * 4 + piVar13[7]) & 2) == 0) {
        iVar40 = ((int)sVar1 + sVar1 * 2) * 0x10 + piVar13[4];
        in_vs32 = in_vs38;
        in_vs38 = in_vs40;
      }
      else {
        iVar40 = func_0x8262c118(param_3);
        in_vs32 = in_vs38;
        in_vs38 = in_vs40;
      }
      uVar149 = auVar91._8_8_;
      uVar158 = auVar130._8_8_;
      uVar122 = in_vr20._8_8_;
      uVar129 = in_vr25._8_8_;
      sVar1 = *psVar12;
      if ((*(uint *)(sVar1 * 4 + piVar13[7]) & 2) == 0) {
        iVar28 = ((int)sVar1 + sVar1 * 2) * 0x10 + piVar13[4];
      }
      else {
        iVar28 = func_0x8262c118(param_3);
        uVar149 = auVar91._8_8_;
        uVar158 = auVar130._8_8_;
        uVar122 = in_vr20._8_8_;
        uVar129 = in_vr25._8_8_;
      }
      iVar29 = (int)in_r0;
      auVar97 = *(undefined1 (*) [16])((uint)(&DAT_82068200 + iVar29) & 0xfffffff0);
      pfVar14 = (float *)(iVar29 + iVar28 & 0xfffffff0);
      in_register_000101c4 = pfVar14[1];
      fVar145 = pfVar14[2];
      in_register_000101c0 = pfVar14[3];
      auVar130 = *(undefined1 (*) [16])(iVar29 + iVar40 & 0xfffffff0);
      auVar91 = *(undefined1 (*) [16])(iVar29 + iVar28 + 0x10 & 0xfffffff0);
      in_vs32 = in_vs44 ^ in_vs32;
      fVar90 = auVar91._0_4_;
      fVar94 = auVar91._4_4_;
      fVar95 = auVar91._8_4_;
      in_register_000101a0 = fVar90 * *pfVar14 + fVar94 * in_register_000101c4 + fVar95 * fVar145;
      auVar44 = in_vs44 & (undefined1  [16])0xffffffff | in_vs44 << 0x20 |
                (in_vs44 & (undefined1  [16])0xffffffff) << 0x40 | in_vs44 << 0x60;
      fVar147 = auVar91._12_4_;
      auVar92._4_4_ = fVar147;
      auVar92._8_8_ = uVar129;
      auVar92._0_4_ = fVar90;
      in_vr25._0_8_ = auVar92._0_8_;
      in_vr25._8_4_ = fVar95;
      in_vr25._12_4_ = fVar94;
      in_vr8 = vectorRotateLeftImmediateMaskInsert128
                         (*(undefined1 (*) [16])(iVar28 + 0x20U & 0xfffffff0),_DAT_82068260,1,0);
      in_vr11 = *(undefined1 (*) [16])(iVar29 + iVar40 + 0x10 & 0xfffffff0);
      in_register_00010150 = auVar48._0_4_;
      in_vr21 = auVar48._8_4_;
      fVar49 = auVar48._4_4_;
      in_register_00010120 = auVar130._4_4_;
      in_vr18 = auVar130._8_4_;
      vectorMultiplyAddFloatingPoint(auVar44,auVar44,in_vs45);
      in_register_00010160 = in_register_000101c0 * fVar90;
      in_register_00010164 = in_register_000101c4 * fVar147;
      in_register_00010168 = *pfVar14 * fVar95;
      in_vr22 = fVar145 * fVar94;
      auVar62._4_4_ = in_register_000101c4 * fVar147;
      auVar62._8_8_ = uVar122;
      auVar62._0_4_ = in_register_000101c0 * fVar90;
      in_vr20._0_8_ = auVar62._0_8_;
      in_vr20._8_4_ = fVar145 * fVar90;
      in_vr20._12_4_ = in_register_000101c4 * fVar95;
      in_register_00010110 = in_vr11._12_4_;
      in_register_00010114 = in_vr11._8_4_;
      in_vr17 = in_vr11._4_4_;
      fVar148 = in_vr11._0_4_;
      auVar62 = *(undefined1 (*) [16])((uint)(&DAT_82068180 + iVar29) & 0xfffffff0);
      in_register_00010124 = auVar130._12_4_;
      fVar146 = in_register_00010150 * fVar148 + fVar49 * in_vr17 + in_vr21 * in_register_00010114;
      in_vs40 = vectorReciprocalEstimateFloatingPoint(in_vs38);
      auVar154._4_4_ = in_register_00010110;
      auVar154._8_8_ = uVar158;
      auVar154._0_4_ = in_register_00010110;
      auVar155._0_8_ = auVar154._0_8_;
      auVar155._8_4_ = in_register_00010110;
      auVar155._12_4_ = in_register_00010110;
      in_register_000103a0 = in_register_00010150 * in_register_00010110;
      in_register_000103a4 = in_register_00010150 * in_register_00010114;
      in_register_000103a8 = in_vr21 * fVar148;
      in_vr58 = fVar49 * in_register_00010114;
      in_vs61 = altv207_13(in_vs32,in_vs59);
      in_register_00010100 = in_register_00010150 * in_register_00010120;
      in_register_00010104 = in_register_00010150 * in_register_00010124;
      in_register_00010108 = in_register_00010150 * in_register_00010124;
      in_vr16 = in_vr21 * in_register_00010120;
      in_vs59 = altv207_13(in_vs62,in_vs53);
      auVar130 = in_vs58 >> 0x60;
      in_vs42 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
      in_vs63 = vectorSubtractFloatingPoint(in_vs52,in_vs54);
      in_vs35 = vectorMultiplyAddFloatingPoint(in_vs42,in_vs42,in_vs45);
      auVar130 = vectorMultiplyAddFloatingPoint
                           (auVar130 & (undefined1  [16])0xffffffff | auVar130 << 0x20 |
                            auVar130 << 0x40 | auVar130 << 0x60,in_vs44,in_vs33);
      in_vs34 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs38,in_vs37);
      vectorMultiplyAddFloatingPoint(auVar44,in_vs63,auVar130);
      auVar63._8_8_ = in_vr8._8_8_;
      auVar63._4_4_ = in_vr2._4_4_ * in_vr8._4_4_ + in_vr8._4_4_;
      auVar63._0_4_ = in_vr2._0_4_ * in_vr8._0_4_ + in_vr8._0_4_;
      auVar46._0_8_ = auVar63._0_8_;
      auVar46._8_4_ = in_vr2._8_4_ * in_vr8._8_4_ + in_vr8._8_4_;
      auVar46._12_4_ = in_vr2._12_4_ * in_vr8._12_4_ + in_vr8._12_4_;
      in_vs43 = vectorMultiplyAddFloatingPoint(in_vs43,in_vs42,in_vs38);
      in_vs41 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs62,in_vs39);
      in_vr57 = vectorRotateLeftImmediateMaskInsert128(auVar46,auVar43,1,0);
      auVar156._8_8_ = auVar155._8_8_;
      auVar156._4_4_ = fVar49 * in_register_00010110 + in_vr17;
      auVar156._0_4_ = in_register_00010150 * in_register_00010110 + fVar148;
      auVar157._0_8_ = auVar156._0_8_;
      auVar157._8_4_ = in_vr21 * in_register_00010110 + in_register_00010114;
      auVar157._12_4_ = auVar48._12_4_ * in_register_00010110 + in_register_00010110;
      in_vs44 = vectorMultiplyAddFloatingPoint(in_vs42,in_vs35,in_vs41);
      fVar145 = in_vr57._0_4_ * in_register_000103b0;
      auVar44._0_4_ = in_register_00010150 * fVar148 - fVar146;
      auVar44._4_4_ = fVar49 * in_vr17 - fVar146;
      auVar44._8_4_ = in_vr21 * in_register_00010114 - fVar146;
      auVar44._12_4_ = auVar48._12_4_ * in_register_00010110 - fVar146;
      auVar44 = vectorRotateLeftImmediateMaskInsert128(auVar157,auVar44,1,0);
      auVar56._4_4_ = (float)((uint)(fVar94 + fVar94) ^ in_register_000103d4) + fVar94 + fVar94;
      auVar56._8_8_ = uVar149;
      auVar56._0_4_ = (float)((uint)(fVar90 + fVar90) ^ in_register_000103d0) + fVar90 + fVar90;
      auVar130._0_8_ = auVar56._0_8_;
      auVar130._8_4_ = (float)((uint)(fVar95 + fVar95) ^ in_register_000103d8) + fVar95 + fVar95;
      auVar130._12_4_ = (float)((uint)(fVar147 + fVar147) ^ in_vr61) + fVar147 + fVar147;
      in_register_00010118 = in_register_00010114;
      in_register_00010128 = in_register_00010120;
      in_register_00010154 = in_register_00010150;
      in_register_00010158 = in_register_00010150;
      in_register_00010170 = in_register_00010120;
      in_register_00010174 = in_register_00010124;
      in_register_00010178 = in_register_00010124;
      in_vr23 = in_register_00010120;
      in_register_000101a4 = in_register_000101a0;
      in_register_000101a8 = in_register_000101a0;
      in_vr26 = in_register_000101a0;
      in_vr28 = in_register_000101c4;
      in_vr55 = auVar91;
      fVar146 = in_vr57._4_4_ * in_register_000103b4;
      fVar147 = in_vr57._8_4_ * in_register_000103b8;
      fVar148 = in_vr57._12_4_ * in_vr59;
    }
    lVar30 = in_vr10._8_8_;
    puVar34 = (ushort *)(psVar12 + 4);
    uVar2 = *puVar34;
    if (-1 < (short)uVar2) {
      if ((*(uint *)((short)uVar2 * 4 + piVar13[7]) & 2) == 0) {
        iVar40 = ((int)(short)uVar2 + (short)uVar2 * 2) * 0x10 + piVar13[4];
        in_vs39 = in_vs40;
      }
      else {
        iVar40 = func_0x8262c118(param_3);
        auVar97 = *(undefined1 (*) [16])((uint)(&DAT_82068200 + (int)in_r0) & 0xfffffff0);
        auVar62 = *(undefined1 (*) [16])((uint)(&DAT_82068180 + (int)in_r0) & 0xfffffff0);
        in_vs39 = in_vs40;
      }
      uVar129 = auVar180._8_8_;
      uVar122 = in_vr55._8_8_;
      uVar149 = auVar45._8_8_;
      sVar1 = psVar12[1];
      if ((*(uint *)(sVar1 * 4 + piVar13[7]) & 2) == 0) {
        iVar28 = ((int)sVar1 + sVar1 * 2) * 0x10 + piVar13[4];
      }
      else {
        iVar28 = func_0x8262c118(param_3);
        uVar129 = auVar180._8_8_;
        uVar122 = in_vr55._8_8_;
        uVar149 = auVar45._8_8_;
        auVar97 = *(undefined1 (*) [16])((uint)(&DAT_82068200 + (int)in_r0) & 0xfffffff0);
        auVar62 = *(undefined1 (*) [16])((uint)(&DAT_82068180 + (int)in_r0) & 0xfffffff0);
      }
      lVar30 = in_vr10._8_8_;
      iVar29 = (int)in_r0;
      auVar180 = *(undefined1 (*) [16])(iVar29 + iVar28 & 0xfffffff0);
      in_register_000101c0 = auVar180._8_4_;
      in_register_000101c4 = auVar180._4_4_;
      auVar91 = *(undefined1 (*) [16])(iVar29 + iVar40 & 0xfffffff0);
      auVar92 = *(undefined1 (*) [16])(iVar29 + iVar28 + 0x10 & 0xfffffff0);
      in_vs32 = in_vs44 ^ in_vs36;
      auVar45 = in_vs44 & (undefined1  [16])0xffffffff | in_vs44 << 0x20 |
                (in_vs44 & (undefined1  [16])0xffffffff) << 0x40 | in_vs44 << 0x60;
      in_register_00010160 = auVar92._0_4_;
      in_register_00010164 = auVar92._12_4_;
      in_vr22 = auVar92._8_4_;
      in_vr23 = auVar92._4_4_;
      in_vr8 = vectorRotateLeftImmediateMaskInsert128
                         (*(undefined1 (*) [16])(iVar28 + 0x20U & 0xfffffff0),_DAT_82068260,1,0);
      in_vr11 = *(undefined1 (*) [16])(iVar29 + iVar40 + 0x10 & 0xfffffff0);
      in_register_00010120 = auVar48._0_4_;
      in_vr18 = auVar48._8_4_;
      fVar86 = in_vr11._0_4_;
      in_vr16 = auVar48._4_4_;
      fVar88 = in_vr11._4_4_;
      fVar89 = in_vr11._8_4_;
      fVar49 = in_register_00010120 * fVar86 + in_vr16 * fVar88 + in_vr18 * fVar89;
      vectorMultiplyAddFloatingPoint(auVar45,auVar45,in_vs45);
      in_register_00010110 = in_register_000101c0 * in_register_00010160;
      in_register_00010114 = in_register_000101c4 * in_register_00010164;
      in_register_00010118 = in_register_000101c0 * in_register_00010160;
      in_vr17 = in_register_000101c4 * in_vr22;
      fVar90 = in_vr11._12_4_;
      in_register_00010150 = auVar91._4_4_;
      in_vr21 = auVar91._8_4_;
      in_register_00010154 = auVar91._12_4_;
      in_vs40 = vectorReciprocalEstimateFloatingPoint(in_vs39);
      auVar150._4_4_ = fVar90;
      auVar150._8_8_ = uVar149;
      auVar150._0_4_ = fVar90;
      auVar151._0_8_ = auVar150._0_8_;
      auVar151._8_4_ = fVar90;
      auVar151._12_4_ = fVar90;
      in_register_000103a0 = in_register_00010120 * fVar90;
      in_register_000103a4 = in_register_00010120 * fVar89;
      in_register_000103a8 = in_vr18 * fVar86;
      in_vr58 = in_vr16 * fVar89;
      in_vr20 = *(undefined1 (*) [16])(iVar40 + 0x20U & 0xfffffff0);
      auVar91 = in_vs56 >> 0x60;
      in_vs42 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
      in_vs34 = vectorSubtractFloatingPoint(in_vs49,in_vs51);
      in_vs62 = vectorMultiplyAddFloatingPoint(in_vs42,in_vs42,in_vs45);
      in_vs63 = vectorMultiplyAddFloatingPoint
                          (auVar91 & (undefined1  [16])0xffffffff | auVar91 << 0x20 |
                           auVar91 << 0x40 | auVar91 << 0x60,in_vs44,in_vs33);
      in_vs33 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs39,in_vs37);
      fVar94 = in_register_00010120 * in_register_00010150 -
               in_register_00010120 * in_register_00010150;
      fVar95 = in_register_00010120 * in_register_00010154 -
               in_register_00010120 * in_register_00010154;
      fVar138 = in_vr18 * in_register_00010150 - in_register_00010120 * in_register_00010154;
      fVar96 = in_vr16 * in_vr21 - in_vr18 * in_register_00010150;
      auVar93._8_8_ = auVar92._8_8_;
      auVar93._4_4_ = fVar95;
      auVar93._0_4_ = fVar94;
      auVar91._0_8_ = auVar93._0_8_;
      auVar91._8_4_ = fVar138;
      auVar91._12_4_ = fVar96;
      in_vs37 = vectorMultiplyAddFloatingPoint(auVar45,in_vs34,in_vs63);
      auVar133._8_8_ = in_vr8._8_8_;
      auVar133._4_4_ = in_register_000101c4 * in_vr10._4_4_ * in_vr8._4_4_ + in_vr8._4_4_;
      auVar133._0_4_ = auVar180._0_4_ * in_vr10._0_4_ * in_vr8._0_4_ + in_vr8._0_4_;
      auVar134._0_8_ = auVar133._0_8_;
      auVar134._8_4_ = in_register_000101c0 * in_vr10._8_4_ * in_vr8._8_4_ + in_vr8._8_4_;
      auVar134._12_4_ = auVar180._12_4_ * in_vr10._12_4_ * in_vr8._12_4_ + in_vr8._12_4_;
      in_vs43 = vectorMultiplyAddFloatingPoint(in_vs43,in_vs42,in_vs39);
      in_vs41 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs35,in_vs38);
      auVar132._4_4_ = auVar62._4_4_ + auVar62._4_4_;
      auVar132._8_8_ = uVar122;
      auVar132._0_4_ = auVar62._0_4_ + auVar62._0_4_;
      auVar131._0_8_ = auVar132._0_8_;
      auVar131._8_4_ = auVar62._8_4_ + auVar62._8_4_;
      auVar131._12_4_ = auVar62._12_4_ + auVar62._12_4_;
      in_vr57 = vectorRotateLeftImmediateMaskInsert128(auVar134,auVar43,1,0);
      auVar152._8_8_ = auVar151._8_8_;
      auVar152._4_4_ = in_vr16 * fVar90 + fVar88;
      auVar152._0_4_ = in_register_00010120 * fVar90 + fVar86;
      auVar153._0_8_ = auVar152._0_8_;
      auVar153._8_4_ = in_vr18 * fVar90 + fVar89;
      auVar153._12_4_ = auVar48._12_4_ * fVar90 + fVar90;
      in_vs44 = vectorMultiplyAddFloatingPoint(in_vs42,in_vs44,in_vs41);
      fVar140 = in_vr57._0_4_ * in_vr20._0_4_;
      fVar141 = in_vr57._4_4_ * in_vr20._4_4_;
      fVar142 = in_vr57._8_4_ * in_vr20._8_4_;
      fVar143 = in_vr57._12_4_ * in_vr20._12_4_;
      auVar131 = auVar131 ^ *(undefined1 (*) [16])((uint)(&DAT_820c94a0 + iVar29) & 0xfffffff0);
      auVar45._0_4_ = in_register_00010120 * fVar86 - fVar49;
      auVar45._4_4_ = in_vr16 * fVar88 - fVar49;
      auVar45._8_4_ = in_vr18 * fVar89 - fVar49;
      auVar45._12_4_ = auVar48._12_4_ * fVar90 - fVar49;
      auVar45 = vectorRotateLeftImmediateMaskInsert128(auVar153,auVar45,1,0);
      auVar48._4_4_ = auVar131._4_4_ + fVar95 + fVar95;
      auVar48._8_8_ = uVar129;
      auVar48._0_4_ = auVar131._0_4_ + fVar94 + fVar94;
      auVar180._0_8_ = auVar48._0_8_;
      auVar180._8_4_ = auVar131._8_4_ + fVar138 + fVar138;
      auVar180._12_4_ = auVar131._12_4_ + fVar96 + fVar96;
      in_register_00010124 = in_register_00010120;
      in_register_00010128 = in_register_00010120;
      in_register_00010158 = in_register_00010150;
      in_register_00010168 = in_register_00010160;
      in_register_00010170 = in_register_00010160;
      in_register_00010174 = in_register_00010164;
      in_register_00010178 = in_vr22;
      in_vr25 = _DAT_82068260;
      in_register_000101a0 = in_register_00010150;
      in_register_000101a4 = in_register_00010154;
      in_register_000101a8 = in_register_00010154;
      in_vr26 = in_register_00010150;
      in_vr28 = in_register_000101c4;
      in_register_00010108 = in_vr18;
      in_register_00010104 = in_register_00010120;
      in_register_00010100 = in_register_00010120;
    }
    lVar32 = in_vr8._8_8_;
    if (*(char *)(psVar12 + 0x40) != '\0') {
      iVar40 = *piVar33;
      puVar4 = *(undefined4 **)(iVar40 + 4);
      if (puVar4 < *(undefined4 **)(iVar40 + 0xc)) {
        *puVar4 = "StFIXLENGTH";
        uVar122 = TBLr;
        puVar4[1] = (int)uVar122;
        *(undefined4 **)(iVar40 + 4) = puVar4 + 3;
        auVar97 = *(undefined1 (*) [16])((uint)(&DAT_82068200 + (int)in_r0) & 0xfffffff0);
      }
      sVar1 = *psVar12;
      piVar35 = piVar13 + 7;
      if ((*(uint *)(sVar1 * 4 + piVar13[7]) & 2) == 0) {
        iVar40 = ((int)sVar1 + sVar1 * 2) * 0x10 + piVar13[4];
      }
      else {
        iVar40 = func_0x8262c118(param_3);
        auVar97 = *(undefined1 (*) [16])((uint)(&DAT_82068200 + (int)in_r0) & 0xfffffff0);
      }
      sVar1 = psVar12[1];
      if ((*(uint *)(sVar1 * 4 + *piVar35) & 2) == 0) {
        iVar28 = ((int)sVar1 + sVar1 * 2) * 0x10 + piVar13[4];
      }
      else {
        iVar28 = func_0x8262c118(param_3);
        auVar97 = *(undefined1 (*) [16])((uint)(&DAT_82068200 + (int)in_r0) & 0xfffffff0);
      }
      if ((*(uint *)(psVar12[2] * 4 + *piVar35) & 2) == 0) {
        iVar29 = psVar12[2] * 0x30 + piVar13[4];
      }
      else {
        iVar29 = func_0x8262c118(param_3);
        auVar97 = *(undefined1 (*) [16])((uint)(&DAT_82068200 + (int)in_r0) & 0xfffffff0);
      }
      param_2 = param_2 + 0x60;
      if (*(char *)((int)psVar12 + 0x81) == '\0') {
        pfVar14 = (float *)((uint)(psVar12 + 0x20) & 0xfffffff0);
        in_register_00010170 = *pfVar14;
        in_register_00010174 = pfVar14[1];
        in_register_00010178 = pfVar14[2];
        in_vr23 = pfVar14[3];
        func_0x824bcdd8(uVar26 - 0x230,iVar29,param_2);
        auVar97 = *(undefined1 (*) [16])((uint)(&DAT_82068200 + (int)in_r0) & 0xfffffff0);
      }
      else {
        iVar24 = (int)in_r0;
        auVar91 = *(undefined1 (*) [16])(iVar24 + (int)param_2 & 0xfffffff0);
        puVar4 = (undefined4 *)(iVar24 + iVar29 & 0xfffffff0);
        uVar51 = puVar4[1];
        uVar53 = puVar4[2];
        uVar54 = puVar4[3];
        pfVar14 = (float *)((int)psVar12 + iVar24 + 0x50 & 0xfffffff0);
        fVar49 = *pfVar14;
        fVar90 = pfVar14[2];
        fVar94 = pfVar14[3];
        in_vs43 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                  (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
        puVar16 = (undefined4 *)((uint)(auStack_230 + iVar24) & 0xfffffff0);
        *puVar16 = *puVar4;
        puVar16[1] = uVar51;
        puVar16[2] = uVar53;
        puVar16[3] = uVar54;
        pfVar14 = (float *)((uint)(psVar12 + 0x20) & 0xfffffff0);
        in_vs42 = in_vs44 & (undefined1  [16])0xffffffff | in_vs44 << 0x20 |
                  (in_vs44 & (undefined1  [16])0xffffffff) << 0x40 | in_vs44 << 0x60;
        vectorMultiplyAddFloatingPoint(in_vs43,in_vs43,in_vs45);
        in_vs38 = vectorMultiplyAddFloatingPoint(in_vs42,in_vs42,in_vs45);
        in_vs39 = in_vs39 >> 0x60;
        in_vs39 = in_vs39 & (undefined1  [16])0xffffffff | in_vs39 << 0x20 | in_vs39 << 0x40 |
                  in_vs39 << 0x60;
        auVar68._8_8_ = auVar91._8_8_;
        auVar68._4_4_ = auVar91._4_4_ * in_register_00010094;
        auVar68._0_4_ = auVar91._0_4_ * 0.0;
        in_vr8._4_8_ = auVar68._0_8_;
        in_vr8._12_4_ = auVar91._8_4_ * in_register_00010098;
        in_vr8._0_4_ = 0;
        in_vr8 = in_vr8 << 0x20;
        in_vs41 = vectorSubtractFloatingPoint(in_vs61,in_vs63);
        auVar91 = vectorMultiplyAddFloatingPoint(in_vs39,in_vs32,in_vs40);
        auVar91 = vectorMultiplyAddFloatingPoint(in_vs43,in_vs41,auVar91);
        in_vs60 = vectorAddFloatingPoint(auVar91,auVar91);
        auVar126._8_8_ = in_vr25._8_8_;
        auVar126._4_4_ = fVar94 * in_vr28;
        auVar126._0_4_ = fVar49 * in_register_000101c0;
        in_vr25._0_8_ = auVar126._0_8_;
        in_vr25._8_4_ = fVar49 * in_vr28;
        in_vr25._12_4_ = fVar90 * in_register_000101c4;
        in_vs44 = vectorMultiplyAddFloatingPoint(in_vs44,auVar91,in_vs43);
        auVar91 = vectorSubtractFloatingPoint(in_vs56,in_vs57);
        auVar91 = vectorMultiplyAddFloatingPoint(in_vs42,auVar91,in_vs44);
        in_vs55 = vectorAddFloatingPoint(auVar91,auVar91);
        in_register_00010170 = *pfVar14 - in_register_00010170;
        in_register_00010174 = pfVar14[1] - in_register_00010174;
        in_register_00010178 = pfVar14[2] - in_register_00010178;
        in_vr23 = pfVar14[3] - in_vr23;
      }
      uVar122 = in_vr20._8_8_;
      iVar29 = (int)in_r0;
      uVar15 = iVar29 + iVar40 & 0xfffffff0;
      fVar90 = *(float *)(uVar15 + 4);
      fVar94 = *(float *)(uVar15 + 8);
      iVar40 = (int)psVar12[1];
      uVar15 = iVar29 + iVar28 & 0xfffffff0;
      fVar95 = *(float *)(uVar15 + 4);
      fVar138 = *(float *)(uVar15 + 8);
      uVar31 = CONCAT44(fVar95 - fVar90,fVar138 - fVar94);
      auVar171._0_8_ = 0;
      auVar171._8_8_ = uVar31;
      auVar171 = auVar171 << 0x20;
      auVar144._0_4_ = 0;
      auVar144._4_8_ = uVar31;
      fVar49 = in_register_00010170 - 0.0;
      fVar90 = in_register_00010174 - fVar90;
      fVar94 = in_register_00010178 - fVar94;
      auVar161._8_4_ = *(float *)(((uint)(auStack_230 + iVar29) & 0xfffffff0) + 4) - fVar95;
      auVar161._12_4_ = *(float *)(((uint)(auStack_230 + iVar29) & 0xfffffff0) + 8) - fVar138;
      auVar161._0_8_ = 0;
      auVar161 = auVar161 << 0x20;
      if ((*(uint *)(iVar40 * 4 + *piVar35) & 2) == 0) {
        iVar40 = iVar40 * 0x30 + piVar13[4];
      }
      else {
        iVar40 = func_0x8262c118(param_3);
        auVar144 = auVar171._0_12_;
        uVar122 = in_vr20._8_8_;
        auVar97 = *(undefined1 (*) [16])((uint)(&DAT_82068200 + (int)in_r0) & 0xfffffff0);
      }
      local_238 = *(undefined8 *)(iVar40 + 0x18);
      fVar49 = fVar49 * fVar49 + fVar90 * fVar90 + fVar94 * fVar94;
      lVar32 = uVar26 - 0x26c;
      auVar63 = *(undefined1 (*) [16])((uint)(local_240 + (int)in_r0) & 0xfffffff0);
      auVar91 = vectorReciprocalSquareRootEstimateFloatingPoint(in_vs35);
      lVar30 = uVar26 - 0x26c;
      auVar62 = vectorNegativeMultiplySubtractFloatingPoint(in_vs41,in_vs42,in_vs44);
      auVar91 = vectorMultiplyAddFloatingPoint(auVar91,auVar62,auVar91);
      auVar48 = vectorNegativeMultiplySubtractFloatingPoint(in_vs41,in_vs42,in_vs44);
      auVar48 = vectorMultiplyAddFloatingPoint(auVar91,auVar48,auVar91);
      auVar91 = vectorConditionalSelect(auVar48,in_vs43,in_vs38);
      auVar91 = auVar91 >> 0x60;
      in_vs62 = auVar91 & (undefined1  [16])0xffffffff | auVar91 << 0x20 | auVar91 << 0x40 |
                auVar91 << 0x60;
      auVar92 = auVar48 & (undefined1  [16])0xffffffff | auVar48 << 0x20 |
                (auVar48 & (undefined1  [16])0xffffffff) << 0x40 | auVar48 << 0x60;
      vectorMultiplyAddFloatingPoint(auVar92,auVar92,in_vs45);
      auVar46 = vectorSubtractFloatingPoint(in_vs58,in_vs59);
      auVar91 = vectorMultiplyAddFloatingPoint(auVar48,in_vs43,in_vs42);
      auVar48 = vectorMultiplyAddFloatingPoint(auVar92,auVar46,auVar91);
      vectorAddFloatingPoint(auVar48,auVar48);
      fVar94 = in_vr25._0_4_;
      fVar95 = in_vr25._4_4_;
      fVar96 = in_vr25._8_4_;
      fVar90 = fVar94 * auVar144._0_4_ + fVar95 * auVar144._4_4_ + fVar96 * auVar144._8_4_;
      uVar51 = storeVectorElementWordIndexed(in_vs56,0,lVar32);
      *(undefined4 *)lVar32 = uVar51;
      auVar91 = loadVectorLeftIndexed128(in_r0,uVar26 - 0x270);
      auVar91 = auVar91 >> 0x60;
      in_vs53 = auVar91 & (undefined1  [16])0xffffffff | auVar91 << 0x20 | auVar91 << 0x40 |
                auVar91 << 0x60;
      uVar51 = storeVectorElementWordIndexed(in_vs55,0,lVar30);
      *(undefined4 *)lVar30 = uVar51;
      auVar117._4_4_ = fVar95 * in_register_00010154;
      auVar117._8_8_ = uVar122;
      auVar117._0_4_ = fVar94 * in_register_00010150;
      in_vr20._0_8_ = auVar117._0_8_;
      in_vr20._8_4_ = fVar96 * in_register_00010158;
      in_vr20._12_4_ = in_vr25._12_4_ * in_vr21;
      loadVectorLeftIndexed128(in_r0,uVar26 - 0x270);
      in_register_00010110 = fVar94 * in_register_00010120;
      in_register_00010114 = fVar95 * in_register_00010124;
      in_register_00010118 = fVar96 * in_register_00010128;
      in_vr17 = in_vr25._12_4_ * in_vr18;
      fVar94 = auVar144._0_4_ - fVar94 * in_register_00010150;
      fVar138 = auVar144._4_4_ - fVar95 * in_register_00010154;
      fVar86 = auVar144._8_4_ - fVar96 * in_register_00010158;
      vectorSubtractFloatingPoint(in_vs52,in_vs49);
      fVar95 = auVar161._0_4_ - in_register_00010110;
      fVar96 = auVar161._4_4_ - in_register_00010114;
      fVar88 = auVar161._8_4_ - in_register_00010118;
      auVar162._8_8_ = auVar161._8_8_;
      auVar162._4_4_ = fVar96;
      auVar162._0_4_ = fVar95;
      auVar163._4_8_ = auVar162._0_8_;
      auVar163._12_4_ = fVar88;
      auVar163._0_4_ = 0;
      auVar163 = auVar163 << 0x20;
      fVar94 = fVar94 * fVar94 + fVar138 * fVar138 + fVar86 * fVar86;
      fVar95 = fVar95 * fVar95 + fVar96 * fVar96 + fVar88 * fVar88;
      uVar51 = storeVectorElementWordIndexed(in_vs47,0,uVar26 - 0x26c);
      *(undefined4 *)(uVar26 - 0x26c) = uVar51;
      uVar51 = storeVectorElementWordIndexed(in_vs36,0,uVar26 - 0x270);
      *(undefined4 *)(uVar26 - 0x270) = uVar51;
      auVar11._0_4_ = fVar94;
      auVar11._4_4_ = fVar94;
      auVar11._8_4_ = fVar94;
      auVar11._12_4_ = fVar94;
      storeVectorElementWordIndexed128(auVar11,in_r0,uVar26 - 0x250);
      auVar10._0_4_ = fVar95;
      auVar10._4_4_ = fVar95;
      auVar10._8_4_ = fVar95;
      auVar10._12_4_ = fVar95;
      storeVectorElementWordIndexed128(auVar10,in_r0,uVar26 - 0x254);
      dVar41 = (double)((((local_26c - local_26c) - local_250) - local_254) /
                       (SQRT(local_254) * SQRT(local_250) * -2.0));
      if ((float)((double)*(float *)(psVar12 + 0x12) - dVar41) < 0.0) {
        dVar41 = (double)*(float *)(psVar12 + 0x12);
      }
      dVar42 = (double)*(float *)(psVar12 + 0x10);
      if ((float)((double)*(float *)(psVar12 + 0x10) - dVar41) < 0.0) {
        dVar42 = dVar41;
      }
      fVar123 = fVar90;
      fVar124 = fVar90;
      fVar125 = fVar90;
      fVar138 = fVar95;
      fVar96 = fVar95;
      fVar86 = fVar94;
      fVar88 = fVar94;
      fVar61 = fVar49;
      fVar60 = fVar49;
      fVar59 = fVar49;
      dVar41 = (double)func_0x824bf0d0(dVar42,iVar40 + 0x10,lVar30,uVar26 - 0x270,lVar32,
                                       uVar26 - 0x254,uVar26 - 0x250);
      auVar98._0_4_ = 1.0 / SQRT(fVar94);
      auVar98._8_8_ = auVar97._8_8_;
      auVar98._4_4_ = 1.0 / SQRT(fVar86);
      auVar99._4_8_ = auVar98._0_8_;
      auVar99._12_4_ = 1.0 / SQRT(fVar88);
      auVar99._0_4_ = 0;
      auVar99 = auVar99 << 0x20;
      auVar69._8_8_ = in_vr8._8_8_;
      auVar69._4_4_ = fVar138 * *(float *)(((uint)(&DAT_820681f0 + (int)in_r0) & 0xfffffff0) + 4);
      auVar69._0_4_ = fVar95 * 0.0;
      auVar70._4_8_ = auVar69._0_8_;
      auVar70._12_4_ = fVar96 * *(float *)(((uint)(&DAT_820681f0 + (int)in_r0) & 0xfffffff0) + 8);
      auVar70._0_4_ = 0;
      auVar70 = auVar70 << 0x20;
      auVar56 = *(undefined1 (*) [16])((uint)(&DAT_8206b3f0 + (int)in_r0) & 0xfffffff0);
      fVar94 = (1.0 / SQRT(fVar95)) * (1.0 / SQRT(fVar95));
      fVar95 = (1.0 / SQRT(fVar138)) * (1.0 / SQRT(fVar138));
      fVar138 = (1.0 / SQRT(fVar96)) * (1.0 / SQRT(fVar96));
      in_vs63 = vectorNegativeMultiplySubtractFloatingPoint(in_vs38,auVar62,auVar48);
      auVar91 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs43,auVar48);
      auVar97 = vectorMultiplyAddFloatingPoint(auVar46,in_vs63,auVar46);
      auVar46 = vectorMultiplyAddFloatingPoint(auVar92,auVar91,auVar92);
      auVar64._8_8_ = auVar63._8_8_;
      auVar64._4_4_ = fVar95 * fVar95;
      auVar64._0_4_ = fVar94 * fVar94;
      auVar65._4_8_ = auVar64._0_8_;
      auVar65._12_4_ = fVar138 * fVar138;
      auVar65._0_4_ = 0;
      auVar65 = auVar65 << 0x20;
      auVar62 = vectorNegativeMultiplySubtractFloatingPoint(in_vs38,in_vs39,auVar48);
      auVar91 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,auVar92,auVar48);
      auVar62 = vectorMultiplyAddFloatingPoint(auVar97,auVar62,auVar97);
      auVar91 = vectorMultiplyAddFloatingPoint(auVar46,auVar91,auVar46);
      auVar48 = vectorConditionalSelect(auVar62,in_vs41,in_vs33);
      vectorConditionalSelect(auVar91,in_vs42,in_vs34);
      in_vs59 = altv300_30(auVar91,in_vs42);
      dVar42 = (double)func_0x824bf0d0((double)local_26c);
      dVar41 = (double)(float)(dVar41 - dVar42);
      iVar28 = func_0x8262d060(param_3,psVar12[1],1);
      local_238 = *(undefined8 *)(iVar28 + 0x18);
      in_vs58 = altv207_13(auVar91,in_vs62);
      iVar40 = (int)in_r0;
      pfVar14 = (float *)((uint)(&DAT_82068200 + iVar40) & 0xfffffff0);
      auVar135._8_8_ = in_vr57._8_8_;
      auVar135._4_4_ = in_register_000103a8;
      auVar135._0_4_ = in_register_000103a8;
      in_vr57._0_8_ = auVar135._0_8_;
      in_vr57._8_4_ = in_vr58;
      in_vr57._12_4_ = in_register_000103a4;
      fVar94 = *(float *)(psVar12 + 0x16);
      in_vr126 = *(undefined1 (*) [16])((uint)(local_240 + iVar40) & 0xfffffff0);
      fVar139 = in_vr126._12_4_;
      auVar164._8_8_ = auVar163._8_8_;
      auVar164._4_4_ = fVar139;
      auVar164._0_4_ = fVar139;
      in_vr125._0_8_ = auVar164._0_8_;
      in_vr125._8_4_ = fVar139;
      in_vr125._12_4_ = fVar139;
      fVar88 = in_vr126._8_4_;
      fVar89 = in_vr126._4_4_;
      fVar86 = in_vr126._0_4_ * in_register_000103a0 + fVar89 * in_register_000103a4 +
               fVar88 * in_register_000103a8;
      auVar100._8_8_ = auVar99._8_8_;
      auVar100._4_4_ = fVar86;
      auVar100._0_4_ = fVar86;
      auVar101._0_8_ = auVar100._0_8_;
      auVar101._8_4_ = fVar86;
      auVar101._12_4_ = fVar86;
      fVar95 = in_vr126._0_4_ * fVar86 + in_register_000103a0 * (fVar139 * fVar139 + *pfVar14);
      fVar138 = fVar89 * fVar86 + in_register_000103a4 * (fVar139 * fVar139 + pfVar14[1]);
      fVar96 = fVar88 * fVar86 + in_register_000103a8 * (fVar139 * fVar139 + pfVar14[2]);
      fVar86 = fVar139 * fVar86 + in_vr58 * (fVar139 * fVar139 + pfVar14[3]);
      auVar102._8_8_ = auVar101._8_8_;
      auVar102._4_4_ = fVar138;
      auVar102._0_4_ = fVar95;
      auVar103._0_8_ = auVar102._0_8_;
      auVar103._8_4_ = fVar96;
      auVar103._12_4_ = fVar86;
      fVar95 = fVar139 * (fVar88 * in_register_000103a8 - fVar88 * in_register_000103a8) + fVar95;
      fVar138 = fVar139 * (fVar139 * in_register_000103a8 - fVar139 * in_register_000103a8) +
                fVar138;
      fVar96 = fVar139 * (fVar139 * in_register_000103a4 - fVar89 * in_vr58) + fVar96;
      fVar86 = fVar139 * (fVar89 * in_register_000103a8 - fVar88 * in_register_000103a4) + fVar86;
      pfVar14 = (float *)((uint)(auStack_190 + iVar40) & 0xfffffff0);
      *pfVar14 = fVar95 + fVar95;
      pfVar14[1] = fVar138 + fVar138;
      pfVar14[2] = fVar96 + fVar96;
      pfVar14[3] = fVar86 + fVar86;
      fVar138 = fVar139;
      fVar95 = fVar88;
      fVar96 = fVar139;
      fVar159 = fVar89;
      fVar160 = fVar88;
      func_0x824bf1f8((double)(float)((double)fVar94 * dVar41),uVar26 - 0x1a0,uVar26 - 400);
      iVar40 = (int)in_r0;
      pfVar14 = (float *)((uint)(auStack_1a0 + iVar40) & 0xfffffff0);
      fVar47 = *pfVar14;
      fVar50 = pfVar14[1];
      fVar52 = pfVar14[2];
      fVar170 = in_vr126._0_4_;
      fVar178 = in_vr126._4_4_;
      fVar179 = in_vr126._8_4_;
      fVar86 = fVar47 * fVar170 + fVar50 * fVar178 + fVar52 * fVar179;
      fVar94 = fVar170 * auVar103._0_4_ + (fVar47 * fVar95 - fVar47 * fVar88);
      fVar95 = fVar178 * auVar103._4_4_ + (fVar47 * fVar96 - fVar47 * fVar139);
      fVar138 = fVar179 * auVar103._8_4_ + (fVar52 * fVar159 - fVar47 * fVar138);
      fVar96 = in_vr126._12_4_ * auVar103._12_4_ + (fVar50 * fVar160 - fVar52 * fVar89);
      auVar104._8_8_ = auVar103._8_8_;
      auVar104._4_4_ = fVar95;
      auVar104._0_4_ = fVar94;
      auVar105._0_8_ = auVar104._0_8_;
      auVar105._8_4_ = fVar138;
      auVar105._12_4_ = fVar96;
      auVar106._8_8_ = auVar105._8_8_;
      auVar106._4_4_ = fVar50 * in_vr125._4_4_ + fVar95;
      auVar106._0_4_ = fVar47 * in_vr125._0_4_ + fVar94;
      auVar107._0_8_ = auVar106._0_8_;
      auVar107._8_4_ = fVar52 * in_vr125._8_4_ + fVar138;
      auVar107._12_4_ = pfVar14[3] * in_vr125._12_4_ + fVar96;
      auVar97._0_4_ = fVar47 * fVar170 - fVar86;
      auVar97._4_4_ = fVar50 * fVar178 - fVar86;
      auVar97._8_4_ = fVar52 * fVar179 - fVar86;
      auVar97._12_4_ = pfVar14[3] * in_vr126._12_4_ - fVar86;
      auVar97 = vectorRotateLeftImmediateMaskInsert128(auVar107,auVar97,1,0);
      *(undefined1 (*) [16])(iVar40 + iVar28 + 0x10 & 0xfffffff0) = auVar97;
      fVar95 = *(float *)((uint)(&DAT_820681f0 + iVar40) & 0xfffffff0);
      auVar97 = altv207_13(auVar91,in_vs62);
      fVar94 = in_register_000102d0 * in_register_000102d0 +
               in_register_000102d4 * in_register_000102d4 +
               in_register_000102d8 * in_register_000102d8 + in_vr45 * in_vr45;
      uVar51 = 0;
      if (auVar43._0_4_ == fVar94) {
        uVar51 = 0xffffffff;
      }
      uVar53 = 0;
      if (auVar43._4_4_ == fVar94) {
        uVar53 = 0xffffffff;
      }
      uVar54 = 0;
      if (auVar43._8_4_ == fVar94) {
        uVar54 = 0xffffffff;
      }
      auVar71._8_8_ = auVar70._8_8_;
      auVar71._4_4_ = uVar53;
      auVar71._0_4_ = uVar51;
      auVar72._4_8_ = auVar71._0_8_;
      auVar72._12_4_ = uVar54;
      auVar72._0_4_ = 0;
      auVar72 = auVar72 << 0x20;
      auVar92 = vectorNegativeMultiplySubtractFloatingPoint(in_vs42,auVar48,auVar97);
      auVar91 = vectorMultiplyAddFloatingPoint(auVar91,auVar92,auVar91);
      auVar97 = vectorNegativeMultiplySubtractFloatingPoint(in_vs42,auVar48,auVar97);
      auVar91 = vectorMultiplyAddFloatingPoint(auVar91,auVar97,auVar91);
      auVar97 = vectorConditionalSelect(auVar91,auVar62,in_vs40);
      pfVar14 = (float *)(iVar40 + iVar28 + 0x10 & 0xfffffff0);
      *pfVar14 = in_register_000102d0 * fVar95;
      pfVar14[1] = in_register_000102d4 * fVar95;
      pfVar14[2] = in_register_000102d8 * fVar95;
      pfVar14[3] = in_vr45 * fVar95;
      iVar40 = *piVar33;
      puVar4 = *(undefined4 **)(iVar40 + 4);
      if (puVar4 < *(undefined4 **)(iVar40 + 0xc)) {
        *puVar4 = "StFIXDIRECTION";
        uVar122 = TBLr;
        puVar4[1] = (int)uVar122;
        *(undefined4 **)(iVar40 + 4) = puVar4 + 3;
      }
      sVar1 = *psVar12;
      if ((*(uint *)(sVar1 * 4 + *piVar35) & 2) == 0) {
        iVar40 = ((int)sVar1 + sVar1 * 2) * 0x10 + piVar13[4];
      }
      else {
        iVar40 = func_0x8262c118(param_3);
      }
      uVar122 = auVar56._8_8_;
      uVar129 = auVar65._8_8_;
      uVar149 = auVar72._8_8_;
      uVar31 = (ulonglong)psVar12[2];
      uVar15 = *(uint *)((int)((uVar31 & 0xffffffff) << 2) + *piVar35) & 2;
      if (*(char *)((int)psVar12 + 0x81) == '\0') {
        if (uVar15 == 0) {
          lVar30 = (uVar31 + (uVar31 & 0x7fffffff) * 2 & 0xfffffff) * 0x10 +
                   (ulonglong)(uint)piVar13[4];
        }
        else {
          lVar30 = func_0x8262c118(param_3);
        }
        func_0x824bcdd8(uVar26 - 0x210,lVar30,param_2);
        uVar122 = auVar56._8_8_;
        uVar129 = auVar65._8_8_;
        uVar149 = auVar72._8_8_;
      }
      else if (uVar15 == 0) {
        puVar4 = (undefined4 *)
                 ((int)in_r0 +
                  (int)((uVar31 + (uVar31 & 0x7fffffff) * 2 & 0xffffffff) << 4) + piVar13[4] &
                 0xfffffff0);
        uVar51 = puVar4[1];
        uVar53 = puVar4[2];
        uVar54 = puVar4[3];
        puVar16 = (undefined4 *)((uint)(auStack_210 + (int)in_r0) & 0xfffffff0);
        *puVar16 = *puVar4;
        puVar16[1] = uVar51;
        puVar16[2] = uVar53;
        puVar16[3] = uVar54;
      }
      else {
        iVar28 = func_0x8262c118(param_3);
        uVar122 = auVar56._8_8_;
        uVar129 = auVar65._8_8_;
        uVar149 = auVar72._8_8_;
        puVar4 = (undefined4 *)((int)in_r0 + iVar28 & 0xfffffff0);
        uVar51 = puVar4[1];
        uVar53 = puVar4[2];
        uVar54 = puVar4[3];
        puVar16 = (undefined4 *)((uint)(auStack_210 + (int)in_r0) & 0xfffffff0);
        *puVar16 = *puVar4;
        puVar16[1] = uVar51;
        puVar16[2] = uVar53;
        puVar16[3] = uVar54;
      }
      iVar28 = (int)in_r0;
      pfVar14 = (float *)(iVar28 + iVar40 & 0xfffffff0);
      fVar47 = *pfVar14;
      fVar50 = pfVar14[1];
      fVar52 = pfVar14[2];
      fVar170 = pfVar14[3];
      pfVar14 = (float *)((uint)(&DAT_820681f0 + iVar28) & 0xfffffff0);
      fVar138 = *pfVar14;
      fVar96 = pfVar14[1];
      fVar86 = pfVar14[2];
      fVar88 = pfVar14[3];
      fVar94 = *(float *)(psVar12 + 0x14);
      pfVar14 = (float *)((uint)(auStack_210 + iVar28) & 0xfffffff0);
      fVar89 = *pfVar14;
      fVar139 = pfVar14[1];
      fVar159 = pfVar14[2];
      fVar160 = pfVar14[3];
      auVar46 = vectorSubtractFloatingPoint(auVar62,auVar97);
      fVar95 = fVar89 * fVar89 + fVar139 * fVar139 + fVar159 * fVar159;
      pfVar14 = (float *)((uint)(auStack_220 + iVar28) & 0xfffffff0);
      *pfVar14 = fVar89;
      pfVar14[1] = fVar139;
      pfVar14[2] = fVar159;
      pfVar14[3] = fVar160;
      auVar62 = vectorReciprocalSquareRootEstimateFloatingPoint(in_vs41);
      auVar73._4_4_ = fVar95 * fVar96;
      auVar73._8_8_ = uVar149;
      auVar73._0_4_ = fVar95 * fVar138;
      auVar74._0_8_ = auVar73._0_8_;
      auVar74._8_4_ = fVar95 * fVar86;
      auVar74._12_4_ = fVar95 * fVar88;
      in_vs37 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs41,auVar91);
      auVar62 = vectorMultiplyAddFloatingPoint(auVar62,in_vs37,auVar62);
      auVar97 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs41,auVar91);
      auVar62 = vectorMultiplyAddFloatingPoint(auVar62,auVar97,auVar62);
      auVar92 = vectorConditionalSelect(auVar62,in_vs42,in_vs38);
      auVar62 = auVar92 >> 0x60;
      in_vs40 = auVar62 & (undefined1  [16])0xffffffff | auVar62 << 0x20 | auVar62 << 0x40 |
                auVar62 << 0x60;
      auVar66._4_4_ = fVar139 * fVar95 * fVar96;
      auVar66._8_8_ = uVar129;
      auVar66._0_4_ = fVar89 * fVar95 * fVar138;
      auVar67._0_8_ = auVar66._0_8_;
      auVar67._8_4_ = fVar159 * fVar95 * fVar86;
      auVar67._12_4_ = fVar160 * fVar95 * fVar88;
      *(undefined1 (*) [16])((uint)(auStack_220 + iVar28) & 0xfffffff0) = auVar67;
      auVar62 = *(undefined1 (*) [16])(iVar28 + iVar40 & 0xfffffff0);
      in_register_00010170 = in_register_00010170 - auVar62._0_4_;
      in_register_00010174 = in_register_00010174 - auVar62._4_4_;
      in_register_00010178 = in_register_00010178 - auVar62._8_4_;
      in_vr23 = in_vr23 - auVar62._12_4_;
      pfVar14 = (float *)((uint)(local_240 + iVar28) & 0xfffffff0);
      *pfVar14 = in_register_00010170;
      pfVar14[1] = in_register_00010174;
      pfVar14[2] = in_register_00010178;
      pfVar14[3] = in_vr23;
      auVar62 = vectorReciprocalSquareRootEstimateFloatingPoint(in_vs37);
      auVar78._8_8_ = auVar43._8_8_;
      auVar78._4_4_ = fVar50 * fVar50;
      auVar78._0_4_ = fVar47 * fVar47;
      auVar17._0_8_ = auVar78._0_8_;
      auVar17._8_4_ = fVar52 * fVar52;
      auVar79._8_8_ = auVar17._4_8_ << 0x20;
      in_vs38 = vectorNegativeMultiplySubtractFloatingPoint(auVar92,in_vs42,auVar91);
      auVar62 = vectorMultiplyAddFloatingPoint(auVar62,in_vs38,auVar62);
      auVar79._4_4_ = fVar50 * fVar50;
      auVar79._0_4_ = fVar47 * fVar47;
      auVar80._0_8_ = auVar79._0_8_;
      auVar80._8_4_ = fVar52 * fVar52;
      auVar80._12_4_ = fVar170 * fVar170;
      auVar91 = vectorNegativeMultiplySubtractFloatingPoint(auVar92,in_vs42,auVar91);
      auVar62 = vectorMultiplyAddFloatingPoint(auVar62,auVar91,auVar62);
      auVar48 = vectorConditionalSelect(auVar62,auVar48,auVar97);
      auVar91 = auVar48 >> 0x60;
      in_vs36 = auVar91 & (undefined1  [16])0xffffffff | auVar91 << 0x20 | auVar91 << 0x40 |
                auVar91 << 0x60;
      auVar57._4_4_ = in_register_00010174 * fVar60;
      auVar57._8_8_ = uVar122;
      auVar57._0_4_ = in_register_00010170 * fVar59;
      auVar58._0_8_ = auVar57._0_8_;
      auVar58._8_4_ = in_register_00010178 * fVar61;
      auVar58._12_4_ = in_vr23 * fVar49;
      *(undefined1 (*) [16])((uint)(local_240 + iVar28) & 0xfffffff0) = auVar58;
      auVar91 = auVar43;
      func_0x830df900((double)fVar94,uVar26 - 0x170);
      iVar28 = func_0x8262d060(param_3,*psVar12,1);
      local_238 = *(undefined8 *)(iVar28 + 0x18);
      iVar40 = (int)in_r0;
      pfVar14 = (float *)((uint)(auStack_170 + iVar40) & 0xfffffff0);
      fVar94 = *pfVar14;
      fVar95 = pfVar14[1];
      fVar138 = pfVar14[2];
      fVar96 = pfVar14[3];
      auVar92 = *(undefined1 (*) [16])((uint)(local_240 + iVar40) & 0xfffffff0);
      in_vs43 = auVar62 & (undefined1  [16])0xffffffff | auVar62 << 0x20 |
                (auVar62 & (undefined1  [16])0xffffffff) << 0x40 | auVar62 << 0x60;
      auVar62 = auVar48 & (undefined1  [16])0xffffffff | auVar48 << 0x20 |
                (auVar48 & (undefined1  [16])0xffffffff) << 0x40 | auVar48 << 0x60;
      in_register_000101a0 = fVar94 * auVar92._4_4_;
      in_register_000101a4 = fVar94 * auVar92._12_4_;
      in_register_000101a8 = fVar138 * auVar92._0_4_;
      in_vr26 = fVar95 * auVar92._8_4_;
      vectorSubtractFloatingPoint(in_vs59,in_vs62);
      in_vs41 = vectorSubtractFloatingPoint(in_vs58,in_vs60);
      auVar97 = vectorMultiplyAddFloatingPoint(auVar48,in_vs43,in_vs41);
      auVar108._8_8_ = auVar92._8_8_;
      auVar108._4_4_ = fVar95 * auVar80._4_4_ + auVar92._4_4_;
      auVar108._0_4_ = fVar94 * auVar80._0_4_ + auVar92._0_4_;
      auVar109._0_8_ = auVar108._0_8_;
      auVar109._8_4_ = fVar138 * auVar80._8_4_ + auVar92._8_4_;
      auVar109._12_4_ = fVar96 * auVar80._12_4_ + auVar92._12_4_;
      auVar48 = vectorRotateLeftImmediateMaskInsert128(auVar109,in_vr25,1,0);
      *(undefined1 (*) [16])(iVar40 + iVar28 + 0x10 & 0xfffffff0) = auVar48;
      fVar49 = fVar90 * fVar90 + fVar123 * fVar123 + fVar124 * fVar124 + fVar125 * fVar125;
      auVar48 = vectorReciprocalSquareRootEstimateFloatingPoint(in_vs55);
      auVar81._8_8_ = auVar80._8_8_;
      auVar81._4_4_ = fVar49 * *(float *)(((uint)(&DAT_820681f0 + iVar40) & 0xfffffff0) + 4);
      auVar81._0_4_ = fVar49 * 0.0;
      auVar18._0_8_ = auVar81._0_8_;
      auVar18._8_4_ = fVar49 * *(float *)(((uint)(&DAT_820681f0 + iVar40) & 0xfffffff0) + 8);
      lVar30 = auVar18._4_8_ << 0x20;
      uVar51 = 0;
      if (auVar91._0_4_ == fVar49) {
        uVar51 = 0xffffffff;
      }
      uVar53 = 0;
      if (auVar91._4_4_ == fVar49) {
        uVar53 = 0xffffffff;
      }
      uVar54 = 0;
      if (auVar91._8_4_ == fVar49) {
        uVar54 = 0xffffffff;
      }
      auVar75._8_8_ = auVar74._8_8_;
      auVar75._4_4_ = uVar53;
      auVar75._0_4_ = uVar51;
      auVar19._0_8_ = auVar75._0_8_;
      auVar19._8_4_ = uVar54;
      lVar32 = auVar19._4_8_ << 0x20;
      auVar43._4_4_ = fVar95 * fVar95;
      auVar43._0_4_ = fVar94 * fVar94;
      auVar20._0_8_ = auVar43._0_8_;
      auVar20._8_4_ = fVar138 * fVar138;
      auVar87._8_8_ = auVar20._4_8_ << 0x20;
      in_vs39 = vectorNegativeMultiplySubtractFloatingPoint(auVar62,in_vs43,auVar97);
      auVar43 = vectorMultiplyAddFloatingPoint(auVar48,in_vs39,auVar48);
      auVar87._4_4_ = fVar95 * fVar95;
      auVar87._0_4_ = fVar94 * fVar94;
      in_vr11._0_8_ = auVar87._0_8_;
      in_vr11._8_4_ = fVar138 * fVar138;
      in_vr11._12_4_ = fVar96 * fVar96;
      auVar48 = vectorNegativeMultiplySubtractFloatingPoint(auVar62,in_vs43,auVar97);
      in_vs32 = vectorMultiplyAddFloatingPoint(auVar43,auVar48,auVar43);
      in_vs45 = vectorConditionalSelect(in_vs32,auVar46,in_vs40);
      auVar43 = in_vs45 >> 0x60;
      in_vs54 = auVar43 & (undefined1  [16])0xffffffff | auVar43 << 0x20 | auVar43 << 0x40 |
                auVar43 << 0x60;
      pfVar14 = (float *)(iVar40 + iVar28 + 0x10 & 0xfffffff0);
      *pfVar14 = fVar90 * in_register_00010160;
      pfVar14[1] = fVar123 * in_register_00010164;
      pfVar14[2] = fVar124 * in_register_00010168;
      pfVar14[3] = fVar125 * in_vr22;
      auVar43 = auVar91;
    }
    if (*(char *)((int)psVar12 + 0x81) != '\0') {
      sVar1 = psVar12[2];
      iVar40 = piVar13[7];
      iVar28 = (int)in_r0;
      pfVar14 = (float *)((int)psVar12 + iVar28 + 0x50 & 0xfffffff0);
      fVar90 = *pfVar14;
      fVar94 = pfVar14[1];
      fVar95 = pfVar14[2];
      in_vr11 = *(undefined1 (*) [16])((int)psVar12 + iVar28 + 0x70 & 0xfffffff0);
      auVar82._4_4_ = fVar90;
      auVar82._8_8_ = lVar30;
      auVar82._0_4_ = fVar90;
      auVar83._0_8_ = auVar82._0_8_;
      auVar83._8_4_ = fVar95;
      auVar83._12_4_ = fVar94;
      fVar49 = fVar90 * in_vr11._0_4_ + fVar94 * in_vr11._4_4_ + fVar95 * in_vr11._8_4_ +
               pfVar14[3] * in_vr11._12_4_;
      auVar76._4_4_ = fVar49;
      auVar76._8_8_ = lVar32;
      auVar76._0_4_ = fVar49;
      auVar77._0_8_ = auVar76._0_8_;
      auVar77._8_4_ = fVar49;
      auVar77._12_4_ = fVar49;
      in_vs45 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
      auVar91 = vectorSubtractFloatingPoint(in_vs36,in_vs37);
      auVar91 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs45,auVar91);
      auVar84._8_8_ = auVar83._8_8_;
      auVar84._4_4_ = fVar94 * in_vr11._4_4_ + fVar90;
      auVar84._0_4_ = fVar90 * in_vr11._0_4_ + fVar90;
      auVar85._0_8_ = auVar84._0_8_;
      auVar85._8_4_ = fVar95 * in_vr11._8_4_ + fVar95;
      auVar85._12_4_ = pfVar14[3] * in_vr11._12_4_ + fVar94;
      auVar48 = vectorRotateLeftImmediateMaskInsert128(auVar85,auVar77,1,0);
      *(undefined1 (*) [16])((uint)(auStack_180 + iVar28) & 0xfffffff0) = auVar48;
      if ((*(uint *)(sVar1 * 4 + iVar40) & 2) == 0) {
        iVar40 = sVar1 * 0x30 + piVar13[4];
      }
      else {
        iVar40 = func_0x8262c118(param_3);
      }
      iVar28 = (int)in_r0;
      puVar4 = (undefined4 *)(iVar28 + iVar40 & 0xfffffff0);
      uVar51 = puVar4[1];
      uVar53 = puVar4[2];
      uVar54 = puVar4[3];
      fVar49 = *(float *)(psVar12 + 0x18);
      puVar16 = (undefined4 *)((uint)(auStack_1d0 + iVar28) & 0xfffffff0);
      *puVar16 = *puVar4;
      puVar16[1] = uVar51;
      puVar16[2] = uVar53;
      puVar16[3] = uVar54;
      puVar4 = (undefined4 *)(iVar28 + iVar40 + 0x10 & 0xfffffff0);
      uVar51 = puVar4[1];
      uVar53 = puVar4[2];
      uVar54 = puVar4[3];
      puVar16 = (undefined4 *)((uint)(auStack_1c0 + iVar28) & 0xfffffff0);
      *puVar16 = *puVar4;
      puVar16[1] = uVar51;
      puVar16[2] = uVar53;
      puVar16[3] = uVar54;
      puVar4 = (undefined4 *)(iVar40 + 0x20U & 0xfffffff0);
      uVar51 = puVar4[1];
      uVar53 = puVar4[2];
      uVar54 = puVar4[3];
      puVar16 = (undefined4 *)((uint)(auStack_1b0 + iVar28) & 0xfffffff0);
      *puVar16 = *puVar4;
      puVar16[1] = uVar51;
      puVar16[2] = uVar53;
      puVar16[3] = uVar54;
      func_0x824bf628((double)fVar49,uVar26 - 0x1c0,iVar40 + 0x10,uVar26 - 0x180);
      sVar1 = psVar12[2];
      uVar31 = (longlong)sVar1 + 1;
      iVar40 = (int)(((longlong)sVar1 & 0x3fffffffU) << 2);
      uVar15 = *(uint *)(*piVar13 + 0x1c);
      *(uint *)(piVar13[7] + iVar40) = *(uint *)(piVar13[7] + iVar40) | 4;
      if ((int)uVar31 < (int)uVar15) {
        lVar36 = (uVar31 & 0x3fffffff) << 2;
        lVar32 = (uVar31 & 0x7fffffff) << 1;
        lVar37 = (uVar31 + (uVar31 & 0x7fffffff) * 2 & 0xfffffff) << 4;
        lVar30 = uVar15 - uVar31;
        do {
          uVar129 = in_vr57._8_8_;
          uVar122 = in_vr25._8_8_;
          sVar3 = *(short *)(*(int *)(*piVar13 + 0xc) + (int)lVar32);
          if ((sVar3 != -1) && (iVar28 = piVar13[7], (*(uint *)(sVar3 * 4 + iVar28) & 4) != 0)) {
            iVar29 = (int)lVar36;
            if ((*(uint *)(iVar28 + iVar29) & 1) != 0) {
              iVar24 = (int)lVar37;
              iVar25 = piVar13[4] + iVar24;
              if (sVar3 == -1) {
                iVar28 = (int)in_r0;
                puVar4 = (undefined4 *)(iVar28 + iVar25 & 0xfffffff0);
                uVar51 = puVar4[1];
                uVar53 = puVar4[2];
                uVar54 = puVar4[3];
                iVar24 = piVar13[1] + iVar24;
                puVar16 = (undefined4 *)(iVar28 + iVar24 & 0xfffffff0);
                *puVar16 = *puVar4;
                puVar16[1] = uVar51;
                puVar16[2] = uVar53;
                puVar16[3] = uVar54;
                puVar4 = (undefined4 *)(iVar28 + iVar25 + 0x10 & 0xfffffff0);
                uVar51 = puVar4[1];
                uVar53 = puVar4[2];
                uVar54 = puVar4[3];
                puVar16 = (undefined4 *)(iVar24 + 0x10U & 0xfffffff0);
                *puVar16 = *puVar4;
                puVar16[1] = uVar51;
                puVar16[2] = uVar53;
                puVar16[3] = uVar54;
                puVar4 = (undefined4 *)(iVar25 + 0x20U & 0xfffffff0);
                uVar51 = puVar4[1];
                uVar53 = puVar4[2];
                uVar54 = puVar4[3];
                puVar16 = (undefined4 *)(iVar24 + 0x20U & 0xfffffff0);
                *puVar16 = *puVar4;
                puVar16[1] = uVar51;
                puVar16[2] = uVar53;
                puVar16[3] = uVar54;
              }
              else {
                if ((*(uint *)(sVar3 * 4 + iVar28) & 2) == 0) {
                  iVar28 = ((int)sVar3 + sVar3 * 2) * 0x10 + piVar13[4];
                  in_vs41 = auVar91;
                }
                else {
                  iVar28 = func_0x8262c118(param_3);
                  uVar129 = in_vr57._8_8_;
                  uVar122 = in_vr25._8_8_;
                  in_vs41 = auVar91;
                }
                iVar21 = (int)in_r0;
                pfVar14 = (float *)(iVar21 + iVar28 & 0xfffffff0);
                pfVar22 = (float *)((uint)(&DAT_8206b3f0 + iVar21) & 0xfffffff0);
                fVar138 = *pfVar22;
                fVar96 = pfVar22[1];
                fVar86 = pfVar22[2];
                fVar88 = pfVar22[3];
                pfVar22 = (float *)(iVar21 + iVar28 + 0x10 & 0xfffffff0);
                in_vs32 = in_vs45 ^ in_vs32;
                auVar48 = in_vs45 & (undefined1  [16])0xffffffff | in_vs45 << 0x20 |
                          (in_vs45 & (undefined1  [16])0xffffffff) << 0x40 | in_vs45 << 0x60;
                auVar92 = vectorRotateLeftImmediateMaskInsert128
                                    (*(undefined1 (*) [16])(iVar28 + 0x20U & 0xfffffff0),
                                     _DAT_82068260,1,0);
                pfVar23 = (float *)((uint)(&DAT_82068180 + iVar21) & 0xfffffff0);
                in_vs37 = vectorMultiplyAddFloatingPoint(auVar48,auVar48,in_vs40);
                auVar62 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                          (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
                in_register_000101a0 = *pfVar14 * pfVar22[1];
                in_register_000101a4 = pfVar14[1] * pfVar22[3];
                in_register_000101a8 = pfVar14[2] * *pfVar22;
                in_vr26 = pfVar14[1] * pfVar22[2];
                auVar127._4_4_ = fVar138;
                auVar127._8_8_ = uVar122;
                auVar127._0_4_ = fVar138;
                in_vr25._0_8_ = auVar127._0_8_;
                in_vr25._8_4_ = fVar86;
                in_vr25._12_4_ = fVar96;
                auVar91 = vectorReciprocalEstimateFloatingPoint(in_vs41);
                vectorMultiplyAddFloatingPoint(auVar62,auVar62,in_vs40);
                iVar24 = piVar13[1] + iVar24;
                in_vs34 = in_vs34 >> 0x60;
                in_vs34 = in_vs34 & (undefined1  [16])0xffffffff | in_vs34 << 0x20 | in_vs34 << 0x40
                          | in_vs34 << 0x60;
                in_vs36 = vectorSubtractFloatingPoint(in_vs58,in_vs60);
                in_vs39 = vectorNegativeMultiplySubtractFloatingPoint(auVar91,in_vs41,in_vs39);
                in_vs35 = vectorMultiplyAddFloatingPoint(in_vs34,in_vs45,in_vs35);
                auVar97 = vectorSubtractFloatingPoint(in_vs53,in_vs54);
                auVar118._8_8_ = in_vr20._8_8_;
                auVar118._4_4_ = pfVar23[1] * auVar92._4_4_ + in_vr20._4_4_;
                auVar118._0_4_ = *pfVar23 * auVar92._0_4_ + in_vr20._0_4_;
                auVar119._0_8_ = auVar118._0_8_;
                auVar119._8_4_ = pfVar23[2] * auVar92._8_4_ + in_vr20._8_4_;
                auVar119._12_4_ = pfVar23[3] * auVar92._12_4_ + in_vr20._12_4_;
                in_vs40 = vectorMultiplyAddFloatingPoint(auVar48,in_vs36,in_vs35);
                auVar48 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs37,in_vs41);
                in_vr20 = vectorRotateLeftImmediateMaskInsert128(auVar119,auVar43,1,0);
                auVar92 = vectorAddFloatingPoint(in_vs40,in_vs40);
                auVar48 = vectorMultiplyAddFloatingPoint(auVar62,auVar97,auVar48);
                auVar97 = vectorAddFloatingPoint(auVar48,auVar48);
                vectorAddFloatingPoint(auVar92 ^ in_vs38,auVar97);
                pfVar14 = (float *)(iVar21 + iVar24 & 0xfffffff0);
                *pfVar14 = in_register_00010100;
                pfVar14[1] = in_register_00010104;
                pfVar14[2] = in_register_00010108;
                pfVar14[3] = in_vr16;
                auVar97 = *(undefined1 (*) [16])(iVar21 + iVar25 + 0x10 & 0xfffffff0);
                fVar90 = auVar97._4_4_;
                fVar94 = auVar97._8_4_;
                fVar95 = auVar97._0_4_;
                fVar49 = fVar138 * fVar95 + fVar96 * fVar90 + fVar86 * fVar94;
                in_vs45 = vectorMultiplyAddFloatingPoint(auVar48,auVar62,auVar91);
                auVar110._8_8_ = auVar97._8_8_;
                auVar110._4_4_ = fVar96 * in_vr11._4_4_ + fVar90;
                auVar110._0_4_ = fVar138 * in_vr11._0_4_ + fVar95;
                auVar111._0_8_ = auVar110._0_8_;
                auVar111._8_4_ = fVar86 * in_vr11._8_4_ + fVar94;
                auVar111._12_4_ = fVar88 * in_vr11._12_4_ + auVar97._12_4_;
                auVar8._0_4_ = fVar138 * fVar95 - fVar49;
                auVar8._4_4_ = fVar96 * fVar90 - fVar49;
                auVar8._8_4_ = fVar86 * fVar94 - fVar49;
                auVar8._12_4_ = fVar88 * auVar97._12_4_ - fVar49;
                auVar48 = vectorRotateLeftImmediateMaskInsert128(auVar111,auVar8,1,0);
                *(undefined1 (*) [16])(iVar24 + 0x10U & 0xfffffff0) = auVar48;
                in_vs58 = altv207_13(in_vs62,in_vs53);
                auVar136._4_4_ = in_vr20._4_4_ * in_register_000103a4;
                auVar136._8_8_ = uVar129;
                auVar136._0_4_ = in_vr20._0_4_ * in_register_000103a0;
                in_vr57._0_8_ = auVar136._0_8_;
                in_vr57._8_4_ = in_vr20._8_4_ * in_register_000103a8;
                in_vr57._12_4_ = in_vr20._12_4_ * in_vr58;
                *(undefined1 (*) [16])(iVar24 + 0x20U & 0xfffffff0) = in_vr57;
                in_vs52 = auVar91;
              }
              *(uint *)(piVar13[7] + iVar29) = *(uint *)(piVar13[7] + iVar29) & 0xfffffffe;
            }
            *(uint *)(piVar13[7] + iVar29) = *(uint *)(piVar13[7] + iVar29) | 4;
            *(undefined1 *)(piVar13 + 10) = 0;
          }
          lVar30 = lVar30 + -1;
          lVar32 = lVar32 + 2;
          lVar37 = lVar37 + 0x30;
          lVar36 = lVar36 + 4;
        } while (lVar30 != 0);
        if ((int)uVar31 < (int)uVar15) {
          lVar32 = uVar15 - uVar31;
          lVar30 = (uVar31 & 0x3fffffff) << 2;
          do {
            uVar15 = *(uint *)(piVar13[7] + (int)lVar30);
            if ((uVar15 & 4) != 0) {
              *(uint *)(piVar13[7] + (int)lVar30) = uVar15 & 0xfffffff9 | 2;
            }
            lVar30 = lVar30 + 4;
            lVar32 = lVar32 + -1;
          } while (lVar32 != 0);
        }
      }
      iVar29 = ((int)sVar1 + sVar1 * 2) * 0x10 + piVar13[4];
      iVar28 = (int)in_r0;
      puVar4 = (undefined4 *)((uint)(auStack_1d0 + iVar28) & 0xfffffff0);
      uVar51 = puVar4[1];
      uVar53 = puVar4[2];
      uVar54 = puVar4[3];
      puVar16 = (undefined4 *)(iVar28 + iVar29 & 0xfffffff0);
      *puVar16 = *puVar4;
      puVar16[1] = uVar51;
      puVar16[2] = uVar53;
      puVar16[3] = uVar54;
      puVar4 = (undefined4 *)((uint)(auStack_1c0 + iVar28) & 0xfffffff0);
      uVar51 = puVar4[1];
      uVar53 = puVar4[2];
      uVar54 = puVar4[3];
      puVar16 = (undefined4 *)(iVar29 + 0x10U & 0xfffffff0);
      *puVar16 = *puVar4;
      puVar16[1] = uVar51;
      puVar16[2] = uVar53;
      puVar16[3] = uVar54;
      auVar91 = *(undefined1 (*) [16])((uint)(auStack_1b0 + iVar28) & 0xfffffff0);
      *(undefined1 (*) [16])(iVar29 + 0x20U & 0xfffffff0) = auVar91;
      *(undefined4 *)(piVar13[7] + iVar40) = 1;
      *(undefined1 *)((int)piVar13 + 0x29) = 0;
    }
    uVar122 = in_vr125._8_8_;
    uVar129 = in_vr126._8_8_;
    if ((ushort)psVar12[3] < 0x8000) {
      sVar1 = *psVar12;
      if ((*(uint *)(sVar1 * 4 + piVar13[7]) & 2) == 0) {
        iVar40 = ((int)sVar1 + sVar1 * 2) * 0x10 + piVar13[4];
      }
      else {
        iVar40 = func_0x8262c118(param_3);
        uVar122 = in_vr125._8_8_;
        uVar129 = in_vr126._8_8_;
      }
      uVar2 = psVar12[3];
      fVar138 = auVar44._12_4_;
      auVar172._4_4_ = fVar138;
      auVar172._8_8_ = uVar129;
      auVar172._0_4_ = fVar138;
      auVar173._0_8_ = auVar172._0_8_;
      auVar173._8_4_ = fVar138;
      auVar173._12_4_ = fVar138;
      pfVar14 = (float *)((int)in_r0 + iVar40 + 0x10 & 0xfffffff0);
      fVar96 = *pfVar14;
      fVar86 = pfVar14[1];
      fVar88 = pfVar14[2];
      fVar89 = pfVar14[3];
      auVar62 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
      uVar31 = (longlong)(short)uVar2 + 1;
      uVar15 = *(uint *)(*piVar13 + 0x1c);
      iVar28 = (int)(((longlong)(short)uVar2 & 0x3fffffffU) << 2);
      pfVar14 = (float *)((int)in_r0 + iVar40 & 0xfffffff0);
      fVar49 = *pfVar14;
      fVar90 = pfVar14[1];
      fVar94 = pfVar14[2];
      fVar95 = pfVar14[3];
      vectorMultiplyAddFloatingPoint(auVar62,auVar62,in_vs45);
      pfVar14 = (float *)(iVar40 + 0x20U & 0xfffffff0);
      fVar139 = *pfVar14;
      fVar123 = pfVar14[1];
      fVar124 = pfVar14[2];
      fVar125 = pfVar14[3];
      *(uint *)(piVar13[7] + iVar28) = *(uint *)(piVar13[7] + iVar28) | 4;
      auVar165._4_4_ = fVar123 * fVar146;
      auVar165._8_8_ = uVar122;
      auVar165._0_4_ = fVar139 * fVar145;
      in_vr125._0_8_ = auVar165._0_8_;
      in_vr125._8_4_ = fVar124 * fVar147;
      in_vr125._12_4_ = fVar125 * fVar148;
      auVar92 = vectorSubtractFloatingPoint(in_vs37,in_vs36);
      auVar97 = vectorSubtractFloatingPoint(in_vs62,in_vs63);
      auVar48 = vectorSubtractFloatingPoint(in_vs59,in_vs60);
      in_vs41 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs41,in_vs40);
      in_vs45 = vectorMultiplyAddFloatingPoint(auVar62,auVar97,in_vs41);
      auVar174._8_8_ = auVar173._8_8_;
      auVar174._4_4_ = fVar86 * fVar138 + auVar44._4_4_ * auVar91._4_4_ + auVar130._8_4_;
      auVar174._0_4_ = fVar96 * fVar138 + auVar44._0_4_ * auVar91._0_4_ + auVar130._0_4_;
      auVar175._0_8_ = auVar174._0_8_;
      auVar175._8_4_ = fVar88 * fVar138 + auVar44._8_4_ * auVar91._8_4_ + auVar130._12_4_;
      auVar175._12_4_ = fVar89 * fVar138 + fVar138 * auVar91._12_4_ + auVar130._4_4_;
      vectorAddFloatingPoint(in_vs45,in_vs45);
      auVar6._0_4_ = in_register_000101a0;
      auVar6._4_4_ = in_register_000101a4;
      auVar6._8_4_ = in_register_000101a8;
      auVar6._12_4_ = in_vr26;
      auVar130 = vectorRotateLeftImmediateMaskInsert128(auVar175,auVar6,1,0);
      fVar49 = fVar49 + in_vr25._0_4_;
      fVar90 = fVar90 + in_vr25._4_4_;
      fVar94 = fVar94 + in_vr25._8_4_;
      fVar95 = fVar95 + in_vr25._12_4_;
      if ((int)uVar31 < (int)uVar15) {
        lVar36 = (uVar31 & 0x3fffffff) << 2;
        lVar32 = (uVar31 & 0x7fffffff) << 1;
        lVar37 = (uVar31 + (uVar31 & 0x7fffffff) * 2 & 0xfffffff) << 4;
        lVar30 = uVar15 - uVar31;
        do {
          uVar129 = in_vr57._8_8_;
          uVar122 = in_vr25._8_8_;
          sVar1 = *(short *)(*(int *)(*piVar13 + 0xc) + (int)lVar32);
          if ((sVar1 != -1) && (iVar40 = piVar13[7], (*(uint *)(sVar1 * 4 + iVar40) & 4) != 0)) {
            iVar29 = (int)lVar36;
            if ((*(uint *)(iVar40 + iVar29) & 1) != 0) {
              iVar24 = (int)lVar37;
              iVar25 = piVar13[4] + iVar24;
              if (sVar1 == -1) {
                iVar40 = (int)in_r0;
                puVar4 = (undefined4 *)(iVar40 + iVar25 & 0xfffffff0);
                uVar51 = puVar4[1];
                uVar53 = puVar4[2];
                uVar54 = puVar4[3];
                iVar24 = piVar13[1] + iVar24;
                puVar16 = (undefined4 *)(iVar40 + iVar24 & 0xfffffff0);
                *puVar16 = *puVar4;
                puVar16[1] = uVar51;
                puVar16[2] = uVar53;
                puVar16[3] = uVar54;
                puVar4 = (undefined4 *)(iVar40 + iVar25 + 0x10 & 0xfffffff0);
                uVar51 = puVar4[1];
                uVar53 = puVar4[2];
                uVar54 = puVar4[3];
                puVar16 = (undefined4 *)(iVar24 + 0x10U & 0xfffffff0);
                *puVar16 = *puVar4;
                puVar16[1] = uVar51;
                puVar16[2] = uVar53;
                puVar16[3] = uVar54;
                auVar91 = *(undefined1 (*) [16])(iVar25 + 0x20U & 0xfffffff0);
                *(undefined1 (*) [16])(iVar24 + 0x20U & 0xfffffff0) = auVar91;
              }
              else {
                if ((*(uint *)(sVar1 * 4 + iVar40) & 2) == 0) {
                  iVar40 = ((int)sVar1 + sVar1 * 2) * 0x10 + piVar13[4];
                  in_vs41 = auVar48;
                }
                else {
                  iVar40 = func_0x8262c118(param_3);
                  uVar129 = in_vr57._8_8_;
                  uVar122 = in_vr25._8_8_;
                  in_vs41 = auVar48;
                }
                auVar91 = _DAT_82068260;
                iVar21 = (int)in_r0;
                pfVar14 = (float *)(iVar21 + iVar40 & 0xfffffff0);
                pfVar22 = (float *)((uint)(&DAT_8206b3f0 + iVar21) & 0xfffffff0);
                fVar146 = *pfVar22;
                fVar147 = pfVar22[1];
                fVar148 = pfVar22[2];
                fVar138 = pfVar22[3];
                pfVar22 = (float *)(iVar21 + iVar40 + 0x10 & 0xfffffff0);
                in_vs32 = in_vs45 ^ in_vs32;
                auVar44 = in_vs45 & (undefined1  [16])0xffffffff | in_vs45 << 0x20 |
                          (in_vs45 & (undefined1  [16])0xffffffff) << 0x40 | in_vs45 << 0x60;
                auVar46 = vectorRotateLeftImmediateMaskInsert128
                                    (*(undefined1 (*) [16])(iVar40 + 0x20U & 0xfffffff0),
                                     _DAT_82068260,1,0);
                pfVar23 = (float *)((uint)(&DAT_82068180 + iVar21) & 0xfffffff0);
                in_vs37 = vectorMultiplyAddFloatingPoint(auVar44,auVar44,in_vs40);
                auVar62 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                          (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
                in_register_000101a0 = *pfVar14 * pfVar22[1];
                in_register_000101a4 = pfVar14[1] * pfVar22[3];
                in_register_000101a8 = pfVar14[2] * *pfVar22;
                in_vr26 = pfVar14[1] * pfVar22[2];
                auVar128._4_4_ = fVar146;
                auVar128._8_8_ = uVar122;
                auVar128._0_4_ = fVar146;
                in_vr25._0_8_ = auVar128._0_8_;
                in_vr25._8_4_ = fVar148;
                in_vr25._12_4_ = fVar147;
                auVar48 = vectorReciprocalEstimateFloatingPoint(in_vs41);
                vectorMultiplyAddFloatingPoint(auVar62,auVar62,in_vs40);
                iVar24 = piVar13[1] + iVar24;
                in_vs34 = in_vs34 >> 0x60;
                in_vs34 = in_vs34 & (undefined1  [16])0xffffffff | in_vs34 << 0x20 | in_vs34 << 0x40
                          | in_vs34 << 0x60;
                in_vs36 = vectorSubtractFloatingPoint(auVar92,in_vs60);
                in_vs39 = vectorNegativeMultiplySubtractFloatingPoint(auVar48,in_vs41,in_vs39);
                in_vs35 = vectorMultiplyAddFloatingPoint(in_vs34,in_vs45,in_vs35);
                auVar97 = vectorSubtractFloatingPoint(in_vs53,in_vs54);
                auVar120._8_8_ = in_vr20._8_8_;
                auVar120._4_4_ = pfVar23[1] * auVar46._4_4_ + in_vr20._4_4_;
                auVar120._0_4_ = *pfVar23 * auVar46._0_4_ + in_vr20._0_4_;
                auVar121._0_8_ = auVar120._0_8_;
                auVar121._8_4_ = pfVar23[2] * auVar46._8_4_ + in_vr20._8_4_;
                auVar121._12_4_ = pfVar23[3] * auVar46._12_4_ + in_vr20._12_4_;
                in_vs40 = vectorMultiplyAddFloatingPoint(auVar44,in_vs36,in_vs35);
                auVar44 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs37,in_vs41);
                in_vr20 = vectorRotateLeftImmediateMaskInsert128(auVar121,auVar43,1,0);
                auVar92 = vectorAddFloatingPoint(in_vs40,in_vs40);
                auVar44 = vectorMultiplyAddFloatingPoint(auVar62,auVar97,auVar44);
                auVar97 = vectorAddFloatingPoint(auVar44,auVar44);
                vectorAddFloatingPoint(auVar92 ^ in_vs38,auVar97);
                pfVar14 = (float *)(iVar21 + iVar24 & 0xfffffff0);
                *pfVar14 = in_register_00010100;
                pfVar14[1] = in_register_00010104;
                pfVar14[2] = in_register_00010108;
                pfVar14[3] = in_vr16;
                auVar97 = *(undefined1 (*) [16])(iVar21 + iVar25 + 0x10 & 0xfffffff0);
                fVar96 = auVar97._0_4_;
                fVar86 = auVar97._4_4_;
                fVar88 = auVar97._8_4_;
                fVar145 = fVar146 * fVar96 + fVar147 * fVar86 + fVar148 * fVar88;
                in_vs45 = vectorMultiplyAddFloatingPoint(auVar44,auVar62,auVar48);
                auVar112._8_8_ = auVar97._8_8_;
                auVar112._4_4_ = fVar147 * in_vr11._4_4_ + fVar86;
                auVar112._0_4_ = fVar146 * in_vr11._0_4_ + fVar96;
                auVar113._0_8_ = auVar112._0_8_;
                auVar113._8_4_ = fVar148 * in_vr11._8_4_ + fVar88;
                auVar113._12_4_ = fVar138 * in_vr11._12_4_ + auVar97._12_4_;
                auVar9._0_4_ = fVar146 * fVar96 - fVar145;
                auVar9._4_4_ = fVar147 * fVar86 - fVar145;
                auVar9._8_4_ = fVar148 * fVar88 - fVar145;
                auVar9._12_4_ = fVar138 * auVar97._12_4_ - fVar145;
                auVar44 = vectorRotateLeftImmediateMaskInsert128(auVar113,auVar9,1,0);
                *(undefined1 (*) [16])(iVar24 + 0x10U & 0xfffffff0) = auVar44;
                auVar92 = altv207_13(in_vs62,in_vs53);
                auVar137._4_4_ = in_vr20._4_4_ * in_register_000103a4;
                auVar137._8_8_ = uVar129;
                auVar137._0_4_ = in_vr20._0_4_ * in_register_000103a0;
                in_vr57._0_8_ = auVar137._0_8_;
                in_vr57._8_4_ = in_vr20._8_4_ * in_register_000103a8;
                in_vr57._12_4_ = in_vr20._12_4_ * in_vr58;
                *(undefined1 (*) [16])(iVar24 + 0x20U & 0xfffffff0) = in_vr57;
                in_vs52 = auVar48;
              }
              *(uint *)(piVar13[7] + iVar29) = *(uint *)(piVar13[7] + iVar29) & 0xfffffffe;
            }
            *(uint *)(piVar13[7] + iVar29) = *(uint *)(piVar13[7] + iVar29) | 4;
            *(undefined1 *)(piVar13 + 10) = 0;
          }
          lVar30 = lVar30 + -1;
          lVar32 = lVar32 + 2;
          lVar37 = lVar37 + 0x30;
          lVar36 = lVar36 + 4;
        } while (lVar30 != 0);
        if ((int)uVar31 < (int)uVar15) {
          lVar32 = uVar15 - uVar31;
          lVar30 = (uVar31 & 0x3fffffff) << 2;
          do {
            uVar15 = *(uint *)(piVar13[7] + (int)lVar30);
            if ((uVar15 & 4) != 0) {
              *(uint *)(piVar13[7] + (int)lVar30) = uVar15 & 0xfffffff9 | 2;
            }
            lVar30 = lVar30 + 4;
            lVar32 = lVar32 + -1;
          } while (lVar32 != 0);
        }
      }
      iVar40 = ((int)(short)uVar2 + (short)uVar2 * 2) * 0x10 + piVar13[4];
      *(undefined1 (*) [16])(iVar40 + 0x10U & 0xfffffff0) = auVar130;
      *(undefined1 (*) [16])(iVar40 + 0x20U & 0xfffffff0) = in_vr125;
      pfVar14 = (float *)((int)in_r0 + iVar40 & 0xfffffff0);
      *pfVar14 = fVar49;
      pfVar14[1] = fVar90;
      pfVar14[2] = fVar94;
      pfVar14[3] = fVar95;
      *(undefined4 *)(piVar13[7] + iVar28) = 1;
      *(undefined1 *)((int)piVar13 + 0x29) = 0;
    }
    auVar144 = auVar180._4_12_;
    uVar122 = in_vr125._8_8_;
    if (*puVar34 < 0x8000) {
      sVar1 = psVar12[1];
      if ((*(uint *)(sVar1 * 4 + piVar13[7]) & 2) == 0) {
        iVar40 = ((int)sVar1 + sVar1 * 2) * 0x10 + piVar13[4];
      }
      else {
        iVar40 = func_0x8262c118(param_3);
        auVar144 = auVar180._4_12_;
        uVar122 = in_vr125._8_8_;
      }
      fVar49 = auVar45._12_4_;
      auVar166._4_4_ = fVar49;
      auVar166._8_8_ = uVar122;
      auVar166._0_4_ = fVar49;
      auVar167._0_8_ = auVar166._0_8_;
      auVar167._8_4_ = fVar49;
      auVar167._12_4_ = fVar49;
      iVar28 = (int)in_r0;
      pfVar14 = (float *)(iVar28 + iVar40 & 0xfffffff0);
      fVar145 = *pfVar14;
      fVar146 = pfVar14[1];
      fVar147 = pfVar14[2];
      fVar148 = pfVar14[3];
      pfVar14 = (float *)(iVar28 + iVar40 + 0x10 & 0xfffffff0);
      fVar90 = *pfVar14;
      fVar94 = pfVar14[1];
      fVar95 = pfVar14[2];
      fVar138 = pfVar14[3];
      auVar180 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                 (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
      uVar2 = *puVar34;
      uVar15 = *(uint *)(*piVar13 + 0x1c);
      pfVar14 = (float *)(iVar40 + 0x20U & 0xfffffff0);
      vectorMultiplyAddFloatingPoint(auVar180,auVar180,in_vs45);
      uVar31 = (longlong)(short)uVar2 + 1;
      fVar140 = *pfVar14 * fVar140;
      fVar141 = pfVar14[1] * fVar141;
      fVar142 = pfVar14[2] * fVar142;
      fVar143 = pfVar14[3] * fVar143;
      iVar40 = (int)(((longlong)(short)uVar2 & 0x3fffffffU) << 2);
      *(uint *)(piVar13[7] + iVar40) = *(uint *)(piVar13[7] + iVar40) | 4;
      vectorSubtractFloatingPoint(in_vs36,in_vs35);
      auVar130 = vectorSubtractFloatingPoint(in_vs61,in_vs62);
      vectorSubtractFloatingPoint(in_vs59,in_vs60);
      auVar48 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs41,in_vs40);
      auVar180 = vectorMultiplyAddFloatingPoint(auVar180,auVar130,auVar48);
      auVar168._8_8_ = auVar167._8_8_;
      auVar168._4_4_ = fVar94 * fVar49 + auVar45._4_4_ * auVar91._4_4_ + auVar144._0_4_;
      auVar168._0_4_ = fVar90 * fVar49 + auVar45._0_4_ * auVar91._0_4_ + auVar144._4_4_;
      auVar169._0_8_ = auVar168._0_8_;
      auVar169._8_4_ = fVar95 * fVar49 + auVar45._8_4_ * auVar91._8_4_ + auVar144._8_4_;
      auVar169._12_4_ = fVar138 * fVar49 + fVar49 * auVar91._12_4_ + auVar144._0_4_;
      auVar91 = vectorAddFloatingPoint(auVar180,auVar180);
      auVar7._0_4_ = in_register_000101a0;
      auVar7._4_4_ = in_register_000101a4;
      auVar7._8_4_ = in_register_000101a8;
      auVar7._12_4_ = in_vr26;
      auVar45 = vectorRotateLeftImmediateMaskInsert128(auVar169,auVar7,1,0);
      fVar145 = fVar145 + in_vr25._0_4_;
      fVar146 = fVar146 + in_vr25._4_4_;
      fVar147 = fVar147 + in_vr25._8_4_;
      fVar148 = fVar148 + in_vr25._12_4_;
      if ((int)uVar31 < (int)uVar15) {
        lVar36 = (uVar31 & 0x3fffffff) << 2;
        lVar32 = (uVar31 & 0x7fffffff) << 1;
        lVar37 = (uVar31 + (uVar31 & 0x7fffffff) * 2 & 0xfffffff) << 4;
        lVar30 = uVar15 - uVar31;
        do {
          sVar1 = *(short *)(*(int *)(*piVar13 + 0xc) + (int)lVar32);
          if ((sVar1 != -1) && (iVar28 = piVar13[7], (*(uint *)(sVar1 * 4 + iVar28) & 4) != 0)) {
            iVar29 = (int)lVar36;
            if ((*(uint *)(iVar28 + iVar29) & 1) != 0) {
              lVar39 = (ulonglong)(uint)piVar13[4] + lVar37;
              iVar24 = (int)lVar39;
              if (sVar1 == -1) {
                puVar4 = (undefined4 *)((int)in_r0 + iVar24 & 0xfffffff0);
                uVar51 = puVar4[1];
                uVar53 = puVar4[2];
                uVar54 = puVar4[3];
                iVar28 = piVar13[1] + (int)lVar37;
                puVar16 = (undefined4 *)((int)in_r0 + iVar28 & 0xfffffff0);
                *puVar16 = *puVar4;
                puVar16[1] = uVar51;
                puVar16[2] = uVar53;
                puVar16[3] = uVar54;
                puVar4 = (undefined4 *)(iVar24 + 0x10U & 0xfffffff0);
                uVar51 = puVar4[1];
                uVar53 = puVar4[2];
                uVar54 = puVar4[3];
                puVar16 = (undefined4 *)(iVar28 + 0x10U & 0xfffffff0);
                *puVar16 = *puVar4;
                puVar16[1] = uVar51;
                puVar16[2] = uVar53;
                puVar16[3] = uVar54;
                puVar4 = (undefined4 *)(iVar24 + 0x20U & 0xfffffff0);
                uVar51 = puVar4[1];
                uVar53 = puVar4[2];
                uVar54 = puVar4[3];
                puVar16 = (undefined4 *)(iVar28 + 0x20U & 0xfffffff0);
                *puVar16 = *puVar4;
                puVar16[1] = uVar51;
                puVar16[2] = uVar53;
                puVar16[3] = uVar54;
              }
              else {
                if ((*(uint *)(sVar1 * 4 + iVar28) & 2) == 0) {
                  iVar28 = ((int)sVar1 + sVar1 * 2) * 0x10 + piVar13[4];
                }
                else {
                  iVar28 = func_0x8262c118(param_3);
                }
                auVar44 = _DAT_82068260;
                iVar25 = (int)in_r0;
                pfVar14 = (float *)((uint)(&DAT_82068200 + iVar25) & 0xfffffff0);
                fVar49 = *pfVar14;
                fVar90 = pfVar14[1];
                fVar94 = pfVar14[2];
                fVar95 = pfVar14[3];
                puVar4 = (undefined4 *)((uint)(&DAT_8206b3f0 + iVar25) & 0xfffffff0);
                uVar114 = puVar4[1];
                uVar115 = puVar4[2];
                uVar116 = puVar4[3];
                puVar16 = (undefined4 *)(iVar25 + iVar28 + 0x10 & 0xfffffff0);
                uVar51 = *puVar16;
                uVar53 = puVar16[1];
                uVar54 = puVar16[2];
                uVar55 = puVar16[3];
                auVar180 = in_vs32 ^ auVar180;
                auVar92 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                          (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
                vectorRotateLeftImmediateMaskInsert128
                          (*(undefined1 (*) [16])(iVar28 + 0x20U & 0xfffffff0),_DAT_82068260,1,0);
                vectorMultiplyAddFloatingPoint(auVar92,auVar92,in_vs39);
                auVar62 = vectorReciprocalEstimateFloatingPoint(auVar48);
                puVar16 = (undefined4 *)((uint)(auStack_1f0 + iVar25) & 0xfffffff0);
                *puVar16 = *puVar4;
                puVar16[1] = uVar114;
                puVar16[2] = uVar115;
                puVar16[3] = uVar116;
                uVar5 = piVar13[1];
                lVar38 = (ulonglong)uVar5 + lVar37;
                auVar130 = in_vs35 >> 0x60;
                auVar97 = auVar180 & (undefined1  [16])0xffffffff | auVar180 << 0x20 |
                          (auVar180 & (undefined1  [16])0xffffffff) << 0x40 | auVar180 << 0x60;
                in_vs35 = vectorSubtractFloatingPoint(in_vs55,auVar91);
                vectorMultiplyAddFloatingPoint(auVar97,auVar97,in_vs39);
                in_vs39 = vectorNegativeMultiplySubtractFloatingPoint(auVar62,auVar48,in_vs38);
                auVar62 = vectorMultiplyAddFloatingPoint
                                    (auVar130 & (undefined1  [16])0xffffffff | auVar130 << 0x20 |
                                     auVar130 << 0x40 | auVar130 << 0x60,in_vs32,in_vs34);
                auVar130 = vectorSubtractFloatingPoint(in_vs52,in_vs53);
                auVar176._8_8_ = auVar44._8_8_;
                auVar176._4_4_ = fVar90 * auVar44._4_4_ + auVar44._4_4_;
                auVar176._0_4_ = fVar49 * auVar44._0_4_ + auVar44._0_4_;
                auVar177._0_8_ = auVar176._0_8_;
                auVar177._8_4_ = fVar94 * auVar44._8_4_ + auVar44._8_4_;
                auVar177._12_4_ = fVar95 * auVar44._12_4_ + auVar44._12_4_;
                auVar44 = vectorMultiplyAddFloatingPoint(auVar92,in_vs35,auVar62);
                auVar180 = vectorMultiplyAddFloatingPoint(auVar180,in_vs36,auVar48);
                auVar62 = vectorRotateLeftImmediateMaskInsert128(auVar177,auVar43,1,0);
                *(undefined1 (*) [16])((int)local_1e0 + iVar25 & 0xfffffff0) = auVar62;
                in_vs32 = vectorAddFloatingPoint(auVar44,auVar44);
                auVar180 = vectorMultiplyAddFloatingPoint(auVar97,auVar130,auVar180);
                in_vs32 = in_vs32 ^ in_vs37;
                auVar130 = vectorAddFloatingPoint(auVar180,auVar180);
                puVar4 = (undefined4 *)((uint)(auStack_200 + iVar25) & 0xfffffff0);
                *puVar4 = uVar51;
                puVar4[1] = uVar53;
                puVar4[2] = uVar54;
                puVar4[3] = uVar55;
                vectorAddFloatingPoint(in_vs32,auVar130);
                pfVar14 = (float *)(uVar5 + (int)lVar37 & 0xfffffff0);
                *pfVar14 = in_register_00010110;
                pfVar14[1] = in_register_00010114;
                pfVar14[2] = in_register_00010118;
                pfVar14[3] = in_vr17;
                func_0x824bf138(lVar38 + 0x10,uVar26 - 0x1f0,lVar39 + 0x10);
                pfVar14 = (float *)(iVar24 + 0x20U & 0xfffffff0);
                fVar49 = pfVar14[1];
                fVar90 = pfVar14[2];
                fVar94 = pfVar14[3];
                pfVar22 = (float *)((int)lVar38 + 0x20U & 0xfffffff0);
                *pfVar22 = auVar62._0_4_ * *pfVar14;
                pfVar22[1] = auVar62._4_4_ * fVar49;
                pfVar22[2] = auVar62._8_4_ * fVar90;
                pfVar22[3] = auVar62._12_4_ * fVar94;
              }
              *(uint *)(piVar13[7] + iVar29) = *(uint *)(piVar13[7] + iVar29) & 0xfffffffe;
            }
            *(uint *)(piVar13[7] + iVar29) = *(uint *)(piVar13[7] + iVar29) | 4;
            *(undefined1 *)(piVar13 + 10) = 0;
          }
          iVar28 = (int)in_r0;
          lVar30 = lVar30 + -1;
          lVar32 = lVar32 + 2;
          lVar37 = lVar37 + 0x30;
          lVar36 = lVar36 + 4;
        } while (lVar30 != 0);
        if ((int)uVar31 < (int)uVar15) {
          lVar32 = uVar15 - uVar31;
          lVar30 = (uVar31 & 0x3fffffff) << 2;
          do {
            uVar15 = *(uint *)(piVar13[7] + (int)lVar30);
            if ((uVar15 & 4) != 0) {
              *(uint *)(piVar13[7] + (int)lVar30) = uVar15 & 0xfffffff9 | 2;
            }
            lVar30 = lVar30 + 4;
            lVar32 = lVar32 + -1;
          } while (lVar32 != 0);
        }
      }
      iVar29 = ((int)(short)uVar2 + (short)uVar2 * 2) * 0x10 + piVar13[4];
      *(undefined1 (*) [16])(iVar29 + 0x10U & 0xfffffff0) = auVar45;
      pfVar14 = (float *)(iVar29 + 0x20U & 0xfffffff0);
      *pfVar14 = fVar140;
      pfVar14[1] = fVar141;
      pfVar14[2] = fVar142;
      pfVar14[3] = fVar143;
      pfVar14 = (float *)(iVar28 + iVar29 & 0xfffffff0);
      *pfVar14 = fVar145;
      pfVar14[1] = fVar146;
      pfVar14[2] = fVar147;
      pfVar14[3] = fVar148;
      *(undefined4 *)(piVar13[7] + iVar40) = 1;
      *(undefined1 *)((int)piVar13 + 0x29) = 0;
    }
    iVar40 = *piVar33;
    puVar4 = *(undefined4 **)(iVar40 + 4);
    if (puVar4 < *(undefined4 **)(iVar40 + 0xc)) {
      *puVar4 = &DAT_820cbc8c;
      uVar122 = TBLr;
      puVar4[1] = (int)uVar122;
      *(undefined4 **)(iVar40 + 4) = puVar4 + 3;
    }
    *puVar27 = 1;
  }
  FUN_82efd8fc(puVar27);
  return;
}

