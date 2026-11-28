// rea decompile_all
// name: entry
// address: 0x827f8d50
// body: available
// range: 0x827f8d50-0x827f987f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4bd36f73c40d93c749a617c4b0dd4bb88df951d763c17cdeb594412f1f18cb05
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x827f987c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_parts2_probe/seeds.tsv (sha256 d7196a936b3d0c023244e4341b3130d8a6a93d701f21b25a2f7b7518fbbe10f3: 1 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 0 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,undefined8 param_2,int *param_3,ulonglong param_4)

{
  undefined2 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 *puVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined2 uVar8;
  longlong lVar9;
  ulonglong uVar10;
  undefined *puVar11;
  undefined1 *puVar12;
  undefined8 *puVar13;
  int *piVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  int iVar18;
  undefined1 uVar19;
  int iVar20;
  ulonglong uVar21;
  undefined4 *puVar22;
  longlong lVar23;
  uint uStack_2f0;
  char acStack_2e0 [56];
  int iStack_2a8;
  short asStack_2a4 [4];
  uint uStack_29c;
  undefined *puStack_298;
  undefined *apuStack_290 [4];
  undefined *puStack_280;
  undefined *puStack_27c;
  undefined *puStack_278;
  undefined *apuStack_270 [4];
  undefined *puStack_260;
  undefined *puStack_25c;
  undefined *puStack_258;
  undefined *puStack_254;
  undefined *puStack_250;
  undefined *puStack_24c;
  undefined *puStack_248;
  undefined *puStack_244;
  undefined *puStack_240;
  undefined *puStack_23c;
  undefined *puStack_238;
  undefined *puStack_234;
  undefined *puStack_230;
  undefined *puStack_22c;
  undefined *puStack_228;
  undefined *puStack_224;
  undefined *puStack_220;
  undefined *puStack_21c;
  undefined *puStack_218;
  undefined *puStack_214;
  undefined *puStack_210;
  undefined *apuStack_200 [4];
  undefined *puStack_1f0;
  undefined *puStack_1ec;
  undefined *puStack_1e8;
  undefined *puStack_1e4;
  undefined *puStack_1e0;
  undefined *puStack_1dc;
  undefined *puStack_1d8;
  undefined *puStack_1d4;
  undefined *puStack_1d0;
  undefined *puStack_1cc;
  undefined *puStack_1c8;
  undefined *puStack_1c4;
  undefined *puStack_1c0;
  undefined *puStack_1bc;
  undefined *puStack_1b8;
  undefined *puStack_1b4;
  undefined *puStack_1b0;
  undefined *puStack_1ac;
  undefined *puStack_1a8;
  undefined *puStack_1a4;
  undefined *puStack_1a0;
  undefined4 uStack_19c;
  undefined4 uStack_198;
  undefined4 uStack_194;
  undefined4 uStack_190;
  undefined4 uStack_18c;
  undefined4 uStack_188;
  undefined4 uStack_184;
  undefined *puStack_180;
  undefined *puStack_17c;
  undefined *puStack_178;
  undefined *puStack_174;
  undefined *puStack_170;
  undefined *puStack_16c;
  undefined4 uStack_168;
  undefined4 uStack_164;
  undefined4 uStack_160;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  undefined4 uStack_154;
  undefined4 uStack_150;
  undefined4 uStack_14c;
  undefined4 uStack_148;
  undefined4 uStack_144;
  undefined4 uStack_140;
  undefined4 uStack_13c;
  int iStack_134;
  undefined4 auStack_130 [2];
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  int aiStack_100 [64];
  
  iVar5 = FUN_82efc8d0();
  uStack_2f0 = 0;
  uVar21 = 0;
  if ((param_4 & 0xffffffff) == 0) {
    uStack_2f0 = 0x1037e3f;
  }
  else {
    if (((param_4 & 1) != 0) || ((param_4 & 2) != 0)) {
      uStack_2f0 = 0x40;
      uVar21 = 0x40;
    }
    if ((param_4 & 0x10) != 0) {
      uVar21 = uVar21 | 0x81a1;
      uStack_2f0 = (uint)uVar21;
    }
    if ((param_4 & 0x20) != 0) {
      uVar21 = uVar21 | 0x40000;
      uStack_2f0 = (uint)uVar21;
    }
    if ((param_4 & 0x100) != 0) {
      uVar21 = uVar21 | 0x80000;
      uStack_2f0 = (uint)uVar21;
    }
    if ((param_4 & 0x40) != 0) {
      uVar21 = uVar21 | 0x200000;
      uStack_2f0 = (uint)uVar21;
    }
    if ((param_4 & 0x80) != 0) {
      uVar21 = uVar21 | 0x400021;
      uStack_2f0 = (uint)uVar21;
    }
    if ((param_4 & 4) == 0) goto LAB_827f8e48;
    uStack_2f0 = (uint)uVar21 | 0x800000;
  }
  uVar21 = (ulonglong)uStack_2f0;
LAB_827f8e48:
  *param_3 = 0;
  iVar6 = func_0x8279d3b0();
  if (iVar6 == 0) {
    puVar7 = (undefined4 *)func_0x8279dd90(0x3d,2);
  }
  else {
    puVar7 = (undefined4 *)func_0x8279cf88(0x3c4);
  }
  if (puVar7 == (undefined4 *)0x0) {
    puVar22 = (undefined4 *)0x0;
  }
  else {
    puVar22 = puVar7 + 1;
    *puVar7 = 0x18;
    lVar9 = 0x17;
    puVar7 = puVar22;
    do {
      *puVar7 = 0xffffffff;
      puVar7[1] = 0xffffffff;
      puVar12 = (undefined1 *)((int)puVar7 + 0x1e);
      puVar7[2] = 0;
      puVar7[3] = 0;
      *(undefined2 *)(puVar7 + 4) = 0;
      *(undefined2 *)((int)puVar7 + 0x12) = 0;
      lVar23 = 6;
      *(undefined2 *)(puVar7 + 5) = 0;
      *(undefined2 *)((int)puVar7 + 0x16) = 0;
      *(undefined2 *)(puVar7 + 6) = 0;
      *(undefined2 *)((int)puVar7 + 0x1a) = 0;
      *(undefined2 *)(puVar7 + 7) = 0;
      *(undefined1 *)((int)puVar7 + 0x1e) = 0;
      do {
        puVar12 = puVar12 + 1;
        *puVar12 = 0;
        lVar23 = lVar23 + -1;
      } while (lVar23 != 0);
      lVar9 = lVar9 + -1;
      puVar7 = puVar7 + 10;
    } while (-1 < lVar9);
  }
  apuStack_270[0] = &UNK_820f37f8;
  apuStack_270[1] = &UNK_820f37f4;
  apuStack_270[2] = &UNK_820f37f0;
  apuStack_270[3] = &UNK_820f37ec;
  puStack_260 = &UNK_820f37e8;
  puStack_25c = &UNK_820f37f8;
  puStack_248 = &UNK_820f37e4;
  puStack_244 = &UNK_820f37e0;
  puStack_240 = &UNK_820f37dc;
  puStack_23c = &UNK_820f37d8;
  puStack_238 = &UNK_820f37d4;
  puStack_254 = &UNK_820f37d0;
  puStack_250 = &UNK_820f37cc;
  puStack_24c = &UNK_820f37c8;
  puStack_258 = &UNK_820f37c4;
  puStack_228 = &UNK_820f37b4;
  puStack_234 = &UNK_820f37c0;
  puStack_230 = &UNK_820f37bc;
  puStack_22c = &UNK_820f37b8;
  puStack_224 = &UNK_820f37b0;
  puStack_220 = &UNK_820f37ac;
  puStack_21c = &UNK_820f37a8;
  puStack_218 = &UNK_820f37a4;
  puStack_214 = &UNK_820f37c4;
  puStack_210 = &UNK_820f37a0;
  apuStack_200[0] = &UNK_820f379c;
  apuStack_200[1] = &UNK_820f3798;
  apuStack_200[2] = &UNK_820f3794;
  apuStack_200[3] = &UNK_820f3794;
  puStack_1f0 = &UNK_820f3790;
  puStack_1ec = &UNK_820f379c;
  puStack_1e8 = &UNK_820f378c;
  puStack_1e4 = &UNK_820f3788;
  puStack_1e0 = &UNK_820f3788;
  puStack_1dc = &UNK_820f3784;
  puStack_1d8 = &UNK_820f3784;
  puStack_1d4 = &UNK_820f3780;
  puStack_1d0 = &UNK_820f3780;
  puStack_1cc = &UNK_820f377c;
  puStack_1c8 = &UNK_820f3778;
  puStack_1c4 = &UNK_820f3770;
  puStack_1c0 = &UNK_820f376c;
  puStack_1bc = &UNK_820f3768;
  puStack_1b8 = &UNK_820f3764;
  puStack_1b4 = &UNK_820f3774;
  puStack_1b0 = &UNK_820f3774;
  puStack_1ac = &UNK_820f3760;
  puStack_1a8 = &UNK_820f375c;
  puStack_1a4 = &UNK_820f3758;
  puStack_1a0 = &UNK_820f3754;
  uStack_19c = 0;
  uStack_198 = 0;
  uStack_194 = 0;
  uStack_190 = 0;
  uStack_18c = 0;
  uStack_188 = 0;
  uStack_184 = 0;
  puStack_180 = &UNK_820f3788;
  puStack_17c = &UNK_820f3788;
  puStack_178 = &UNK_820f3784;
  puStack_174 = &UNK_820f3784;
  puStack_170 = &UNK_820f3780;
  puStack_16c = &UNK_820f3780;
  uStack_168 = 0;
  uStack_164 = 0;
  uStack_160 = 0;
  uStack_15c = 0;
  uStack_158 = 0;
  uStack_154 = 0;
  uStack_150 = 0;
  uStack_14c = 0;
  uStack_148 = 0;
  uStack_144 = 0;
  uStack_140 = 0;
  uStack_13c = 0;
  acStack_2e0[0] = '\0';
  acStack_2e0[1] = 0;
  acStack_2e0[2] = 0;
  acStack_2e0[3] = 0;
  acStack_2e0[4] = 0;
  acStack_2e0[5] = 0;
  acStack_2e0[6] = 0;
  acStack_2e0[7] = 0;
  lVar9 = 0xc;
  acStack_2e0[8] = 0;
  acStack_2e0[9] = 0;
  acStack_2e0[10] = 0;
  acStack_2e0[0xb] = 0;
  acStack_2e0[0x1b] = 2;
  acStack_2e0[0x21] = 2;
  acStack_2e0[0x30] = 2;
  acStack_2e0[0xc] = 0;
  acStack_2e0[0xd] = 0;
  acStack_2e0[0xe] = 0;
  acStack_2e0[0xf] = 0;
  acStack_2e0[0x10] = 0;
  acStack_2e0[0x11] = 0;
  acStack_2e0[0x12] = 0;
  acStack_2e0[0x13] = 0;
  acStack_2e0[0x14] = 0;
  acStack_2e0[0x15] = 0;
  acStack_2e0[0x16] = 0;
  acStack_2e0[0x17] = 0;
  acStack_2e0[0x18] = 1;
  acStack_2e0[0x19] = 0;
  acStack_2e0[0x1a] = 0;
  acStack_2e0[0x1c] = 0;
  acStack_2e0[0x1d] = 0;
  acStack_2e0[0x1e] = 1;
  apuStack_290[0] = &UNK_820f3750;
  apuStack_290[1] = &UNK_820f374c;
  apuStack_290[2] = &UNK_820f3748;
  apuStack_290[3] = &UNK_820f3744;
  puStack_280 = &UNK_820f373c;
  puStack_27c = &UNK_820f3738;
  puStack_278 = &UNK_820f3740;
  acStack_2e0[0x1f] = 0;
  acStack_2e0[0x20] = 0;
  acStack_2e0[0x22] = 0;
  acStack_2e0[0x23] = 0;
  acStack_2e0[0x24] = 0;
  acStack_2e0[0x25] = 0;
  acStack_2e0[0x26] = 0;
  acStack_2e0[0x27] = 0;
  acStack_2e0[0x28] = 0;
  acStack_2e0[0x29] = 0;
  acStack_2e0[0x2a] = 0;
  acStack_2e0[0x2b] = 0;
  acStack_2e0[0x2c] = 0;
  acStack_2e0[0x2d] = 1;
  acStack_2e0[0x2e] = 0;
  acStack_2e0[0x2f] = 0;
  acStack_2e0[0x31] = 0;
  acStack_2e0[0x32] = 0;
  acStack_2e0[0x33] = 0;
  acStack_2e0[0x34] = 0;
  acStack_2e0[0x35] = 0;
  puVar4 = &uStack_108;
  do {
    puVar13 = puVar4;
    puVar4 = puVar13 + 1;
    *puVar4 = 0;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  *(undefined4 *)(puVar13 + 2) = 0;
  puVar11 = &UNK_820f2340;
  uVar17 = 0;
  puStack_298 = &UNK_820f2340;
  do {
    lVar9 = 0;
    iStack_2a8 = 0x2e;
    do {
      iVar6 = (int)lVar9;
      piVar14 = (int *)((*(int *)(puVar11 + (int)((uVar17 & 0xffffffff) << 2)) * 9 + iVar6) * 4 +
                       iRam83574a24);
      if (*piVar14 != 0) {
        uVar10 = uVar17 + (uVar17 & 0x7fffffff) * 2;
        uStack_29c = (uint)uVar10;
        asStack_2a4[0] = (short)*(char *)((int)piVar14 + 0xd);
        asStack_2a4[1] = (short)*(char *)((int)piVar14 + 0xe);
        uVar15 = 0;
        asStack_2a4[2] = (short)*(char *)((int)piVar14 + 0xf);
        if (acStack_2e0[iVar6 + uStack_29c] == '\0') {
          if (asStack_2a4[0] != -1) {
            uVar15 = (uint)(1 << ((int)asStack_2a4[0] - 1U & 0x3f)) & uVar21;
          }
          if (asStack_2a4[1] != -1) {
            uVar15 = (uint)(1 << ((int)asStack_2a4[1] - 1U & 0x3f)) & uVar21 | uVar15;
          }
          if (asStack_2a4[2] != -1) {
            uVar15 = (uint)(1 << ((int)asStack_2a4[2] - 1U & 0x3f)) & uVar21 | uVar15;
          }
        }
        else if (asStack_2a4[(char)(acStack_2e0[iVar6 + uStack_29c] + -1)] != -1) {
          uVar15 = (uint)(1 << ((int)asStack_2a4[(char)(acStack_2e0[iVar6 + uStack_29c] + -1)] - 1U
                               & 0x3f)) & uVar21;
        }
        uVar16 = 1;
        iVar20 = 0;
        do {
          puVar11 = puStack_298;
          if (uVar15 == 0) break;
          if ((*(int *)((int)aiStack_100 + iVar20) == 0) && ((uVar16 & uVar15) != 0)) {
            iVar2 = *(int *)(*(int *)(iVar5 + 0x18) + 0xe8);
            uVar1 = *(undefined2 *)((int)((lVar9 + uVar10 + 2 & 0xffffffff) << 2) + iVar2);
            uVar8 = func_0x827f2640(uVar17,lVar9,uVar1);
            iVar18 = (int)uVar17;
            uVar19 = *(undefined1 *)((int)((lVar9 + uVar10 & 0xffffffff) << 2) + iVar2 + 10);
            if (iVar18 == 3) {
              if ((int)param_4 == 0) {
                uVar19 = 0;
              }
              else {
                uVar19 = *(undefined1 *)(iStack_2a8 + iVar2);
              }
            }
            uVar21 = uVar16 & 1;
            *(undefined4 *)((int)aiStack_100 + iVar20) = 1;
            if ((((uVar21 == 0) && ((uVar16 & 0x1004000) == 0)) && ((uVar16 & 0x8000) == 0)) &&
               (((uVar16 & 0x40) == 0 && ((uVar16 & 0x800000) == 0)))) {
              func_0x827a0878((int)puVar22 + *param_3 * 0x28 + 0x12,4,0xffffffff820010e0,
                              *(undefined4 *)((int)apuStack_200 + iVar20));
              func_0x827a0878((int)puVar22 + *param_3 * 0x28 + 0x16,6,0xffffffff820f3730,uVar8);
              func_0x827a0878(puVar22 + *param_3 * 10 + 7,3,0xffffffff820012c8,uVar19);
              func_0x827a0878((int)puVar22 + *param_3 * 0x28 + 0x1f,6,0xffffffff820010e0,
                              *(undefined4 *)((int)apuStack_270 + iVar20));
              puVar22[*param_3 * 10 + 2] = 0;
              puVar22[*param_3 * 10] = iVar18;
              puVar22[*param_3 * 10 + 1] = iVar6;
              *(undefined2 *)(puVar22 + *param_3 * 10 + 4) = uVar1;
              *param_3 = *param_3 + 1;
            }
            uStack_128 = 0;
            uStack_120 = 0;
            uStack_118 = 0;
            uStack_110 = 0;
            uVar10 = (ulonglong)(uVar21 != 0);
            if ((uVar16 & 0x34004) != 0) {
              uVar10 = uVar10 + 1;
              auStack_130[uVar21 != 0] = 0;
            }
            if ((uVar16 & 4) != 0) {
              lVar23 = uVar10 << 2;
              uVar10 = uVar10 + 1;
              *(undefined4 *)((int)auStack_130 + (int)lVar23) = 1;
            }
            if ((uVar16 & 0x40) != 0) {
              lVar23 = uVar10 << 2;
              uVar10 = uVar10 + 1;
              *(undefined4 *)((int)auStack_130 + (int)lVar23) = 2;
            }
            if ((uVar16 & 0x10) != 0) {
              lVar23 = uVar10 << 2;
              uVar10 = uVar10 + 1;
              *(undefined4 *)((int)auStack_130 + (int)lVar23) = 3;
            }
            if ((uVar16 & 0x1004000) != 0) {
              lVar23 = uVar10 << 2;
              uVar10 = uVar10 + 1;
              *(undefined4 *)((int)auStack_130 + (int)lVar23) = 4;
            }
            if ((uVar16 & 0x8000) != 0) {
              lVar23 = uVar10 << 2;
              uVar10 = uVar10 + 1;
              *(undefined4 *)((int)auStack_130 + (int)lVar23) = 5;
            }
            if ((uVar16 & 0x800000) != 0) {
              lVar23 = uVar10 << 2;
              uVar10 = uVar10 + 1;
              *(undefined4 *)((int)auStack_130 + (int)lVar23) = 6;
            }
            if ((int)uVar10 != 0) {
              piVar14 = &iStack_134;
              uVar3 = *(undefined4 *)((int)apuStack_270 + iVar20);
              do {
                func_0x827a0878((int)puVar22 + *param_3 * 0x28 + 0x12,4,0xffffffff820010e0,
                                *(undefined4 *)((int)apuStack_200 + iVar20));
                func_0x827a0878((int)puVar22 + *param_3 * 0x28 + 0x16,6,0xffffffff820f3730,uVar8);
                func_0x827a0878(puVar22 + *param_3 * 10 + 7,3,0xffffffff820012c8,uVar19);
                piVar14 = piVar14 + 1;
                func_0x827a0878((int)puVar22 + *param_3 * 0x28 + 0x1f,6,0xffffffff82003db0,uVar3,
                                apuStack_290[*piVar14]);
                uVar10 = uVar10 - 1;
                puVar22[*param_3 * 10 + 2] = 0;
                puVar22[*param_3 * 10] = iVar18;
                puVar22[*param_3 * 10 + 1] = iVar6;
                *(undefined2 *)(puVar22 + *param_3 * 10 + 4) = uVar1;
                *param_3 = *param_3 + 1;
              } while (uVar10 != 0);
            }
            uVar15 = uVar16 ^ uVar15;
            uVar21 = (ulonglong)uStack_2f0;
            uVar10 = (ulonglong)uStack_29c;
          }
          iVar20 = iVar20 + 4;
          uVar16 = (uVar16 & 0x7fffffff) << 1 | uVar16 >> 0x1f;
          puVar11 = puStack_298;
        } while (iVar20 < 100);
      }
      lVar9 = lVar9 + 1;
      iStack_2a8 = iStack_2a8 + 4;
    } while (iStack_2a8 < 0x3a);
    uVar17 = uVar17 + 1;
    if (0x11 < (int)uVar17) {
      FUN_82efc920(puVar22);
      return;
    }
  } while( true );
}

