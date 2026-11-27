// rea decompile_all
// name: FUN_82e47318
// address: 0x82e47318
// body: available
// range: 0x82e47318-0x82e47bf7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 529f524722dbab06ec36f21c643d05da7dbcbef2cc9c2b2c4bd9883fe7aa10e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_pending_writers_probe/seeds.tsv (sha256 559ba5c3030904fb7ac322df8819dddad5ffa6987ae2acfcf49e7efa7b66c325: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e47318(undefined8 param_1,longlong param_2)

{
  int *piVar1;
  int iVar2;
  bool bVar3;
  undefined8 uVar4;
  int iVar6;
  char cVar11;
  int iVar7;
  undefined4 *puVar8;
  int iVar9;
  undefined4 uVar10;
  ulonglong uVar5;
  int *piVar12;
  longlong lVar13;
  uint uVar14;
  undefined4 uVar15;
  undefined8 uVar16;
  double dVar17;
  undefined1 auStack_228 [24];
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  float local_200;
  undefined4 local_1fc;
  undefined4 local_1f8;
  float local_1f4;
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
  int local_1c0 [4];
  float local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  float local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  ulonglong local_170;
  undefined4 local_168;
  char *local_164;
  int local_160 [21];
  int iStack_10c;
  uint local_108;
  undefined4 uStack_104;
  undefined8 local_100;
  undefined8 local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined1 auStack_d8 [24];
  undefined1 auStack_c0 [192];
  
  uVar4 = FUN_82efc8e8();
  iVar2 = (int)param_2;
  iVar6 = (**(code **)(**(int **)(iVar2 + 4) + 0xbc))();
  iVar7 = 0;
  if ((iVar6 < 0) || (9 < iVar6)) {
    piVar12 = (int *)0x0;
  }
  else {
    piVar12 = *(int **)((iVar6 + 0x5f) * 4 + DAT_83574a08);
  }
  lVar13 = param_2 + 0x80;
  cVar11 = func_0x82904660(lVar13);
  if (cVar11 != '\0') {
    local_1c0[0] = 0;
    local_1c0[1] = 0;
    local_1c0[2] = 0;
    local_1c0[3] = 0xffffffff;
    dVar17 = 0.0;
    local_1ac = 0;
    local_1b0 = 0.0;
    local_1a8 = 0;
    local_1a4 = 0.0;
    local_1a0 = 8;
    local_19c = 1;
    local_198 = 0;
    local_194 = 0xffffffff;
    local_190 = 0;
    local_18c = 0;
    local_188 = 0;
    local_184 = 0xffffffff;
    local_180 = 0xffffffff;
    local_17c = 0xffffffff;
    local_178 = 0;
    local_174 = 0;
    iVar7 = func_0x822c1278(*(undefined4 *)(iVar2 + 4),lVar13);
    if ((iVar7 == 0) || (*(short *)(iVar7 + 4) != 3)) {
LAB_82e47478:
      if (*(int *)(iVar2 + 0x84) == 2) {
        iVar7 = *(int *)lVar13;
        if (iVar7 < 0x54dc) {
          if (iVar7 == 0x54db) {
            uVar16 = 0x54f0;
          }
          else if (iVar7 == 0x534b) {
            uVar16 = 0x5360;
          }
          else {
            if (iVar7 != 0x535c) goto LAB_82e474d4;
            uVar16 = 0x5361;
          }
          goto LAB_82e474c8;
        }
        if (iVar7 == 0x54ec) goto LAB_82e474c4;
      }
    }
    else if (*(short *)(iVar7 + 6) == 0x1d) {
      local_1b0 = (float)dVar17;
      local_1a4 = (float)dVar17;
      local_1c0[0] = 0x54f0;
      local_1c0[1] = 2;
      local_1c0[2] = 0;
      local_1c0[3] = 0xffffffff;
      local_198 = 0;
      local_18c = 0;
      local_194 = 0xffffffff;
      local_190 = 0;
      local_188 = 0;
      local_184 = 0xffffffff;
      local_180 = 0xffffffff;
      local_17c = 0xffffffff;
    }
    else {
      if (*(short *)(iVar7 + 6) != 0x1e) goto LAB_82e47478;
LAB_82e474c4:
      uVar16 = 0x54f1;
LAB_82e474c8:
      func_0x82b7fe00(&local_210,local_1c0,uVar16);
    }
LAB_82e474d4:
    uVar14 = (*(int **)(iVar2 + 4))[0xc85];
    if ((0 < (int)uVar14) && (DAT_83576fe4 != 0)) {
      iVar7 = (**(code **)(**(int **)(iVar2 + 4) + 0x180))();
      if ((iVar7 != 0) && ((uVar14 & 1) != 0)) {
        uVar14 = uVar14 ^ 2;
      }
      iVar7 = func_0x82edae60(DAT_83576fe4,0,0x1e,1,uVar14,0);
      if (iVar7 != 0) {
        local_200 = (float)dVar17;
        local_1f4 = (float)dVar17;
        local_210 = 0;
        local_20c = 0;
        local_208 = 0;
        local_204 = 0xffffffff;
        local_1fc = 0;
        local_1f8 = 0;
        local_1f0 = 8;
        local_1ec = 1;
        local_1e8 = 0;
        local_1e4 = 0xffffffff;
        local_1e0 = 0;
        local_1dc = 0;
        local_1d8 = 0;
        local_1d4 = 0xffffffff;
        local_1d0 = 0xffffffff;
        local_1cc = 0xffffffff;
        local_1c8 = 0;
        local_1c4 = 0;
        if (*(char *)(iVar7 + 0x29) == '_') {
          puVar8 = (undefined4 *)func_0x82b9a5b0();
        }
        else {
          puVar8 = (undefined4 *)func_0x8223c4f8(iVar7 + 0x24);
        }
        func_0x82c21c10(auStack_c0,&local_210,*puVar8);
        local_1d4 = 0x2b02;
        local_1f8 = (**(code **)(**(int **)(iVar2 + 4) + 0x180))();
        FUN_82efcac0(local_1c0,&local_210,0x50);
      }
    }
    cVar11 = func_0x82904660(local_1c0);
    if (cVar11 != '\0') {
      lVar13 = func_0x82c8be48(*(undefined4 *)(iVar2 + 4));
      func_0x82dd4200(lVar13 + 4,*(undefined4 *)(iVar2 + 4));
      iVar7 = func_0x82dcf150(lVar13 + 4);
      local_1c0[2] = (int)(iVar7 == 0);
      uVar16 = func_0x82b971e0(*(int *)(iVar2 + 4),*(undefined4 *)(*(int *)(iVar2 + 4) + 0x6ee4),1);
      func_0x82c8be48(*(undefined4 *)(iVar2 + 4));
      func_0x82dcf208(uVar16);
      local_1a8 = (**(code **)(**(int **)(iVar2 + 4) + 0x180))();
    }
    *(undefined4 *)(iVar2 + 100) = 1;
    piVar12 = local_1c0;
    *(undefined4 *)(iVar2 + 0x84) = 0;
    *(undefined4 *)(iVar2 + 0x8c) = 0xffffffff;
    goto LAB_82e47bdc;
  }
  iVar6 = *(int *)(iVar2 + 4);
  FUN_82efcac0(local_160 + 0x14,(ulonglong)*(uint *)(iVar6 + 0x6ee4) + 0x330,0x50);
  local_160[2] = 0;
  local_160[5] = 0;
  local_160[0] = -1;
  local_160[1] = 2;
  dVar17 = 0.0;
  local_160[3] = 0xffffffff;
  local_160[4] = 0;
  local_160[6] = 0;
  local_160[7] = 0;
  local_160[8] = 8;
  local_160[9] = 1;
  local_160[10] = 0;
  local_160[0xb] = 0xffffffff;
  local_160[0xc] = 0;
  local_160[0xd] = 0;
  local_160[0xe] = 0;
  local_160[0xf] = 0xffffffff;
  local_160[0x10] = 0xffffffff;
  local_160[0x11] = 0xffffffff;
  local_160[0x12] = 0;
  local_160[0x13] = 0;
  iVar6 = func_0x82c8be48(iVar6);
  if (iVar6 == 0) {
    iVar9 = 5;
  }
  else {
    iVar9 = *(int *)(iVar6 + 0x70);
  }
  if (*(int *)(iVar2 + 100) == 0) {
    if (iVar9 == 0) {
      func_0x82dd4800(iVar6);
    }
  }
  else {
    iVar9 = *(int *)(iVar2 + 4);
    *(undefined4 *)(iVar2 + 100) = 0;
    if ((*(int *)(iVar9 + 0x321c) == 0) ||
       ((*(int *)(iVar9 + 0x3228) != 0 &&
        (iVar9 = func_0x82e3b548(param_2,*(undefined4 *)(iVar9 + 0x322c)), iVar9 != 0)))) {
      iVar6 = iVar6 + 4;
      func_0x82dd4200(iVar6,*(undefined4 *)(iVar2 + 4));
      uVar10 = func_0x82dcf150(iVar6);
      iVar6 = func_0x82dcf150(iVar6);
      FUN_82efcac0(auStack_228,auStack_d8,0x18);
      func_0x82dcee40(*(undefined4 *)(iVar2 + 4),CONCAT44(local_160[0x14],iStack_10c),
                      CONCAT44(local_108,uStack_104),local_100,local_f8,local_f0,local_e8,local_e0);
      func_0x82dd2868(*(undefined4 *)(iVar2 + 4));
      piVar1 = *(int **)(iVar2 + 4);
      if (iVar6 == 0) {
        local_200 = (float)dVar17;
        local_20c = 2;
        local_1f4 = (float)dVar17;
        local_210 = 0x35;
        local_208 = 0;
        local_204 = 0xffffffff;
        local_1fc = 0;
        local_1f0 = 8;
        local_1ec = 1;
        local_1e8 = 0;
        local_1e4 = 0xffffffff;
        local_1e0 = 0;
        local_1dc = 0;
        local_1d8 = 0;
        local_1d4 = 0xffffffff;
        local_1d0 = 0xffffffff;
        local_1cc = 0xffffffff;
        local_1c8 = 0;
        local_1c4 = 0;
        local_1f8 = (**(code **)(*piVar1 + 0x180))();
        FUN_82efcac0((ulonglong)*(uint *)(iVar2 + 4) + 0x65a0,&local_210,0x50);
        func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
        func_0x82c8a7d0();
        func_0x82c5ce60(*(undefined4 *)(iVar2 + 4));
        if (piVar12 != (int *)0x0) {
          func_0x82e3e3f0(&local_210,piVar12);
          FUN_82efcac0(piVar12 + 0x1968,&local_210,0x50);
          func_0x82c8be58(piVar12);
          func_0x82c8a7d0();
          func_0x82c5ce60(piVar12);
        }
      }
      else {
        uVar14 = piVar1[0xc85];
        iVar9 = func_0x822c1278(piVar1,local_160 + 0x14);
        if (((iVar9 == 0) || (*(short *)(iVar9 + 4) != 3)) || (*(short *)(iVar9 + 8) != 0x10)) {
LAB_82e4789c:
          uVar5 = (ulonglong)(uint)local_160[0x14];
          if (iStack_10c != 2) {
            uVar5 = 0xffffffffffffffff;
          }
          uVar16 = func_0x82dbff70(*(undefined4 *)(iVar2 + 4),iVar6 == 0,uVar5);
          func_0x82b7fe00(auStack_c0,local_160,uVar16);
          if (local_160[0] == -1) {
            uVar14 = (uint)(iVar6 == 0);
            if (local_108 != uVar14) {
              FUN_82efcac0(local_160,local_160 + 0x14,0x50);
              local_160[2] = uVar14;
            }
          }
          else {
            local_160[6] = (**(code **)(**(int **)(iVar2 + 4) + 0x180))();
            func_0x82dcef50(local_160,*(undefined4 *)(iVar2 + 4),0,0);
          }
        }
        else {
          if ((piVar12 == (int *)0x0) ||
             (iVar9 = (**(code **)(*piVar12 + 0x180))(piVar12), iVar9 == 0)) {
            uVar15 = 0;
          }
          else {
            uVar15 = 1;
            uVar14 = uVar14 ^ 2;
          }
          local_168 = 0;
          local_170 = ZEXT48("CH002_00");
          local_164 = "CH000_00";
          if (*(int *)((int)&local_170 + uVar14 * 4) == 0) goto LAB_82e4789c;
          puVar8 = (undefined4 *)func_0x82b9a5b0();
          func_0x82c21c10(auStack_c0,local_160,*puVar8);
          local_160[0xf] = 0x155;
          local_160[6] = uVar15;
        }
        uVar5 = func_0x82b9c8a8(*(undefined4 *)(iVar2 + 4),local_160 + 0x14);
        if ((uVar5 & 0xffffffff) != 0) {
          func_0x82c5ffc0(0x47efffffe0000000,*(undefined4 *)(iVar2 + 4),uVar5,1);
        }
      }
      func_0x82b7fe00(auStack_c0,lVar13,0xffffffffffffffff);
      if (((DAT_83574a68 == 0) || (iVar6 = *(int *)(*(int *)(iVar2 + 4) + 0x664), iVar6 < 0)) ||
         (1 < iVar6)) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)((iVar6 + 1) * 4 + DAT_83574a68);
      }
      iVar9 = func_0x822c1278(*(undefined4 *)(iVar2 + 4),local_160);
      if ((iVar9 == 0) || ((*(short *)(iVar9 + 2) != 6 && (*(short *)(iVar9 + 2) != 7)))) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if ((uint)LZCOUNT(uVar10) >> 5 == 0) {
        if (iVar6 != 0) {
          *(undefined4 *)(iVar6 + 0x3b70) = 1;
          if (DAT_83574a68 == 0) {
            iVar6 = 0;
          }
          else {
            iVar6 = (**(code **)(**(int **)(iVar2 + 4) + 0xbc))();
            if ((iVar6 < 0) || (1 < iVar6)) {
              iVar6 = 0;
            }
            else {
              iVar6 = *(int *)((iVar6 + 1) * 4 + DAT_83574a68);
            }
            if (DAT_83574a68 != 0) {
              iVar7 = *(int *)(DAT_83574a68 + 0x40);
            }
          }
          uVar14 = (uint)*(float *)(iVar6 + 0xd38);
          local_170 = (ulonglong)(int)uVar14;
          func_0x82bafa60((double)*(float *)(((((int)uVar14 >> 1) +
                                              (uint)((int)uVar14 < 0 && (uVar14 & 1) != 0)) * 0x36 +
                                              *(int *)(iVar6 + 0x3bf8) + 0x8f) * 4 + iVar7),iVar6,8)
          ;
        }
      }
      else {
        if (iVar6 != 0) {
          *(undefined4 *)(iVar6 + 0x3b74) = 1;
        }
        if ((piVar12 != (int *)0x0) && (piVar12[0xe65] != 0)) {
          func_0x82b33760();
          func_0x82b3bb20();
        }
      }
      if (DAT_833dfa84 != 0) {
        func_0x827d26f8(DAT_833dfa84,0x10e6704,3);
      }
      if ((bVar3) && (func_0x828d5820(*(undefined4 *)(iVar2 + 4),0x1d), piVar12 != (int *)0x0)) {
        func_0x828d5820(piVar12,0x1d);
      }
    }
    func_0x82c5ce60(*(undefined4 *)(iVar2 + 4));
  }
  piVar12 = local_160;
LAB_82e47bdc:
  FUN_82efcac0(uVar4,piVar12,0x50);
  return uVar4;
}

