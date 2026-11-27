// rea decompile_all
// name: FUN_82c65310
// address: 0x82c65310
// body: available
// range: 0x82c65310-0x82c658a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 942ebbcf1a5ab41cce315fcd996b5bcbeda9ec1023765540973b41b3d9443aab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_combat_probe/seeds.tsv (sha256 d64b20a8f839b4a45300b542d90bb1517f299274d98f0109a5977f2de52923b9: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c65310(undefined8 param_1,undefined8 param_2,ulonglong param_3)

{
  uint uVar1;
  int *piVar4;
  undefined8 uVar2;
  undefined4 *puVar5;
  char cVar9;
  byte bVar10;
  int iVar6;
  int iVar7;
  ulonglong uVar3;
  int iVar8;
  undefined4 *puVar11;
  int iVar12;
  longlong lVar13;
  double dVar14;
  double dVar15;
  undefined4 local_1e0 [4];
  undefined4 local_1d0;
  int local_1cc;
  undefined4 local_1c8;
  undefined1 local_1c4;
  undefined1 uStack_1c3;
  byte bStack_1c2;
  byte bStack_1c1;
  undefined2 local_1c0;
  undefined2 local_1be;
  undefined4 local_1bc;
  uint local_1b8;
  undefined2 local_1b4;
  undefined2 local_1b2;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  ulonglong local_1a0;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined2 local_184;
  undefined2 uStack_182;
  undefined4 local_180;
  int local_178;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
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
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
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
  
  piVar4 = (int *)FUN_82efc8ec();
  local_160 = 0;
  local_15c = 0;
  dVar15 = 0.0;
  local_150 = 0;
  local_144 = 0;
  local_100 = 0;
  local_158 = 0;
  local_f4 = 0;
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
  local_110 = 0;
  local_10c = 0;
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
  local_1e0[0] = 0;
  if ((param_3 & 0xffffffff) != 0) {
    *(int *)param_3 = piVar4[0xe65];
  }
  uVar2 = (**(code **)(*piVar4 + 0x1b4))(piVar4,&local_160,&local_110,local_1e0,param_2,param_3);
  if ((int)uVar2 == 2) {
    puVar5 = (undefined4 *)func_0x82b9c870(param_2,&local_110);
    iVar8 = (int)param_2;
    *(undefined4 *)(iVar8 + 0x328c) = local_1e0[0];
    dVar14 = dVar15;
    if (puVar5 != (undefined4 *)0x0) {
      local_1a0 = (ulonglong)*(byte *)(puVar5 + 6);
      dVar14 = (double)local_1a0;
    }
    *(float *)(iVar8 + 0x3290) = (float)dVar14;
    *(undefined4 *)(iVar8 + 0xfec) = local_1e0[0];
    iVar12 = DAT_835329a0;
    if (DAT_835329a0 != 0) {
      puVar11 = &local_1c8;
      local_1c8 = 0;
      lVar13 = 8;
      do {
        puVar11 = puVar11 + 1;
        *puVar11 = 0;
        lVar13 = lVar13 + -1;
      } while (lVar13 != 0);
      local_1cc = piVar4[0x199];
      local_1d0 = 0x17;
      uVar1 = local_1b8;
      if (puVar5 != (undefined4 *)0x0) {
        local_1c4 = 0xff;
        uStack_1c3 = 0xff;
        bStack_1c1 = 0;
        local_1c0 = 0xffff;
        local_1b8 = local_1b8 & 0x78000 | 0x280;
        local_1be = 0xffff;
        local_1bc = 0xffffffff;
        local_1b4 = 0;
        local_1b2 = 0;
        local_1b0 = 0;
        local_1ac = 0;
        local_1a8 = 0;
        local_1c8 = *puVar5;
        bStack_1c2 = *(byte *)(puVar5 + 9) & 0x1f;
        cVar9 = func_0x82d53d60(iVar12,puVar5[6] & 0x1f);
        bStack_1c1 = cVar9 << 4 | bStack_1c1 & 0xf;
        bVar10 = func_0x82d53dc0(iVar12,puVar5[6] & 0x1f);
        bStack_1c1 = bVar10 & 0xf | bStack_1c1 & 0xf0;
        uVar1 = local_1b8 | 0x4000000;
        if ((puVar5[8] & 2) == 0) {
          uVar1 = local_1b8 & 0xfbffffff;
        }
      }
      local_1b8 = uVar1;
      func_0x82d53c70(iVar12,&local_1d0);
    }
    iVar6 = func_0x82efa278(*(undefined4 *)(iVar8 + 0x3040));
    iVar12 = DAT_8344ac98;
    if (DAT_8344ac98 != 0) {
      iVar7 = func_0x82efa258(*(undefined4 *)(iVar8 + 0x3040));
      if (iVar7 == 0) {
        if (iVar6 != 0) {
          func_0x82b953d8(iVar12,piVar4[0x199],1);
          iVar7 = func_0x822c2840(piVar4);
          if ((iVar7 != 0) && ((*(short *)(iVar7 + 2) == 6 || (*(short *)(iVar7 + 2) == 7)))) {
            lVar13 = func_0x82c8be58(piVar4);
            iVar7 = func_0x82b994e8(piVar4,lVar13 + 0x154);
            func_0x82b94108(iVar12,piVar4[0x199]);
            func_0x82c5def8(iVar12,piVar4[0x199]);
            func_0x82c5dfb0(iVar12,piVar4[0x199]);
            iVar12 = DAT_835329a0;
            if (DAT_835329a0 != 0) {
              puVar11 = &local_188;
              local_188 = 0;
              lVar13 = 8;
              do {
                puVar11 = puVar11 + 1;
                *puVar11 = 0;
                lVar13 = lVar13 + -1;
              } while (lVar13 != 0);
              local_18c = *(undefined4 *)(iVar8 + 0x664);
              local_190 = 0xf;
              if ((iVar7 != 0) && (*(undefined4 **)(iVar7 + 0x14) != (undefined4 *)0x0)) {
                local_188 = **(undefined4 **)(iVar7 + 0x14);
              }
              uStack_182 = 0;
              local_180 = 0;
              local_178 = 0;
              local_170 = 0;
              local_16c = 0;
              local_168 = 0;
              if ((iVar7 != 0) && (*(int *)(iVar7 + 0x14) != 0)) {
                local_178 = (*(uint *)(*(int *)(iVar7 + 0x14) + 0x1c) & 0x100) << 0x17;
              }
              local_184 = 0;
              func_0x82d53c70(iVar12,&local_190);
            }
          }
        }
      }
      else {
        func_0x82b952c0(iVar12,piVar4[0x199],1);
      }
      iVar12 = *(int *)(iVar8 + 0x2ee4);
      if ((iVar12 < 0) || (9 < iVar12)) {
        iVar12 = 0;
      }
      else {
        iVar12 = *(int *)((iVar12 + 0x5f) * 4 + DAT_83574a08);
      }
      if (*(int *)(iVar12 + 0x39f4) != 0) {
        func_0x82df8598(*(int *)(iVar12 + 0x39f4),0,0,3,0);
      }
    }
    if (iVar6 != 0) {
      uVar2 = func_0x82c8be58(piVar4);
      func_0x82c888c0(uVar2,1);
    }
    func_0x82baa568(piVar4,10,0);
    func_0x82baa568(param_2,10,0);
    func_0x8223ce30(piVar4[0x1bb9]);
    func_0x8223ce30(*(undefined4 *)(iVar8 + 0x6ee4));
    local_b0 = (float)dVar15;
    local_a4 = (float)dVar15;
    local_c0 = 0;
    local_bc = 0;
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
    func_0x82c64728(piVar4,1,&local_c0);
    func_0x82ba8618(dVar15,piVar4,&local_160);
    func_0x82c5cd28(piVar4,&local_160);
    uVar3 = func_0x82b9c8a8(piVar4,&local_160);
    if ((uVar3 & 0xffffffff) != 0) {
      func_0x82c5ffc0(0x47efffffe0000000,piVar4,uVar3,3);
    }
    if ((puVar5 != (undefined4 *)0x0) && ((puVar5[0x1e] & 0xff000) == 0x2000)) {
      iVar8 = func_0x82edbf90(DAT_83576fd0,0x227);
      local_1a0 = (ulonglong)iVar8;
      func_0x82c5ffc0((double)(longlong)local_1a0,piVar4,0,3);
    }
    if (DAT_833dfa84 != 0) {
      func_0x827d26f8(DAT_833dfa84,0x10e6704,3);
    }
    uVar2 = 2;
  }
  return uVar2;
}

