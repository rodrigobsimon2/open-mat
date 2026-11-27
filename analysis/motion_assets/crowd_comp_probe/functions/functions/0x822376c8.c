// rea decompile_all
// name: FUN_822376c8
// address: 0x822376c8
// body: available
// range: 0x822376c8-0x822389d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x822389d0 to 0x82efc928 FUN_82efc928 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_822376c8(undefined8 param_1,double param_2,undefined8 param_3,undefined8 param_4,
                 longlong param_5,longlong param_6,longlong param_7,ulonglong param_8)

{
  uint uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  undefined4 *puVar13;
  int iVar14;
  undefined8 in_r0;
  char *pcVar15;
  longlong lVar16;
  longlong lVar17;
  ulonglong uVar18;
  char *pcVar20;
  ulonglong uVar19;
  char *pcVar21;
  undefined8 *puVar22;
  uint uVar23;
  int iVar24;
  float *pfVar25;
  short *psVar26;
  undefined8 *puVar27;
  longlong lVar28;
  double dVar29;
  double extraout_f1;
  double dVar30;
  double dVar31;
  double dVar32;
  double dVar33;
  double dVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double dVar40;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined4 in_register_000102a0;
  undefined4 in_register_000102a4;
  undefined4 in_register_000102a8;
  undefined4 in_vr42;
  float in_register_000102c0;
  float in_register_000102c4;
  float in_register_000102c8;
  float in_vr44;
  float in_register_000102d0;
  float in_register_000102d4;
  float in_register_000102d8;
  float in_vr45;
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_vr48;
  float in_register_00010320;
  float in_register_00010324;
  float in_register_00010328;
  float in_vr50;
  float in_register_00010340;
  float in_register_00010350;
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103f0;
  float fVar41;
  float fVar42;
  float fVar43;
  float fVar44;
  float fVar45;
  float fVar46;
  float local_390;
  float local_38c;
  float local_388;
  undefined4 local_384;
  undefined8 local_380;
  float local_370 [4];
  float local_360 [4];
  float local_350 [4];
  float local_340 [4];
  float local_330;
  float local_32c;
  float local_328 [6];
  float local_310;
  float local_30c;
  float local_308;
  float local_300;
  float local_2fc;
  float local_2f8;
  longlong local_2e0;
  float local_2d0;
  float local_2cc;
  float local_2c8;
  float local_2c4;
  float local_2c0;
  float local_2bc;
  float local_2b8;
  float local_2b4;
  ulonglong local_2b0;
  longlong local_2a8;
  ulonglong local_2a0;
  longlong local_298;
  ulonglong local_290;
  longlong local_288;
  ulonglong local_280;
  longlong local_278;
  longlong local_270;
  longlong local_268;
  longlong local_260;
  longlong local_258;
  undefined8 local_250;
  float local_248;
  float fStack_244;
  undefined8 local_240;
  float local_238;
  float fStack_234;
  undefined8 local_230;
  float local_228;
  float fStack_224;
  undefined8 local_210;
  undefined8 local_208;
  undefined1 local_200 [8];
  undefined8 local_1f8;
  undefined1 auStack_1f0 [12];
  float local_1e4;
  longlong local_1e0;
  float local_1d8;
  float local_1d4;
  float local_1d0 [14];
  undefined8 uStack_198;
  float local_190;
  float fStack_18c;
  float local_188;
  float local_180;
  float local_17c;
  float local_178;
  float local_170;
  float local_16c;
  float local_168;
  undefined8 local_150;
  undefined4 local_148;
  float fStack_144;
  longlong local_140;
  undefined4 local_134;
  undefined1 auStack_130 [12];
  float local_124;
  undefined8 local_120;
  undefined8 local_118;
  
  FUN_82efc8d8();
  pcVar15 = (char *)FUN_82efd198();
  iVar9 = *(int *)(pcVar15 + 0x2d8);
  if (0 < iVar9) {
    uVar1 = (uint)((double)*(float *)(pcVar15 + 0x2e8) * extraout_f1);
    uVar23 = uVar1;
    if (iVar9 <= (int)uVar1) {
      uVar23 = iVar9 - 1;
    }
    local_380 = CONCAT44((float)param_2,uVar1);
    uVar1 = uVar23 & 3;
    dVar37 = 1.0;
    dVar40 = 0.0;
    local_384 = 0;
    local_328[1] = 0.0;
    local_2e0 = CONCAT44((float)(1.0 - param_2),local_2e0._4_4_);
    iVar9 = (int)uVar23 >> 2;
    if ((param_8 & 0xffffffff) == 0) {
      iVar24 = 0;
      if (0 < *(int *)(pcVar15 + 0x2e0)) {
        param_5 = param_5 + 0x30;
        altv300_21(in_vs32,in_vs43);
        altv300_21(in_vs32,in_vs42);
        dVar31 = 1.9685039520263672;
        dVar30 = 1.1811023950576782;
        dVar38 = 2.0;
        dVar33 = 0.5;
        dVar35 = -3.1415927410125732;
        dVar39 = 6.2831854820251465;
        dVar36 = 3.1415927410125732;
        dVar34 = 0.049473900347948074;
        dVar32 = 0.003921568859368563;
        param_7 = param_7 + 0x10;
        psVar26 = (short *)(pcVar15 + 0x1f6);
        fVar43 = in_register_000103e0;
        fVar42 = in_register_000103e0;
        fVar41 = in_register_000103e0;
        fVar46 = in_register_000103f0;
        fVar45 = in_register_000103f0;
        fVar44 = in_register_000103f0;
        pcVar21 = pcVar15;
        do {
          if (*pcVar21 == '\x01') {
            pcVar20 = (char *)(psVar26[-1] * 0x10 + *(int *)(pcVar15 + 700));
          }
          else {
            pcVar20 = (char *)(((uint)*(byte *)(*(int *)(pcVar15 + 0x2dc) * iVar24 +
                                                *(int *)(pcVar15 + 0x2cc) + iVar9) +
                               (int)psVar26[-1]) * 0x10 + *(int *)(pcVar15 + 700));
          }
          local_380 = (longlong)*pcVar20;
          local_2e0 = (longlong)pcVar20[5];
          local_278 = (longlong)pcVar20[10];
          local_2b0 = (ulonglong)pcVar20[uVar1 + 1];
          local_258 = (longlong)pcVar20[uVar1 + 6];
          local_268 = (longlong)pcVar20[uVar1 + 0xb];
          local_290 = (ulonglong)(byte)pcVar20[0xf];
          fVar2 = (float)((double)(float)((double)local_290 * dVar32) * dVar34);
          local_38c = (float)local_258 * fVar2 + (float)((double)local_2e0 * dVar34);
          local_388 = (float)local_268 * fVar2 + (float)((double)local_278 * dVar34);
          local_390 = (float)(longlong)local_2b0 * fVar2 + (float)((double)local_380 * dVar34);
          while (dVar29 = (double)local_390, dVar36 < dVar29) {
            local_390 = (float)(dVar29 - dVar39);
          }
          while (dVar29 < dVar35) {
            local_390 = (float)(dVar29 + dVar39);
            dVar29 = (double)local_390;
          }
          while (dVar29 = (double)local_38c, dVar36 < dVar29) {
            local_38c = (float)(dVar29 - dVar39);
          }
          while (dVar29 < dVar35) {
            local_38c = (float)(dVar29 + dVar39);
            dVar29 = (double)local_38c;
          }
          while (dVar29 = (double)local_388, dVar36 < dVar29) {
            local_388 = (float)(dVar29 - dVar39);
          }
          while (dVar29 < dVar35) {
            local_388 = (float)(dVar29 + dVar39);
            dVar29 = (double)local_388;
          }
          if (pcVar21[1] == '\x01') {
            pcVar20 = (char *)(*psVar26 * 0x10 + *(int *)(pcVar15 + 0x2c0));
          }
          else {
            pcVar20 = (char *)((iVar9 + *psVar26) * 0x10 + *(int *)(pcVar15 + 0x2c0));
          }
          local_280 = (ulonglong)(byte)pcVar20[0xf];
          local_270 = (longlong)pcVar20[10];
          local_2a8 = (longlong)*pcVar20;
          local_2a0 = (ulonglong)pcVar20[uVar1 + 1];
          local_288 = (longlong)pcVar20[uVar1 + 6];
          local_298 = (longlong)pcVar20[5];
          pfVar25 = (float *)param_7;
          local_1e0 = *(longlong *)pfVar25;
          local_1d8 = pfVar25[2];
          local_1d4 = pfVar25[3];
          local_260 = (longlong)pcVar20[uVar1 + 0xb];
          fVar2 = (float)((double)(float)((double)local_280 * dVar32) * dVar30);
          local_32c = pfVar25[1] + (float)local_288 * fVar2 + (float)((double)local_298 * dVar31);
          local_330 = *pfVar25 +
                      (float)(longlong)local_2a0 * fVar2 + (float)((double)local_2a8 * dVar31);
          local_328[0] = local_1d8 + (float)local_260 * fVar2 + (float)((double)local_270 * dVar31);
          func_0x82235f58(&local_390,&local_330,&local_190);
          puVar27 = (undefined8 *)param_5;
          local_210 = *puVar27;
          local_208 = puVar27[1];
          local_360[0] = (float)dVar40;
          local_360[1] = (float)dVar40;
          local_360[2] = (float)dVar40;
          pfVar25 = local_328;
          local_370[0] = (float)dVar40;
          lVar17 = param_5 + -0x38;
          local_370[1] = (float)dVar40;
          local_370[2] = (float)dVar40;
          local_2d0 = (float)dVar40;
          lVar28 = 8;
          local_2cc = (float)dVar40;
          local_2c8 = (float)dVar40;
          local_2c4 = (float)dVar37;
          do {
            lVar17 = lVar17 + 8;
            pfVar25 = pfVar25 + 2;
            *(undefined8 *)pfVar25 = *(undefined8 *)lVar17;
            lVar28 = lVar28 + -1;
          } while (lVar28 != 0);
          dVar29 = (double)(local_2f8 + local_30c + local_328[2]);
          if (dVar29 <= dVar40) {
            uVar19 = (ulonglong)(local_328[2] < local_30c);
            if (local_328[(uint)(local_328[2] < local_30c) * 5 + 2] < local_2f8) {
              uVar19 = 2;
            }
            lVar28 = uVar19 * 4;
            iVar10 = (int)uVar19;
            uVar23 = *(uint *)(&DAT_8326be7c + (int)lVar28);
            uVar18 = (ulonglong)uVar23;
            lVar16 = ((ulonglong)uVar23 & 0x3fffffff) * 4;
            iVar11 = (int)lVar16;
            uVar12 = *(uint *)(&DAT_8326be7c + iVar11);
            uVar19 = (ulonglong)uVar12;
            lVar17 = ((ulonglong)uVar12 & 0x3fffffff) * 4;
            fVar3 = *(float *)((int)local_328 + (int)((lVar16 + uVar19 & 0xffffffff) << 2) + 8);
            iVar14 = (int)lVar17;
            fVar4 = *(float *)((int)local_328 + (int)((lVar17 + uVar18 & 0xffffffff) << 2) + 8);
            fVar5 = local_328[iVar11 + iVar10 + 2];
            fVar6 = *(float *)((int)local_328 + (int)((lVar28 + uVar18 & 0xffffffff) << 2) + 8);
            fVar7 = local_328[iVar14 + iVar10 + 2];
            fVar8 = *(float *)((int)local_328 + (int)((lVar28 + uVar19 & 0xffffffff) << 2) + 8);
            dVar29 = (double)SQRT((float)((double)(local_328[iVar10 * 5 + 2] -
                                                  (*(float *)((int)local_328 +
                                                             (int)((uVar19 + ((ulonglong)uVar12 &
                                                                             0x3fffffff) * 4 &
                                                                   0xffffffff) << 2) + 8) +
                                                  *(float *)((int)local_328 +
                                                            (int)((uVar18 + ((ulonglong)uVar23 &
                                                                            0x3fffffff) * 4 &
                                                                  0xffffffff) << 2) + 8))) + dVar37)
                                 );
            fVar2 = (float)(dVar33 / dVar29);
            *(float *)((int)local_360 + (int)lVar28) = (float)(dVar29 * dVar33);
            local_360[3] = (fVar3 - fVar4) * fVar2;
            *(float *)((int)local_360 + iVar11) = (fVar5 + fVar6) * fVar2;
            *(float *)((int)local_360 + iVar14) = (fVar7 + fVar8) * fVar2;
          }
          else {
            dVar29 = (double)SQRT((float)(dVar29 + dVar37));
            local_360[2] = (float)(dVar33 / dVar29);
            local_360[3] = (float)(dVar29 * dVar33);
            local_360[0] = (local_308 - local_2fc) * local_360[2];
            local_360[1] = (local_300 - local_328[4]) * local_360[2];
            local_360[2] = (local_328[3] - local_310) * local_360[2];
          }
          pfVar25 = &local_1d8;
          puVar22 = &uStack_198;
          lVar17 = 8;
          do {
            puVar22 = puVar22 + 1;
            pfVar25 = pfVar25 + 2;
            *(undefined8 *)pfVar25 = *puVar22;
            lVar17 = lVar17 + -1;
          } while (lVar17 != 0);
          dVar29 = (double)(local_190 + local_17c + local_168);
          if (dVar29 <= dVar40) {
            uVar19 = (ulonglong)(local_190 < local_17c);
            if (local_1d0[(uint)(local_190 < local_17c) * 5] < local_168) {
              uVar19 = 2;
            }
            lVar28 = uVar19 * 4;
            iVar10 = (int)uVar19;
            uVar23 = *(uint *)(&DAT_8326be88 + (int)lVar28);
            uVar18 = (ulonglong)uVar23;
            lVar16 = ((ulonglong)uVar23 & 0x3fffffff) * 4;
            iVar11 = (int)lVar16;
            uVar12 = *(uint *)(&DAT_8326be88 + iVar11);
            uVar19 = (ulonglong)uVar12;
            lVar17 = ((ulonglong)uVar12 & 0x3fffffff) * 4;
            fVar3 = *(float *)((int)local_1d0 + (int)((lVar16 + uVar19 & 0xffffffff) << 2));
            iVar14 = (int)lVar17;
            fVar4 = *(float *)((int)local_1d0 + (int)((lVar17 + uVar18 & 0xffffffff) << 2));
            fVar5 = local_1d0[iVar11 + iVar10];
            fVar6 = *(float *)((int)local_1d0 + (int)((lVar28 + uVar18 & 0xffffffff) << 2));
            fVar7 = local_1d0[iVar14 + iVar10];
            fVar8 = *(float *)((int)local_1d0 + (int)((lVar28 + uVar19 & 0xffffffff) << 2));
            dVar29 = (double)SQRT((float)((double)(local_1d0[iVar10 * 5] -
                                                  (*(float *)((int)local_1d0 +
                                                             (int)((uVar19 + ((ulonglong)uVar12 &
                                                                             0x3fffffff) * 4 &
                                                                   0xffffffff) << 2)) +
                                                  *(float *)((int)local_1d0 +
                                                            (int)((uVar18 + ((ulonglong)uVar23 &
                                                                            0x3fffffff) * 4 &
                                                                  0xffffffff) << 2)))) + dVar37));
            fVar2 = (float)(dVar33 / dVar29);
            *(float *)((int)local_370 + (int)lVar28) = (float)(dVar29 * dVar33);
            local_370[3] = (fVar3 - fVar4) * fVar2;
            *(float *)((int)local_370 + iVar11) = (fVar5 + fVar6) * fVar2;
            *(float *)((int)local_370 + iVar14) = (fVar7 + fVar8) * fVar2;
          }
          else {
            dVar29 = (double)SQRT((float)(dVar29 + dVar37));
            local_370[2] = (float)(dVar33 / dVar29);
            local_370[3] = (float)(dVar29 * dVar33);
            local_370[0] = (local_178 - local_16c) * local_370[2];
            local_370[1] = (local_170 - local_188) * local_370[2];
            local_370[2] = (fStack_18c - local_180) * local_370[2];
          }
          func_0x827a4488(param_2,&local_2d0,local_360,local_370);
          altv207_13(in_vs32,in_vs40);
          altv207_13(in_vs32,in_vs43);
          local_134 = local_208._4_4_;
          fStack_244 = (float)dVar40;
          fStack_234 = (float)dVar40;
          fStack_224 = (float)dVar40;
          iVar10 = (int)in_r0;
          pfVar25 = (float *)((uint)(auStack_1f0 + iVar10) & 0xfffffff0);
          *pfVar25 = in_register_000103b0 * fVar44;
          pfVar25[1] = in_register_000103b4 * fVar45;
          pfVar25[2] = in_register_000103b8 * fVar46;
          pfVar25[3] = in_vr59 * in_register_000103f0;
          local_1e4 = (float)dVar40;
          pfVar25 = (float *)((int)&local_140 + iVar10 & 0xfffffff0);
          *pfVar25 = in_register_000103d0 * fVar41;
          pfVar25[1] = in_register_000103d4 * fVar42;
          pfVar25[2] = in_register_000103d8 * fVar43;
          pfVar25[3] = in_vr61 * in_register_000103e0;
          iVar24 = iVar24 + 1;
          altv207_13(in_vs32,in_vs41);
          pcVar21 = pcVar21 + 2;
          psVar26 = psVar26 + 2;
          param_7 = param_7 + 0x50;
          local_228 = (float)(dVar37 - (double)((float)((double)(local_2cc * local_2cc) * dVar38) +
                                               (float)((double)(local_2d0 * local_2d0) * dVar38)));
          local_238 = (float)((double)local_2c4 * dVar38) * local_2d0 +
                      (float)((double)(local_2c8 * local_2cc) * dVar38);
          local_248 = (float)((double)(local_2c8 * local_2d0) * dVar38) -
                      (float)((double)local_2c4 * dVar38) * local_2cc;
          altv207_13(in_vs32,in_vs38);
          pfVar25 = (float *)((uint)(local_200 + iVar10) & 0xfffffff0);
          *pfVar25 = in_register_00010380 + in_register_00010390;
          pfVar25[1] = in_register_00010384 + in_register_00010394;
          pfVar25[2] = in_register_00010388 + in_register_00010398;
          pfVar25[3] = in_vr56 + in_vr57;
          local_1f8 = CONCAT44(local_1f8._0_4_,local_208._4_4_);
          altv207_13(in_vs32,in_vs37);
          puVar13 = (undefined4 *)((int)&local_150 + iVar10 & 0xfffffff0);
          *puVar13 = in_register_00010360;
          puVar13[1] = in_register_00010364;
          puVar13[2] = in_register_00010368;
          puVar13[3] = in_vr54;
          *puVar27 = local_150;
          puVar27[-2] = local_230;
          puVar27[1] = CONCAT44(local_148,fStack_144);
          *(float *)((int)puVar27 + 0xc) = (float)dVar37;
          puVar27[-6] = local_250;
          puVar27[-5] = CONCAT44(local_248,fStack_244);
          puVar27[-1] = CONCAT44(local_228,fStack_224);
          param_5 = param_5 + 0x40;
          puVar27[-3] = CONCAT44(local_238,fStack_234);
          puVar27[-4] = local_240;
        } while (iVar24 < *(int *)(pcVar15 + 0x2e0));
      }
    }
    else {
      iVar24 = (int)param_6;
      if (0 < iVar24) {
        param_5 = param_5 + 0x30;
        dVar38 = 2.0;
        dVar33 = 0.5;
        dVar31 = 1.9685039520263672;
        dVar30 = 1.1811023950576782;
        dVar35 = -3.1415927410125732;
        dVar39 = 6.2831854820251465;
        dVar36 = 3.1415927410125732;
        psVar26 = (short *)(pcVar15 + 0x1f6);
        dVar34 = 0.049473900347948074;
        dVar32 = 0.003921568859368563;
        do {
          iVar10 = *(int *)param_8;
          if ((0 < iVar10) && (iVar10 < iVar24)) {
            if (pcVar15[iVar10 * 2] == '\x01') {
              pcVar21 = (char *)(psVar26[-1] * 0x10 + *(int *)(pcVar15 + 700));
            }
            else {
              iVar11 = *(int *)param_8;
              pcVar21 = (char *)(((uint)*(byte *)(*(int *)(pcVar15 + 0x2dc) * iVar11 +
                                                  *(int *)(pcVar15 + 0x2cc) + iVar9) +
                                 (int)*(short *)(pcVar15 + (iVar11 + 0x7d) * 4)) * 0x10 +
                                *(int *)(pcVar15 + 700));
            }
            local_2a8 = (longlong)pcVar21[5];
            local_2a0 = (ulonglong)(byte)pcVar21[0xf];
            local_298 = (longlong)*pcVar21;
            local_270 = (longlong)pcVar21[10];
            local_260 = (longlong)pcVar21[uVar1 + 1];
            local_288 = (longlong)pcVar21[uVar1 + 0xb];
            local_280 = (ulonglong)pcVar21[uVar1 + 6];
            fVar43 = (float)((double)(float)((double)local_2a0 * dVar32) * dVar34);
            local_38c = (float)(longlong)local_280 * fVar43 + (float)((double)local_2a8 * dVar34);
            local_388 = (float)local_288 * fVar43 + (float)((double)local_270 * dVar34);
            local_390 = (float)local_260 * fVar43 + (float)((double)local_298 * dVar34);
            while (dVar29 = (double)local_390, dVar36 < dVar29) {
              local_390 = (float)(dVar29 - dVar39);
            }
            while (dVar29 < dVar35) {
              local_390 = (float)(dVar29 + dVar39);
              dVar29 = (double)local_390;
            }
            while (dVar29 = (double)local_38c, dVar36 < dVar29) {
              local_38c = (float)(dVar29 - dVar39);
            }
            while (dVar29 < dVar35) {
              local_38c = (float)(dVar29 + dVar39);
              dVar29 = (double)local_38c;
            }
            while (dVar29 = (double)local_388, dVar36 < dVar29) {
              local_388 = (float)(dVar29 - dVar39);
            }
            while (dVar29 < dVar35) {
              local_388 = (float)(dVar29 + dVar39);
              dVar29 = (double)local_388;
            }
            if (pcVar15[iVar10 * 2 + 1] == '\x01') {
              pcVar21 = (char *)(*psVar26 * 0x10 + *(int *)(pcVar15 + 0x2c0));
            }
            else {
              pcVar21 = (char *)((iVar9 + *psVar26) * 0x10 + *(int *)(pcVar15 + 0x2c0));
            }
            local_2b0 = (ulonglong)(byte)pcVar21[0xf];
            local_268 = (longlong)*pcVar21;
            local_290 = (ulonglong)pcVar21[5];
            local_278 = (longlong)pcVar21[uVar1 + 6];
            local_258 = (longlong)pcVar21[10];
            iVar10 = iVar10 * 0x50 + (int)param_7;
            local_1e0 = (longlong)pcVar21[uVar1 + 0xb];
            local_140 = (longlong)pcVar21[uVar1 + 1];
            local_210 = *(undefined8 *)(iVar10 + 0x10);
            local_208 = *(undefined8 *)(iVar10 + 0x18);
            fVar43 = (float)((double)(float)((double)local_2b0 * dVar32) * dVar30);
            local_32c = *(float *)(iVar10 + 0x14) +
                        (float)local_278 * fVar43 + (float)((double)(longlong)local_290 * dVar31);
            local_330 = *(float *)(iVar10 + 0x10) +
                        (float)local_140 * fVar43 + (float)((double)local_268 * dVar31);
            local_328[0] = *(float *)(iVar10 + 0x18) +
                           (float)local_1e0 * fVar43 + (float)((double)local_258 * dVar31);
            func_0x82235f58(&local_390,&local_330,&local_190);
            puVar27 = (undefined8 *)param_5;
            local_1f8 = puVar27[1];
            pfVar25 = local_328;
            local_350[0] = (float)dVar40;
            local_350[1] = (float)dVar40;
            lVar17 = param_5 + -0x38;
            local_350[2] = (float)dVar40;
            local_340[0] = (float)dVar40;
            local_340[1] = (float)dVar40;
            lVar28 = 8;
            local_340[2] = (float)dVar40;
            local_2c0 = (float)dVar40;
            local_2bc = (float)dVar40;
            local_2b8 = (float)dVar40;
            local_2b4 = (float)dVar37;
            do {
              lVar17 = lVar17 + 8;
              pfVar25 = pfVar25 + 2;
              *(undefined8 *)pfVar25 = *(undefined8 *)lVar17;
              lVar28 = lVar28 + -1;
            } while (lVar28 != 0);
            dVar29 = (double)(local_2f8 + local_30c + local_328[2]);
            if (dVar29 <= dVar40) {
              uVar19 = (ulonglong)(local_328[2] < local_30c);
              if (local_328[(uint)(local_328[2] < local_30c) * 5 + 2] < local_2f8) {
                uVar19 = 2;
              }
              lVar28 = uVar19 * 4;
              iVar10 = (int)uVar19;
              uVar23 = *(uint *)(&DAT_8326be64 + (int)lVar28);
              uVar18 = (ulonglong)uVar23;
              lVar16 = ((ulonglong)uVar23 & 0x3fffffff) * 4;
              iVar11 = (int)lVar16;
              uVar12 = *(uint *)(&DAT_8326be64 + iVar11);
              uVar19 = (ulonglong)uVar12;
              lVar17 = ((ulonglong)uVar12 & 0x3fffffff) * 4;
              fVar42 = *(float *)((int)local_328 + (int)((uVar19 + lVar16 & 0xffffffff) << 2) + 8);
              iVar14 = (int)lVar17;
              fVar41 = *(float *)((int)local_328 + (int)((uVar18 + lVar17 & 0xffffffff) << 2) + 8);
              fVar46 = local_328[iVar10 + iVar11 + 2];
              fVar45 = *(float *)((int)local_328 + (int)((uVar18 + lVar28 & 0xffffffff) << 2) + 8);
              fVar44 = local_328[iVar10 + iVar14 + 2];
              fVar2 = *(float *)((int)local_328 + (int)((uVar19 + lVar28 & 0xffffffff) << 2) + 8);
              dVar29 = (double)SQRT((float)((double)(local_328[iVar10 * 5 + 2] -
                                                    (*(float *)((int)local_328 +
                                                               (int)((uVar19 + ((ulonglong)uVar12 &
                                                                               0x3fffffff) * 4 &
                                                                     0xffffffff) << 2) + 8) +
                                                    *(float *)((int)local_328 +
                                                              (int)((uVar18 + ((ulonglong)uVar23 &
                                                                              0x3fffffff) * 4 &
                                                                    0xffffffff) << 2) + 8))) +
                                           dVar37));
              fVar43 = (float)(dVar33 / dVar29);
              *(float *)((int)local_350 + (int)lVar28) = (float)(dVar29 * dVar33);
              local_350[3] = (fVar42 - fVar41) * fVar43;
              *(float *)((int)local_350 + iVar11) = (fVar46 + fVar45) * fVar43;
              *(float *)((int)local_350 + iVar14) = (fVar44 + fVar2) * fVar43;
            }
            else {
              dVar29 = (double)SQRT((float)(dVar29 + dVar37));
              local_350[2] = (float)(dVar33 / dVar29);
              local_350[3] = (float)(dVar29 * dVar33);
              local_350[0] = (local_308 - local_2fc) * local_350[2];
              local_350[1] = (local_300 - local_328[4]) * local_350[2];
              local_350[2] = (local_328[3] - local_310) * local_350[2];
            }
            pfVar25 = &local_1d8;
            puVar22 = &uStack_198;
            lVar17 = 8;
            do {
              puVar22 = puVar22 + 1;
              pfVar25 = pfVar25 + 2;
              *(undefined8 *)pfVar25 = *puVar22;
              lVar17 = lVar17 + -1;
            } while (lVar17 != 0);
            dVar29 = (double)(local_190 + local_17c + local_168);
            if (dVar29 <= dVar40) {
              uVar19 = (ulonglong)(local_190 < local_17c);
              if (local_1d0[(uint)(local_190 < local_17c) * 5] < local_168) {
                uVar19 = 2;
              }
              lVar28 = uVar19 * 4;
              iVar10 = (int)uVar19;
              uVar23 = *(uint *)(&DAT_8326be70 + (int)lVar28);
              uVar18 = (ulonglong)uVar23;
              lVar16 = ((ulonglong)uVar23 & 0x3fffffff) * 4;
              iVar11 = (int)lVar16;
              uVar12 = *(uint *)(&DAT_8326be70 + iVar11);
              uVar19 = (ulonglong)uVar12;
              lVar17 = ((ulonglong)uVar12 & 0x3fffffff) * 4;
              fVar42 = *(float *)((int)local_1d0 + (int)((uVar19 + lVar16 & 0xffffffff) << 2));
              iVar14 = (int)lVar17;
              fVar41 = *(float *)((int)local_1d0 + (int)((uVar18 + lVar17 & 0xffffffff) << 2));
              fVar46 = local_1d0[iVar10 + iVar11];
              fVar45 = *(float *)((int)local_1d0 + (int)((uVar18 + lVar28 & 0xffffffff) << 2));
              fVar44 = local_1d0[iVar10 + iVar14];
              fVar2 = *(float *)((int)local_1d0 + (int)((uVar19 + lVar28 & 0xffffffff) << 2));
              dVar29 = (double)SQRT((float)((double)(local_1d0[iVar10 * 5] -
                                                    (*(float *)((int)local_1d0 +
                                                               (int)((uVar19 + ((ulonglong)uVar12 &
                                                                               0x3fffffff) * 4 &
                                                                     0xffffffff) << 2)) +
                                                    *(float *)((int)local_1d0 +
                                                              (int)((uVar18 + ((ulonglong)uVar23 &
                                                                              0x3fffffff) * 4 &
                                                                    0xffffffff) << 2)))) + dVar37));
              fVar43 = (float)(dVar33 / dVar29);
              *(float *)((int)local_340 + (int)lVar28) = (float)(dVar29 * dVar33);
              local_340[3] = (fVar42 - fVar41) * fVar43;
              *(float *)((int)local_340 + iVar11) = (fVar46 + fVar45) * fVar43;
              *(float *)((int)local_340 + iVar14) = (fVar44 + fVar2) * fVar43;
            }
            else {
              dVar29 = (double)SQRT((float)(dVar29 + dVar37));
              local_340[2] = (float)(dVar33 / dVar29);
              local_340[3] = (float)(dVar29 * dVar33);
              local_340[0] = (local_178 - local_16c) * local_340[2];
              local_340[1] = (local_170 - local_188) * local_340[2];
              local_340[2] = (fStack_18c - local_180) * local_340[2];
            }
            func_0x827a4488(param_2,&local_2c0,local_350,local_340);
            altv300_21(in_vs32,in_vs43);
            altv300_21(in_vs32,in_vs42);
            altv207_13(in_vs32,in_vs41);
            altv207_13(in_vs32,in_vs40);
            fStack_244 = (float)dVar40;
            fStack_234 = (float)dVar40;
            fStack_224 = (float)dVar40;
            iVar10 = (int)in_r0;
            pfVar25 = (float *)((uint)(auStack_1f0 + iVar10) & 0xfffffff0);
            *pfVar25 = in_register_00010320 * in_register_00010350;
            pfVar25[1] = in_register_00010324 * in_register_00010350;
            pfVar25[2] = in_register_00010328 * in_register_00010350;
            pfVar25[3] = in_vr50 * in_register_00010350;
            pfVar25 = (float *)((uint)(auStack_130 + iVar10) & 0xfffffff0);
            *pfVar25 = in_register_00010300 * in_register_00010340;
            pfVar25[1] = in_register_00010304 * in_register_00010340;
            pfVar25[2] = in_register_00010308 * in_register_00010340;
            pfVar25[3] = in_vr48 * in_register_00010340;
            local_1e4 = local_1f8._4_4_;
            local_124 = (float)dVar40;
            altv207_13(in_vs32,in_vs37);
            altv207_13(in_vs32,in_vs36);
            pfVar25 = (float *)((int)&local_150 + iVar10 & 0xfffffff0);
            *pfVar25 = in_register_000102d0 + in_register_000102c0;
            pfVar25[1] = in_register_000102d4 + in_register_000102c4;
            pfVar25[2] = in_register_000102d8 + in_register_000102c8;
            pfVar25[3] = in_vr45 + in_vr44;
            fStack_144 = local_1f8._4_4_;
            in_vs42 = altv207_13(in_vs32,in_vs42);
            local_248 = (float)((double)(local_2b8 * local_2c0) * dVar38) -
                        (float)((double)local_2b4 * dVar38) * local_2bc;
            puVar13 = (undefined4 *)((int)&local_120 + iVar10 & 0xfffffff0);
            *puVar13 = in_register_000102a0;
            puVar13[1] = in_register_000102a4;
            puVar13[2] = in_register_000102a8;
            puVar13[3] = in_vr42;
            local_238 = (float)((double)local_2b4 * dVar38) * local_2c0 +
                        (float)((double)(local_2b8 * local_2bc) * dVar38);
            local_228 = (float)(dVar37 - (double)((float)((double)(local_2bc * local_2bc) * dVar38)
                                                 + (float)((double)(local_2c0 * local_2c0) * dVar38)
                                                 ));
            puVar27[1] = local_118;
            *(float *)((int)puVar27 + 0xc) = (float)dVar37;
            *puVar27 = local_120;
            puVar27[-1] = CONCAT44(local_228,fStack_224);
            puVar27[-3] = CONCAT44(local_238,fStack_234);
            puVar27[-6] = local_250;
            puVar27[-5] = CONCAT44(local_248,fStack_244);
            puVar27[-4] = local_240;
            puVar27[-2] = local_230;
          }
          param_6 = param_6 + -1;
          param_5 = param_5 + 0x40;
          psVar26 = psVar26 + 2;
          param_8 = param_8 + 4;
        } while (param_6 != 0);
      }
    }
  }
  FUN_82efd1e4();
  FUN_82efc928();
  return;
}

