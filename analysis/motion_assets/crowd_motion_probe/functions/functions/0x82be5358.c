// rea decompile_all
// name: FUN_82be5358
// address: 0x82be5358
// body: available
// range: 0x82be5358-0x82be5b07 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be5358(void)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined8 in_r0;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 *puVar9;
  float *pfVar10;
  float *pfVar11;
  float *pfVar12;
  ulonglong uVar13;
  int iVar14;
  ulonglong uVar15;
  int iVar16;
  int iVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  undefined1 in_vs32 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs52 [16];
  undefined1 auVar22 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs63 [16];
  float in_register_000102b0;
  float in_register_000102b4;
  float in_register_000102b8;
  float in_vr43;
  float in_register_000102d0;
  float in_register_000102d4;
  float in_register_000102d8;
  float in_vr45;
  float in_register_000102f0;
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
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined1 auVar23 [16];
  undefined1 in_vr61 [16];
  undefined1 auVar24 [16];
  undefined1 in_vr62 [16];
  undefined1 in_vr63 [16];
  int local_2f0 [12];
  float local_2c0;
  float local_2bc;
  float local_2b8;
  float local_2b4;
  float local_2b0;
  float local_2a0;
  float local_29c;
  float local_298;
  float local_294;
  undefined1 local_290 [8];
  undefined8 local_288;
  float local_280;
  float local_27c;
  float local_278;
  float local_274;
  float local_270;
  float local_26c;
  float local_268;
  float local_264;
  undefined1 local_260 [8];
  undefined8 local_258;
  float local_250;
  float local_24c;
  float local_248;
  float local_244;
  undefined1 auStack_240 [16];
  undefined1 auStack_230 [16];
  float local_220;
  float local_21c;
  float local_218;
  float local_214;
  float local_210;
  float local_20c;
  float local_208;
  float local_204;
  float local_200;
  float local_1fc;
  float local_1f8;
  float local_1f4;
  float local_1f0;
  float local_1ec;
  float local_1e8;
  float local_1e4;
  float local_1e0;
  float local_1dc;
  float local_1d8;
  float local_1d4;
  float local_1d0;
  float local_1cc;
  float local_1c8;
  float local_1c4;
  float local_1c0;
  float local_1bc;
  float local_1b8;
  float local_1b4;
  float local_1b0;
  float local_1ac;
  float local_1a8;
  float local_1a4;
  float local_1a0;
  float local_19c;
  float local_198;
  float local_194;
  float local_190;
  float local_18c;
  float local_188;
  float local_184;
  float local_180;
  float local_17c;
  float local_178;
  float local_174;
  float local_170;
  float local_16c;
  float local_168;
  float local_164;
  float local_160;
  float local_15c;
  float local_158;
  float local_140;
  float local_13c;
  float local_138;
  undefined1 local_120 [8];
  undefined4 local_118;
  undefined4 uStack_114;
  undefined1 local_110 [8];
  undefined4 local_108;
  undefined4 uStack_104;
  undefined1 auStack_100 [16];
  undefined1 auStack_f0 [16];
  undefined1 auStack_e0 [16];
  undefined1 auStack_d0 [16];
  undefined1 auStack_c0 [16];
  undefined1 auStack_b0 [176];
  
  FUN_82efc8e0();
  iVar6 = FUN_82efd1b8();
  if (*(int *)(iVar6 + 0xe4) != 0) {
LAB_82be5af8:
    FUN_82efd204();
    return;
  }
  local_2f0[0] = 0x13;
  local_2f0[1] = 0x11;
  local_2f0[0xb] = 0x10;
  local_2f0[2] = 0x14;
  local_2f0[3] = 0x12;
  local_2f0[4] = 0x15;
  local_2f0[6] = 0x16;
  dVar18 = 0.10000000149011612;
  local_2f0[8] = 0x15;
  local_2f0[10] = 0x16;
  dVar19 = 0.009999999776482582;
  dVar20 = 1.0;
  dVar21 = 0.0;
  local_2f0[5] = 0x19;
  local_2f0[7] = 0x1a;
  uVar15 = 0;
  local_2f0[9] = 0xf;
  do {
    if ((uVar15 & 0xffffffff) < 6) {
      bVar1 = (int)uVar15 != 0;
      if (uVar15 == 1 && bVar1) {
LAB_82be5460:
        iVar7 = (int)((uVar15 & 0xffffffff) << 3);
        iVar8 = *(int *)((*(int *)((int)local_2f0 + iVar7) + 0x45) * 4 + iVar6);
        iVar7 = *(int *)((*(int *)((int)local_2f0 + iVar7 + 4) + 0x45) * 4 + iVar6);
        if ((iVar8 != -1) && (iVar7 != -1)) {
          iVar2 = *(int *)(iVar6 + 0xc);
          iVar8 = iVar8 * 4;
          iVar5 = *(int *)(*(int *)(iVar2 + 0x20) + iVar8);
          if (iVar5 < 0) {
            iVar16 = 0;
          }
          else {
            iVar16 = *(int *)(iVar5 * 4 + *(int *)(iVar2 + 8));
          }
          iVar7 = *(int *)(*(int *)(iVar2 + 0x20) + iVar7 * 4);
          if (iVar7 < 0) {
            iVar17 = 0;
          }
          else {
            iVar17 = *(int *)(iVar7 * 4 + *(int *)(iVar2 + 8));
          }
          uVar13 = (ulonglong)*(uint *)(*(int *)(iVar2 + 0x20) + iVar8) - 1;
          if ((longlong)uVar13 < 0) {
            iVar8 = 0;
          }
          else {
            iVar8 = *(int *)((int)((uVar13 & 0xffffffff) << 2) + *(int *)(iVar2 + 0x14));
          }
          altv207_13(in_vs32,in_vs56);
          piVar3 = *(int **)(iVar8 + 0xc);
          auVar24 = vectorRotateLeftImmediateMaskInsert128(in_vr61,in_vr63,1,0);
          auVar23 = vectorRotateLeftImmediateMaskInsert128(in_vr61,in_vr62,1,0);
          *(undefined1 (*) [16])((uint)(auStack_230 + (int)in_r0) & 0xfffffff0) = auVar24;
          *(undefined1 (*) [16])((uint)(auStack_240 + (int)in_r0) & 0xfffffff0) = auVar23;
          iVar7 = (**(code **)(*piVar3 + 0x2c))(piVar3);
          iVar8 = (int)in_r0;
          if (iVar7 == 2) {
            in_vs57 = altv207_13(in_vs63,in_vs57);
            puVar9 = (undefined4 *)((uint)(auStack_230 + iVar8) & 0xfffffff0);
            *puVar9 = in_register_00010390;
            puVar9[1] = in_register_00010394;
            puVar9[2] = in_register_00010398;
            puVar9[3] = in_vr57;
            in_vs56 = altv207_13(in_vs63,in_vs58);
            puVar9 = (undefined4 *)((uint)(auStack_240 + iVar8) & 0xfffffff0);
            *puVar9 = in_register_00010380;
            puVar9[1] = in_register_00010384;
            puVar9[2] = in_register_00010388;
            puVar9[3] = in_vr56;
          }
          else if (iVar7 == 7) {
            altv207_13(in_vs63,in_vs57);
            puVar9 = (undefined4 *)((uint)(auStack_230 + iVar8) & 0xfffffff0);
            *puVar9 = in_register_000103b0;
            puVar9[1] = in_register_000103b4;
            puVar9[2] = in_register_000103b8;
            puVar9[3] = in_vr59;
            in_vs58 = altv207_13(in_vs63,in_vs58);
            puVar9 = (undefined4 *)((uint)(auStack_240 + iVar8) & 0xfffffff0);
            *puVar9 = in_register_000103a0;
            puVar9[1] = in_register_000103a4;
            puVar9[2] = in_register_000103a8;
            puVar9[3] = in_vr58;
          }
          iVar8 = func_0x82220188(0x20);
          if (iVar8 == 0) {
            iVar8 = 0;
            in_vr61 = auVar24;
          }
          else {
            iVar8 = func_0x82e199f8();
            in_vr61 = auVar24;
          }
          iVar7 = (int)((uVar15 + 0x34fc & 0xffffffff) << 2);
          *(int *)(iVar7 + iVar6) = iVar8;
          if (iVar8 != 0) {
            local_218 = (float)dVar21;
            local_21c = (float)dVar21;
            local_220 = (float)dVar21;
            local_214 = (float)dVar20;
            local_210 = (float)dVar20;
            local_20c = (float)dVar21;
            local_208 = (float)dVar21;
            local_204 = (float)dVar20;
            local_200 = (float)dVar21;
            local_1fc = (float)dVar20;
            local_1f8 = (float)dVar21;
            local_1f4 = (float)dVar20;
            local_1e8 = (float)dVar21;
            local_1ec = (float)dVar21;
            local_1f0 = (float)dVar21;
            local_1e4 = (float)dVar20;
            local_1e0 = (float)dVar20;
            local_1dc = (float)dVar21;
            local_1d8 = (float)dVar21;
            local_1d4 = (float)dVar20;
            local_1d0 = (float)dVar21;
            local_1cc = (float)dVar20;
            local_1c8 = (float)dVar21;
            local_1c4 = (float)dVar20;
            local_158 = (float)dVar19;
            local_160 = (float)dVar20;
            local_15c = (float)dVar20;
            func_0x82254c38(&local_220,auStack_230,0,0);
            func_0x82254c38(&local_1f0,auStack_240,0,0);
            puVar9 = *(undefined4 **)(iVar7 + iVar6);
            pfVar12 = &local_160;
            pfVar11 = &local_1f0;
            pfVar10 = &local_220;
LAB_82be5adc:
            (**(code **)*puVar9)(puVar9,iVar16,iVar17,pfVar10,pfVar11,pfVar12);
          }
        }
      }
      else if ((uVar15 == 2 && bVar1) || (uVar15 == 3 && bVar1)) {
        iVar2 = (int)((uVar15 & 0xffffffff) << 3);
        iVar8 = *(int *)(iVar6 + 0xc);
        iVar7 = *(int *)((*(int *)((int)local_2f0 + iVar2) + 0x45) * 4 + iVar6) * 4;
        uVar13 = (ulonglong)*(uint *)(*(int *)(iVar8 + 0x20) + iVar7) - 1;
        if ((-1 < (longlong)uVar13) &&
           ((iVar5 = *(int *)((int)((uVar13 & 0xffffffff) << 2) + *(int *)(iVar8 + 0x14)),
            iVar5 != 0 && (piVar3 = *(int **)(iVar5 + 0xc), piVar3 != (int *)0x0)))) {
          iVar4 = *(int *)(iVar5 + 0x14);
          iVar14 = *(int *)(*(int *)(iVar8 + 0x20) + iVar7);
          if (iVar14 < 0) {
            iVar14 = 0;
          }
          else {
            iVar14 = *(int *)(*(int *)(iVar8 + 8) + iVar14 * 4);
          }
          iVar16 = iVar4;
          iVar17 = *(int *)(iVar5 + 0x18);
          if (iVar4 != iVar14) {
            iVar16 = *(int *)(iVar5 + 0x18);
            iVar17 = iVar4;
          }
          iVar7 = *(int *)(*(int *)(iVar8 + 0x20) + iVar7);
          if (iVar7 < 0) {
            iVar7 = 0;
          }
          else {
            iVar7 = *(int *)(iVar7 * 4 + *(int *)(iVar8 + 8));
          }
          if (iVar16 == iVar7) {
            iVar7 = *(int *)(*(int *)((*(int *)((int)local_2f0 + iVar2 + 4) + 0x45) * 4 + iVar6) * 4
                            + *(int *)(iVar8 + 0x20));
            if (iVar7 < 0) {
              iVar8 = 0;
            }
            else {
              iVar8 = *(int *)(iVar7 * 4 + *(int *)(iVar8 + 8));
            }
            if ((((iVar17 == iVar8) && (iVar16 != 0)) && (iVar17 != 0)) &&
               (iVar8 = (**(code **)(*piVar3 + 0x2c))(piVar3), iVar8 == 7)) {
              auVar22 = altv207_13(in_vs63,in_vs57);
              iVar8 = (int)in_r0;
              puVar9 = (undefined4 *)((uint)(auStack_b0 + iVar8) & 0xfffffff0);
              *puVar9 = in_register_00010370;
              puVar9[1] = in_register_00010374;
              puVar9[2] = in_register_00010378;
              puVar9[3] = in_vr55;
              auVar24 = altv207_13(in_vs63,in_vs58);
              puVar9 = (undefined4 *)((uint)(auStack_e0 + iVar8) & 0xfffffff0);
              *puVar9 = in_register_00010360;
              puVar9[1] = in_register_00010364;
              puVar9[2] = in_register_00010368;
              puVar9[3] = in_vr54;
              auVar23 = altv207_13(in_vs63,in_vs52);
              puVar9 = (undefined4 *)((uint)(auStack_c0 + iVar8) & 0xfffffff0);
              *puVar9 = in_register_00010350;
              puVar9[1] = in_register_00010354;
              puVar9[2] = in_register_00010358;
              puVar9[3] = in_vr53;
              in_vs52 = altv207_13(in_vs63,auVar23);
              puVar9 = (undefined4 *)((uint)(auStack_f0 + iVar8) & 0xfffffff0);
              *puVar9 = in_register_00010340;
              puVar9[1] = in_register_00010344;
              puVar9[2] = in_register_00010348;
              puVar9[3] = in_vr52;
              auVar24 = altv207_13(in_vs63,auVar24);
              puVar9 = (undefined4 *)((uint)(auStack_d0 + iVar8) & 0xfffffff0);
              *puVar9 = in_register_00010330;
              puVar9[1] = in_register_00010334;
              puVar9[2] = in_register_00010338;
              puVar9[3] = in_vr51;
              auVar23 = altv207_13(in_vs63,auVar22);
              puVar9 = (undefined4 *)((uint)(auStack_100 + iVar8) & 0xfffffff0);
              *puVar9 = in_register_00010320;
              puVar9[1] = in_register_00010324;
              puVar9[2] = in_register_00010328;
              puVar9[3] = in_vr50;
              iVar8 = func_0x82220188(0x18);
              if (iVar8 == 0) {
                iVar8 = 0;
              }
              else {
                iVar8 = func_0x82e19ee8();
              }
              iVar7 = (int)((uVar15 + 0x34fc & 0xffffffff) << 2);
              *(int *)(iVar7 + iVar6) = iVar8;
              if (iVar8 != 0) {
                altv207_13(in_vs32,auVar24);
                local_298 = (float)dVar21;
                local_29c = (float)dVar21;
                local_2a0 = (float)dVar21;
                local_294 = (float)dVar20;
                local_280 = (float)dVar21;
                local_27c = (float)dVar20;
                puVar9 = (undefined4 *)((uint)(local_260 + (int)in_r0) & 0xfffffff0);
                *puVar9 = in_register_00010310;
                puVar9[1] = in_register_00010314;
                puVar9[2] = in_register_00010318;
                puVar9[3] = in_vr49;
                puVar9 = (undefined4 *)((uint)(local_290 + (int)in_r0) & 0xfffffff0);
                *puVar9 = in_register_00010310;
                puVar9[1] = in_register_00010314;
                puVar9[2] = in_register_00010318;
                puVar9[3] = in_vr49;
                local_278 = (float)dVar21;
                local_274 = (float)dVar20;
                local_268 = (float)dVar21;
                local_26c = (float)dVar21;
                local_270 = (float)dVar21;
                local_264 = (float)dVar20;
                local_250 = (float)dVar21;
                local_24c = (float)dVar20;
                local_248 = (float)dVar21;
                local_244 = (float)dVar20;
                local_2c0 = (float)dVar18;
                local_2bc = (float)dVar18;
                local_2b8 = (float)dVar19;
                func_0x82254c38(&local_2a0,auStack_b0,0,0);
                func_0x82254c38(&local_270,auStack_e0,0,0);
                func_0x82254c38(local_290,auStack_c0,0,0);
                func_0x82254c38(local_260,auStack_f0,0,0);
                func_0x82254c38(&local_280,auStack_d0,0,0);
                func_0x82254c38(&local_250,auStack_100,0,0);
                if ((int)uVar15 == 3) {
                  altv300_21(in_vs32,auVar23);
                  in_vs43 = altv207_13(in_vs32,in_vs42);
                  altv207_13(in_vs32,in_vs43);
                  pfVar10 = (float *)((uint)(local_110 + (int)in_r0) & 0xfffffff0);
                  *pfVar10 = in_register_000102b0 * in_register_000102f0;
                  pfVar10[1] = in_register_000102b4 * in_register_000102f0;
                  pfVar10[2] = in_register_000102b8 * in_register_000102f0;
                  pfVar10[3] = in_vr43 * in_register_000102f0;
                  pfVar10 = (float *)((uint)(local_120 + (int)in_r0) & 0xfffffff0);
                  *pfVar10 = in_register_000102d0 * in_register_000102f0;
                  pfVar10[1] = in_register_000102d4 * in_register_000102f0;
                  pfVar10[2] = in_register_000102d8 * in_register_000102f0;
                  pfVar10[3] = in_vr45 * in_register_000102f0;
                  uStack_104 = local_288._4_4_;
                  local_288 = CONCAT44(local_108,local_288._4_4_);
                  uStack_114 = local_258._4_4_;
                  local_258 = CONCAT44(local_118,local_258._4_4_);
                }
                puVar9 = *(undefined4 **)(iVar7 + iVar6);
                local_2b8 = (float)dVar21;
                local_2b0 = (float)dVar20;
                pfVar12 = &local_2c0;
                local_2b4 = (float)dVar21;
                pfVar11 = &local_270;
                pfVar10 = &local_2a0;
                goto LAB_82be5adc;
              }
            }
          }
        }
      }
      else {
        if ((uVar15 != 4 || !bVar1) && (!bVar1)) goto LAB_82be5460;
        iVar7 = (int)((uVar15 & 0xffffffff) << 3);
        iVar8 = *(int *)((*(int *)((int)local_2f0 + iVar7) + 0x45) * 4 + iVar6);
        iVar7 = *(int *)((*(int *)((int)local_2f0 + iVar7 + 4) + 0x45) * 4 + iVar6);
        if ((iVar8 != -1) && (iVar7 != -1)) {
          iVar2 = *(int *)(iVar6 + 0xc);
          iVar8 = *(int *)(*(int *)(iVar2 + 0x20) + iVar8 * 4);
          if (iVar8 < 0) {
            iVar16 = 0;
          }
          else {
            iVar16 = *(int *)(iVar8 * 4 + *(int *)(iVar2 + 8));
          }
          iVar8 = *(int *)(*(int *)(iVar2 + 0x20) + iVar7 * 4);
          if (iVar8 < 0) {
            iVar17 = 0;
          }
          else {
            iVar17 = *(int *)(*(int *)(iVar2 + 8) + iVar8 * 4);
          }
          if ((iVar16 != 0) && (iVar17 != 0)) {
            iVar8 = func_0x82220188(0x20);
            if (iVar8 == 0) {
              puVar9 = (undefined4 *)0x0;
            }
            else {
              puVar9 = (undefined4 *)func_0x82e19c68();
            }
            *(undefined4 **)((int)((uVar15 + 0x34fc & 0xffffffff) << 2) + iVar6) = puVar9;
            if (puVar9 != (undefined4 *)0x0) {
              local_188 = (float)dVar21;
              pfVar12 = &local_140;
              local_18c = (float)dVar21;
              pfVar11 = &local_1c0;
              local_190 = (float)dVar21;
              pfVar10 = &local_190;
              local_184 = (float)dVar20;
              local_180 = (float)dVar20;
              local_17c = (float)dVar21;
              local_178 = (float)dVar21;
              local_174 = (float)dVar20;
              local_194 = (float)dVar20;
              local_13c = (float)dVar20;
              local_170 = (float)dVar21;
              local_16c = (float)dVar20;
              local_164 = (float)dVar20;
              local_1b8 = (float)dVar21;
              local_19c = (float)dVar20;
              local_1bc = (float)dVar21;
              local_1c0 = (float)dVar21;
              local_1b4 = (float)dVar20;
              local_1b0 = (float)dVar20;
              local_1ac = (float)dVar21;
              local_1a4 = (float)dVar20;
              local_1a0 = (float)dVar21;
              local_198 = (float)dVar21;
              local_140 = (float)dVar20;
              local_168 = (float)dVar21;
              local_1a8 = (float)dVar21;
              local_138 = (float)dVar19;
              goto LAB_82be5adc;
            }
          }
        }
      }
    }
    uVar15 = uVar15 + 1;
    if (5 < (int)uVar15) goto LAB_82be5af8;
    altv207_13(in_vs32,in_vs43);
    in_vs63 = altv207_13(in_vs32,in_vs42);
  } while( true );
}

