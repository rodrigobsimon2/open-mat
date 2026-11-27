// rea decompile_all
// name: entry
// address: 0x82c84610
// body: available
// range: 0x82c84610-0x82c84e7b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 529f524722dbab06ec36f21c643d05da7dbcbef2cc9c2b2c4bd9883fe7aa10e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_pending_writers_probe/seeds.tsv (sha256 559ba5c3030904fb7ac322df8819dddad5ffa6987ae2acfcf49e7efa7b66c325: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,uint *param_2,uint param_3,undefined8 param_4,int param_5)

{
  uint uVar1;
  uint *puVar3;
  int *piVar4;
  int iVar5;
  char cVar6;
  ulonglong uVar2;
  undefined4 *puVar7;
  longlong lVar8;
  uint uVar9;
  uint *puVar10;
  double dVar11;
  undefined4 uStack_2c0;
  undefined4 uStack_2bc;
  undefined4 uStack_2b8;
  undefined4 uStack_2b4;
  float fStack_2b0;
  undefined4 uStack_2ac;
  undefined4 uStack_2a8;
  float fStack_2a4;
  undefined4 uStack_2a0;
  undefined4 uStack_29c;
  undefined4 uStack_298;
  undefined4 uStack_294;
  undefined4 uStack_290;
  undefined4 uStack_28c;
  undefined4 uStack_288;
  undefined4 uStack_284;
  undefined4 uStack_280;
  undefined4 uStack_27c;
  undefined4 uStack_278;
  undefined4 uStack_274;
  uint uStack_270;
  uint uStack_26c;
  undefined1 auStack_268 [8];
  undefined1 auStack_260 [16];
  undefined4 uStack_250;
  undefined4 uStack_24c;
  undefined4 uStack_248;
  undefined4 uStack_244;
  undefined4 uStack_240;
  undefined4 uStack_23c;
  undefined4 uStack_238;
  undefined4 uStack_234;
  undefined4 uStack_230;
  undefined4 uStack_22c;
  undefined4 uStack_228;
  undefined4 uStack_224;
  undefined4 uStack_220;
  undefined4 uStack_21c;
  undefined4 uStack_218;
  undefined4 uStack_214;
  undefined4 uStack_210;
  undefined4 uStack_20c;
  undefined4 uStack_208;
  undefined4 uStack_204;
  undefined4 uStack_200;
  undefined4 uStack_1fc;
  undefined4 uStack_1f8;
  undefined4 uStack_1f4;
  undefined4 uStack_1f0;
  undefined4 uStack_1ec;
  undefined4 uStack_1e8;
  undefined4 uStack_1e4;
  undefined4 uStack_1e0;
  undefined4 uStack_1dc;
  undefined4 uStack_1d8;
  undefined4 uStack_1d4;
  undefined4 uStack_1d0;
  undefined4 uStack_1cc;
  undefined4 uStack_1c8;
  undefined4 uStack_1c4;
  undefined4 uStack_1c0;
  undefined4 uStack_1bc;
  undefined4 uStack_1b8;
  undefined4 uStack_1b4;
  undefined4 uStack_1b0;
  undefined4 uStack_1ac;
  undefined4 uStack_1a8;
  undefined4 uStack_1a4;
  float fStack_1a0;
  undefined4 uStack_19c;
  undefined4 uStack_198;
  float fStack_194;
  undefined4 uStack_190;
  undefined4 uStack_18c;
  undefined4 uStack_188;
  undefined4 uStack_184;
  undefined4 uStack_180;
  undefined4 uStack_17c;
  undefined4 uStack_178;
  undefined4 uStack_174;
  undefined4 uStack_170;
  undefined4 uStack_16c;
  undefined4 uStack_168;
  undefined4 uStack_164;
  undefined4 uStack_160;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  undefined4 uStack_154;
  float fStack_150;
  undefined4 uStack_14c;
  undefined4 uStack_148;
  float fStack_144;
  undefined4 uStack_140;
  undefined4 uStack_13c;
  undefined4 uStack_138;
  undefined4 uStack_134;
  undefined4 uStack_130;
  undefined4 uStack_12c;
  undefined4 uStack_128;
  undefined4 uStack_124;
  undefined4 uStack_120;
  undefined4 uStack_11c;
  undefined4 uStack_118;
  undefined4 uStack_114;
  undefined4 uStack_110;
  undefined4 uStack_10c;
  undefined4 uStack_108;
  undefined4 uStack_104;
  float fStack_100;
  undefined4 uStack_fc;
  undefined4 uStack_f8;
  float fStack_f4;
  undefined4 uStack_f0;
  undefined4 uStack_ec;
  undefined4 uStack_e8;
  undefined4 uStack_e4;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  float fStack_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  float fStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  
  puVar3 = (uint *)FUN_82efc8ec();
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  puVar3[4] = 0;
  puVar3[5] = 0;
  puVar3[6] = 0;
  uVar9 = param_2[9];
  if (((int)uVar9 < 0) || (9 < (int)uVar9)) {
    piVar4 = (int *)0x0;
  }
  else {
    piVar4 = *(int **)((uVar9 + 0x5f) * 4 + DAT_83574a08);
  }
  puVar3[2] = (uint)piVar4;
  iVar5 = (**(code **)(*piVar4 + 0xbc))();
  if ((iVar5 < 0) || (9 < iVar5)) {
    uVar9 = 0;
  }
  else {
    uVar9 = *(uint *)((iVar5 + 0x5f) * 4 + DAT_83574a08);
  }
  puVar3[1] = param_3;
  puVar3[3] = uVar9;
  *puVar3 = (uint)param_2;
  if ((((int)param_2[10] < 1) || (iVar5 = func_0x82c83d58(puVar3,param_2[10],param_4), iVar5 != 0))
     && (iVar5 = func_0x82c83d58(puVar3,*param_2,param_4), iVar5 != 0)) {
    uRam8333a83c = 1;
    dVar11 = 0.0;
    uRam8333a894 = puVar3[0x4d];
    uRam8333a898 = puVar3[0x4e];
    uRam8333a89c = puVar3[0x4f];
    uRam8333a8a0 = puVar3[0x50];
    puVar3[7] = 0;
    puVar3[0xc] = 0;
    puVar3[0xf] = 0;
    puVar3[8] = 0xffffffff;
    puVar3[9] = 2;
    puVar3[10] = 0;
    puVar3[0xb] = 0xffffffff;
    puVar3[0x12] = 0;
    puVar3[0x15] = 0;
    puVar3[0x13] = 0xffffffff;
    puVar3[0x14] = 0;
    puVar3[0x16] = 0;
    puVar3[0x17] = 0xffffffff;
    puVar3[0x18] = 0xffffffff;
    puVar3[0x19] = 0xffffffff;
    puVar3[0x1c] = 0;
    puVar3[0x1d] = 0;
    puVar3[0x1e] = 0;
    puVar3[7] = *param_2;
    puVar3[5] = 1;
    uStack_200 = *(undefined4 *)(puVar3[1] + 4);
    uStack_1f0 = 0;
    uStack_1e4 = 0;
    uStack_1fc = 2;
    uStack_1f8 = 0;
    uStack_1f4 = 0xffffffff;
    uStack_1ec = 0;
    uStack_1e8 = 0;
    uStack_1e0 = 8;
    uStack_1dc = 1;
    uStack_1d8 = 0;
    uStack_1d4 = 0xffffffff;
    uStack_1d0 = 0;
    uStack_1cc = 0;
    uStack_1c8 = 0;
    uStack_1c4 = 0xffffffff;
    uStack_1c0 = 0xffffffff;
    uStack_1bc = 0xffffffff;
    uStack_1b8 = 0;
    uStack_1b4 = 0;
    uStack_250 = *(undefined4 *)(puVar3[1] + 0x1c);
    uStack_240 = 0;
    uVar9 = puVar3[2];
    uStack_234 = 0;
    uVar1 = puVar3[3];
    uStack_24c = 2;
    uStack_248 = 0;
    uStack_244 = 0xffffffff;
    uStack_23c = 0;
    uStack_238 = 0;
    uStack_230 = 8;
    uStack_22c = 1;
    uStack_228 = 0;
    uStack_224 = 0xffffffff;
    uStack_220 = 0;
    uStack_21c = 0;
    uStack_218 = 0;
    uStack_214 = 0xffffffff;
    uStack_210 = 0xffffffff;
    uStack_20c = 0xffffffff;
    uStack_208 = 0;
    uStack_204 = 0;
    cVar6 = func_0x82904660(&uStack_200);
    if (((cVar6 == '\0') || (iVar5 = func_0x82b9d0a8(uVar9,&uStack_200,0,0), iVar5 == 0)) &&
       ((cVar6 = func_0x82904660(&uStack_250), cVar6 != '\0' &&
        (iVar5 = func_0x82b9d0a8(uVar1,&uStack_250,0,0), iVar5 != 0)))) {
      puVar3[4] = 1;
    }
    else {
      puVar3[4] = 0;
    }
    if (DAT_83574a68 != 0) {
      if (*(int *)(DAT_83574a68 + 4) != 0) {
        *(undefined4 *)(*(int *)(DAT_83574a68 + 4) + 0x69c) = 0;
        *(undefined4 *)(*(int *)(DAT_83574a68 + 4) + 0x6a0) = 0;
      }
      if (*(int *)(DAT_83574a68 + 8) != 0) {
        *(undefined4 *)(*(int *)(DAT_83574a68 + 8) + 0x69c) = 0;
        *(undefined4 *)(*(int *)(DAT_83574a68 + 8) + 0x6a0) = 0;
      }
    }
    puVar3[0x45] = 0;
    if (param_5 == 0) {
      *(undefined4 *)(puVar3[2] + 0x670) = 0xffffffff;
      func_0x82c1cc38(puVar3[2],0);
      func_0x82c1cc48(puVar3[2],0);
      *(undefined4 *)(puVar3[2] + 17000) = 0;
      *(undefined4 *)(puVar3[3] + 0x670) = 0xffffffff;
      func_0x82c1cc38(puVar3[3],0);
      func_0x82c1cc48(puVar3[3],0);
      *(undefined4 *)(puVar3[3] + 17000) = 0;
      puVar3[0x42] = 0;
      puVar3[0x45] = 1;
      func_0x82c83380(puVar3 + 0x1f,0);
      puVar3[0x3b] = 0;
      puVar7 = &uStack_110;
      lVar8 = -0x7dec4f38;
      uStack_110 = *(undefined4 *)(puVar3[1] + 4);
      uStack_2c0 = *(undefined4 *)(puVar3[1] + 0x1c);
      fStack_100 = (float)dVar11;
      fStack_f4 = (float)dVar11;
      uStack_10c = 2;
      uStack_108 = 0;
      uStack_104 = 0xffffffff;
      uStack_fc = 0;
      uStack_f8 = 0;
      uStack_f0 = 8;
      uStack_ec = 1;
      uStack_e8 = 0;
      uStack_e4 = 0xffffffff;
      uStack_e0 = 0;
      uStack_dc = 0;
      uStack_d8 = 0;
      uStack_d4 = 0xffffffff;
      uStack_d0 = 0xffffffff;
      uStack_cc = 0xffffffff;
      uStack_c8 = 0;
      uStack_c4 = 0;
    }
    else {
      iVar5 = *(int *)(*puVar3 + 0x1c);
      *(undefined4 *)(puVar3[2] + 0x670) = 0xffffffff;
      if (iVar5 == 0) {
        func_0x82c1cc38(puVar3[2],1);
        func_0x82c1cc48(puVar3[2],1);
        *(undefined4 *)(puVar3[2] + 17000) = 0;
        *(undefined4 *)(puVar3[3] + 0x670) = 0xffffffff;
        func_0x82c1cc38(puVar3[3],1);
        func_0x82c1cc48(puVar3[3],1);
        *(undefined4 *)(puVar3[3] + 17000) = 0;
        puVar3[0x42] = 0;
        puVar3[0x3b] = 0;
        func_0x82ef11a8(auStack_260,0xffffffff8213b0c8);
        func_0x82ef11a8(&uStack_270,(ulonglong)*puVar3 + 4);
        func_0x82ef11a8(auStack_268,(ulonglong)*puVar3 + 10);
        if (((puVar3[0x44] == 0) || (iVar5 = func_0x82ef11e0(auStack_260,auStack_268), iVar5 != 0))
           || (iVar5 = func_0x82ef11e0(&uStack_270,auStack_268), iVar5 != 0)) {
          puVar3[0x44] = 0;
          puVar7 = &uStack_c0;
          lVar8 = (ulonglong)*puVar3 + 4;
          uStack_c0 = *(undefined4 *)(puVar3[1] + 4);
          uStack_2c0 = *(undefined4 *)(puVar3[1] + 0x1c);
          fStack_b0 = (float)dVar11;
          fStack_a4 = (float)dVar11;
          uStack_bc = 2;
          uStack_b8 = 0;
          uStack_b4 = 0xffffffff;
          uStack_ac = 0;
          uStack_a8 = 0;
          uStack_a0 = 8;
          uStack_9c = 1;
          uStack_98 = 0;
          uStack_94 = 0xffffffff;
          uStack_90 = 0;
          uStack_8c = 0;
          uStack_88 = 0;
          uStack_84 = 0xffffffff;
          uStack_80 = 0xffffffff;
          uStack_7c = 0xffffffff;
          uStack_78 = 0;
          uStack_74 = 0;
        }
        else {
          puVar7 = &uStack_160;
          uStack_2c0 = *(undefined4 *)(puVar3[1] + 0x1c);
          uStack_160 = *(undefined4 *)(puVar3[1] + 4);
          fStack_150 = (float)dVar11;
          fStack_144 = (float)dVar11;
          uStack_15c = 2;
          uStack_158 = 0;
          lVar8 = (ulonglong)*puVar3 + 10;
          uStack_154 = 0xffffffff;
          uStack_14c = 0;
          uStack_148 = 0;
          uStack_140 = 8;
          uStack_13c = 1;
          uStack_138 = 0;
          uStack_134 = 0xffffffff;
          uStack_130 = 0;
          uStack_12c = 0;
          uStack_128 = 0;
          uStack_124 = 0xffffffff;
          uStack_120 = 0xffffffff;
          uStack_11c = 0xffffffff;
          uStack_118 = 0;
          uStack_114 = 0;
        }
      }
      else {
        func_0x82c1cc38(puVar3[2],1);
        func_0x82c1cc48(puVar3[2],0);
        *(undefined4 *)(puVar3[2] + 17000) = 0;
        *(undefined4 *)(puVar3[3] + 0x670) = 0xffffffff;
        func_0x82c1cc38(puVar3[3],1);
        func_0x82c1cc48(puVar3[3],0);
        *(undefined4 *)(puVar3[3] + 17000) = 0;
        puVar3[0x42] = 1;
        if ((puVar3[0x44] == 0) || (*(uint *)(*puVar3 + 0x20) == 0)) {
          puVar3[0x44] = 0;
          puVar3[0x3a] = *(uint *)(*puVar3 + 0x1c);
        }
        else {
          puVar3[0x3a] = *(uint *)(*puVar3 + 0x20);
        }
        puVar3[0x3c] = 0;
        puVar7 = &uStack_1b0;
        puVar3[0x3b] = 1;
        lVar8 = -0x7dec4f38;
        uStack_2c0 = *(undefined4 *)(puVar3[1] + 0x1c);
        uStack_1b0 = *(undefined4 *)(puVar3[1] + 4);
        fStack_1a0 = (float)dVar11;
        fStack_194 = (float)dVar11;
        uStack_1ac = 2;
        uStack_1a8 = 0;
        uStack_1a4 = 0xffffffff;
        uStack_19c = 0;
        uStack_198 = 0;
        uStack_190 = 8;
        uStack_18c = 1;
        uStack_188 = 0;
        uStack_184 = 0xffffffff;
        uStack_180 = 0;
        uStack_17c = 0;
        uStack_178 = 0;
        uStack_174 = 0xffffffff;
        uStack_170 = 0xffffffff;
        uStack_16c = 0xffffffff;
        uStack_168 = 0;
        uStack_164 = 0;
      }
    }
    fStack_2b0 = (float)dVar11;
    uStack_2bc = 2;
    fStack_2a4 = (float)dVar11;
    uStack_2b8 = 0;
    uStack_2b4 = 0xffffffff;
    uStack_2ac = 0;
    uStack_2a0 = 8;
    uStack_2a8 = 0;
    uStack_294 = 0xffffffff;
    uStack_298 = 0;
    uStack_29c = 1;
    uStack_290 = 0;
    uStack_284 = 0xffffffff;
    uStack_288 = 0;
    uStack_28c = 0;
    uStack_27c = 0xffffffff;
    uStack_280 = 0xffffffff;
    uStack_278 = 0;
    uStack_274 = 0;
    func_0x82c84320(puVar3 + 0x1f,puVar7,&uStack_2c0,lVar8,puVar3[2],puVar3[4]);
    uStack_270 = puVar3[2];
    uStack_26c = puVar3[3];
    puVar10 = &uStack_270;
    lVar8 = 2;
    do {
      uVar9 = *puVar10;
      if (uVar9 != 0) {
        *(undefined4 *)(uVar9 + 0x3c04) = 0xffffffff;
        *(undefined4 *)(uVar9 + 0x3c08) = 0;
        fStack_2b0 = (float)dVar11;
        *(undefined4 *)(uVar9 + 0x3c9c) = 0xffffffff;
        fStack_2a4 = (float)dVar11;
        *(undefined4 *)(uVar9 + 0x3ca0) = 0;
        uStack_2c0 = 0xffffffff;
        uStack_2bc = 2;
        uStack_2b8 = 0;
        uStack_2b4 = 0xffffffff;
        uStack_2ac = 0;
        uStack_2a8 = 0;
        uStack_2a0 = 8;
        uStack_29c = 1;
        uStack_298 = 0;
        uStack_294 = 0xffffffff;
        uStack_290 = 0;
        uStack_28c = 0;
        uStack_288 = 0;
        uStack_284 = 0xffffffff;
        uStack_280 = 0xffffffff;
        uStack_27c = 0xffffffff;
        uStack_278 = 0;
        uStack_274 = 0;
        func_0x82b96f48(uVar9);
        FUN_82efcac0(uVar9 + 0x65a0,&uStack_2c0,0x50);
        if (*(int **)(uVar9 + 0x426c) != (int *)0x0) {
          (**(code **)(**(int **)(uVar9 + 0x426c) + 0xc))();
          func_0x82c8ffe0((ulonglong)*(uint *)(uVar9 + 0x426c) + 0x304);
        }
        uVar2 = func_0x82c8be48(uVar9);
        if ((uVar2 & 0xffffffff) != 0) {
          func_0x82e62020(uVar2 + 0x120);
          func_0x82e61a60(uVar2 + 0x74);
        }
        iVar5 = func_0x82c8be58(uVar9);
        if (iVar5 != 0) {
          func_0x82c8a7d0();
        }
        iVar5 = func_0x82c8be68(uVar9);
        if (iVar5 != 0) {
          func_0x82cf8390();
        }
      }
      lVar8 = lVar8 + -1;
      puVar10 = puVar10 + 1;
    } while (lVar8 != 0);
    if ((param_5 != 0) && (puVar3[0x42] == 0)) {
      func_0x82ef1220(puVar3 + 0x22);
    }
    if (puVar3[0x44] == 0) {
      *(undefined4 *)(puVar3[2] + 0xf70) = 0;
      *(undefined4 *)(puVar3[3] + 0xf70) = 0;
    }
    else {
      *(undefined4 *)(puVar3[2] + 0xf70) = 1;
      *(undefined4 *)(puVar3[3] + 0xf70) = 1;
    }
  }
  return;
}

