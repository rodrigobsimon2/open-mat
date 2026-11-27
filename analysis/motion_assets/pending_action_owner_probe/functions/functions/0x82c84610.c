// rea decompile_all
// name: FUN_82c84610
// address: 0x82c84610
// body: available
// range: 0x82c84610-0x82c84e7b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62109bd6809abf6b59ac4a535f3bf349d0a28f4992ec69a528b65b70299375fe
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/pending_action_owner_probe/seeds.tsv (sha256 efeb2dc18eec61b843d3c97ba071e6065cceeb97edfd62d844b5c7cd32334283: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c84610(undefined8 param_1,uint *param_2,uint param_3,undefined8 param_4,int param_5)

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
  undefined4 local_2c0;
  undefined4 local_2bc;
  undefined4 local_2b8;
  undefined4 local_2b4;
  float local_2b0;
  undefined4 local_2ac;
  undefined4 local_2a8;
  float local_2a4;
  undefined4 local_2a0;
  undefined4 local_29c;
  undefined4 local_298;
  undefined4 local_294;
  undefined4 local_290;
  undefined4 local_28c;
  undefined4 local_288;
  undefined4 local_284;
  undefined4 local_280;
  undefined4 local_27c;
  undefined4 local_278;
  undefined4 local_274;
  uint local_270;
  uint local_26c;
  undefined1 auStack_268 [8];
  undefined1 auStack_260 [16];
  undefined4 local_250;
  undefined4 local_24c;
  undefined4 local_248;
  undefined4 local_244;
  undefined4 local_240;
  undefined4 local_23c;
  undefined4 local_238;
  undefined4 local_234;
  undefined4 local_230;
  undefined4 local_22c;
  undefined4 local_228;
  undefined4 local_224;
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  undefined4 local_1f8;
  undefined4 local_1f4;
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  float local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  float local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  float local_150;
  undefined4 local_14c;
  undefined4 local_148;
  float local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  float local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  float local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  float local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  float local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  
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
    DAT_8333a83c = 1;
    dVar11 = 0.0;
    DAT_8333a894 = puVar3[0x4d];
    DAT_8333a898 = puVar3[0x4e];
    DAT_8333a89c = puVar3[0x4f];
    DAT_8333a8a0 = puVar3[0x50];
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
    local_200 = *(undefined4 *)(puVar3[1] + 4);
    local_1f0 = 0;
    local_1e4 = 0;
    local_1fc = 2;
    local_1f8 = 0;
    local_1f4 = 0xffffffff;
    local_1ec = 0;
    local_1e8 = 0;
    local_1e0 = 8;
    local_1dc = 1;
    local_1d8 = 0;
    local_1d4 = 0xffffffff;
    local_1d0 = 0;
    local_1cc = 0;
    local_1c8 = 0;
    local_1c4 = 0xffffffff;
    local_1c0 = 0xffffffff;
    local_1bc = 0xffffffff;
    local_1b8 = 0;
    local_1b4 = 0;
    local_250 = *(undefined4 *)(puVar3[1] + 0x1c);
    local_240 = 0;
    uVar9 = puVar3[2];
    local_234 = 0;
    uVar1 = puVar3[3];
    local_24c = 2;
    local_248 = 0;
    local_244 = 0xffffffff;
    local_23c = 0;
    local_238 = 0;
    local_230 = 8;
    local_22c = 1;
    local_228 = 0;
    local_224 = 0xffffffff;
    local_220 = 0;
    local_21c = 0;
    local_218 = 0;
    local_214 = 0xffffffff;
    local_210 = 0xffffffff;
    local_20c = 0xffffffff;
    local_208 = 0;
    local_204 = 0;
    cVar6 = func_0x82904660(&local_200);
    if (((cVar6 == '\0') || (iVar5 = func_0x82b9d0a8(uVar9,&local_200,0,0), iVar5 == 0)) &&
       ((cVar6 = func_0x82904660(&local_250), cVar6 != '\0' &&
        (iVar5 = func_0x82b9d0a8(uVar1,&local_250,0,0), iVar5 != 0)))) {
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
      puVar7 = &local_110;
      lVar8 = -0x7dec4f38;
      local_110 = *(undefined4 *)(puVar3[1] + 4);
      local_2c0 = *(undefined4 *)(puVar3[1] + 0x1c);
      local_100 = (float)dVar11;
      local_f4 = (float)dVar11;
      local_10c = 2;
      local_108 = 0;
      local_104 = 0xffffffff;
      local_fc = 0;
      local_f8 = 0;
      local_f0 = 8;
      local_ec = 1;
      local_e8 = 0;
      local_e4 = 0xffffffff;
      local_e0 = 0;
      local_dc = 0;
      local_d8 = 0;
      local_d4 = 0xffffffff;
      local_d0 = 0xffffffff;
      local_cc = 0xffffffff;
      local_c8 = 0;
      local_c4 = 0;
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
        func_0x82ef11a8(&local_270,(ulonglong)*puVar3 + 4);
        func_0x82ef11a8(auStack_268,(ulonglong)*puVar3 + 10);
        if (((puVar3[0x44] == 0) || (iVar5 = func_0x82ef11e0(auStack_260,auStack_268), iVar5 != 0))
           || (iVar5 = func_0x82ef11e0(&local_270,auStack_268), iVar5 != 0)) {
          puVar3[0x44] = 0;
          puVar7 = &local_c0;
          lVar8 = (ulonglong)*puVar3 + 4;
          local_c0 = *(undefined4 *)(puVar3[1] + 4);
          local_2c0 = *(undefined4 *)(puVar3[1] + 0x1c);
          local_b0 = (float)dVar11;
          local_a4 = (float)dVar11;
          local_bc = 2;
          local_b8 = 0;
          local_b4 = 0xffffffff;
          local_ac = 0;
          local_a8 = 0;
          local_a0 = 8;
          local_9c = 1;
          local_98 = 0;
          local_94 = 0xffffffff;
          local_90 = 0;
          local_8c = 0;
          local_88 = 0;
          local_84 = 0xffffffff;
          local_80 = 0xffffffff;
          local_7c = 0xffffffff;
          local_78 = 0;
          local_74 = 0;
        }
        else {
          puVar7 = &local_160;
          local_2c0 = *(undefined4 *)(puVar3[1] + 0x1c);
          local_160 = *(undefined4 *)(puVar3[1] + 4);
          local_150 = (float)dVar11;
          local_144 = (float)dVar11;
          local_15c = 2;
          local_158 = 0;
          lVar8 = (ulonglong)*puVar3 + 10;
          local_154 = 0xffffffff;
          local_14c = 0;
          local_148 = 0;
          local_140 = 8;
          local_13c = 1;
          local_138 = 0;
          local_134 = 0xffffffff;
          local_130 = 0;
          local_12c = 0;
          local_128 = 0;
          local_124 = 0xffffffff;
          local_120 = 0xffffffff;
          local_11c = 0xffffffff;
          local_118 = 0;
          local_114 = 0;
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
        puVar7 = &local_1b0;
        puVar3[0x3b] = 1;
        lVar8 = -0x7dec4f38;
        local_2c0 = *(undefined4 *)(puVar3[1] + 0x1c);
        local_1b0 = *(undefined4 *)(puVar3[1] + 4);
        local_1a0 = (float)dVar11;
        local_194 = (float)dVar11;
        local_1ac = 2;
        local_1a8 = 0;
        local_1a4 = 0xffffffff;
        local_19c = 0;
        local_198 = 0;
        local_190 = 8;
        local_18c = 1;
        local_188 = 0;
        local_184 = 0xffffffff;
        local_180 = 0;
        local_17c = 0;
        local_178 = 0;
        local_174 = 0xffffffff;
        local_170 = 0xffffffff;
        local_16c = 0xffffffff;
        local_168 = 0;
        local_164 = 0;
      }
    }
    local_2b0 = (float)dVar11;
    local_2bc = 2;
    local_2a4 = (float)dVar11;
    local_2b8 = 0;
    local_2b4 = 0xffffffff;
    local_2ac = 0;
    local_2a0 = 8;
    local_2a8 = 0;
    local_294 = 0xffffffff;
    local_298 = 0;
    local_29c = 1;
    local_290 = 0;
    local_284 = 0xffffffff;
    local_288 = 0;
    local_28c = 0;
    local_27c = 0xffffffff;
    local_280 = 0xffffffff;
    local_278 = 0;
    local_274 = 0;
    func_0x82c84320(puVar3 + 0x1f,puVar7,&local_2c0,lVar8,puVar3[2],puVar3[4]);
    local_270 = puVar3[2];
    local_26c = puVar3[3];
    puVar10 = &local_270;
    lVar8 = 2;
    do {
      uVar9 = *puVar10;
      if (uVar9 != 0) {
        *(undefined4 *)(uVar9 + 0x3c04) = 0xffffffff;
        *(undefined4 *)(uVar9 + 0x3c08) = 0;
        local_2b0 = (float)dVar11;
        *(undefined4 *)(uVar9 + 0x3c9c) = 0xffffffff;
        local_2a4 = (float)dVar11;
        *(undefined4 *)(uVar9 + 0x3ca0) = 0;
        local_2c0 = 0xffffffff;
        local_2bc = 2;
        local_2b8 = 0;
        local_2b4 = 0xffffffff;
        local_2ac = 0;
        local_2a8 = 0;
        local_2a0 = 8;
        local_29c = 1;
        local_298 = 0;
        local_294 = 0xffffffff;
        local_290 = 0;
        local_28c = 0;
        local_288 = 0;
        local_284 = 0xffffffff;
        local_280 = 0xffffffff;
        local_27c = 0xffffffff;
        local_278 = 0;
        local_274 = 0;
        func_0x82b96f48(uVar9);
        FUN_82efcac0(uVar9 + 0x65a0,&local_2c0,0x50);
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

