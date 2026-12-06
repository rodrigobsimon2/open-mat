// rea decompile_all
// name: FUN_82c2d700
// address: 0x82c2d700
// body: available
// range: 0x82c2d700-0x82c2d7ff inclusive
// range: 0x82c2dbf8-0x82c2f55f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4dd6dda071b0b95934a261b5d485244fe036fdbddbd0eee46665ede16b709ded
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/chain_window_probe/seeds.tsv (sha256 23c0d19ef607f79f4e00f7ce3109c1c9062c32dac0ff4a2f87b8181e1f04c7f7: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82c2dd80) */

void FUN_82c2d700(undefined8 param_1,ulonglong param_2)

{
  float fVar1;
  uint uVar2;
  float fVar3;
  int *piVar6;
  int iVar7;
  char cVar13;
  undefined8 uVar4;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined8 uVar5;
  byte *pbVar14;
  ulonglong uVar15;
  int *piVar16;
  undefined8 *puVar17;
  uint uVar18;
  byte bVar19;
  longlong lVar20;
  int *piVar21;
  ulonglong uVar22;
  double dVar23;
  double dVar24;
  undefined1 auStack_2a8 [28];
  int local_28c;
  undefined4 local_27c;
  undefined8 local_270;
  ulonglong local_260 [2];
  undefined4 local_250;
  undefined4 local_24c;
  undefined4 local_248;
  undefined4 local_244;
  undefined4 local_240;
  undefined4 local_23c;
  int local_238;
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
  int local_200 [8];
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
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  float local_180;
  undefined4 local_17c;
  undefined4 local_178;
  float local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined1 auStack_140 [4];
  undefined4 local_13c;
  undefined4 local_138;
  undefined1 auStack_b0 [24];
  undefined4 local_98;
  
  piVar6 = (int *)FUN_82efc8f4();
  if (piVar6[0x34] == 0) goto switchD_82c2d7fc_caseD_6;
  piVar21 = *(int **)(piVar6[8] + 0x130);
  iVar7 = (**(code **)(*piVar6 + 0x90))();
  if (iVar7 != 0) goto switchD_82c2d7fc_caseD_6;
  uVar18 = piVar6[0x131];
  uVar15 = (ulonglong)uVar18;
  pbVar14 = (byte *)param_2;
  bVar19 = *pbVar14;
  if ((int)uVar18 < 0x10) {
    if (*(int *)((int)((uVar15 + 0x176d & 0xffffffff) << 2) + (int)piVar21) != 0) {
      if (bVar19 < 0xa1) {
        if (bVar19 == 0xa0) {
LAB_82c2d7b4:
          bVar19 = 0x49;
        }
        else if (bVar19 < 0x5e) {
          if ((bVar19 == 0x5d) || ((bVar19 != 0 && (bVar19 < 5)))) goto LAB_82c2d7b4;
        }
        else if (bVar19 == 0x62) goto LAB_82c2d7b4;
      }
      else if ((bVar19 == 0xd8) || (bVar19 == 0xdf)) goto LAB_82c2d7b4;
    }
    if ((((int)uVar18 < 0x10) &&
        (*(int *)((int)((uVar15 + 0x176d & 0xffffffff) << 2) + (int)piVar21) != 0)) &&
       (bVar19 == 0x20)) goto switchD_82c2d7fc_caseD_6;
  }
  switch(bVar19) {
  case 1:
    if (piVar6[0x5b8] != 0) {
      func_0x82c8d7a0(auStack_140,piVar21,uVar15,1);
      cVar13 = func_0x82904660(auStack_140);
      if (cVar13 != '\0') {
        iVar7 = (**(code **)(*piVar21 + 0x17c))(piVar21);
        if (iVar7 != 0) {
          piVar6[0x15b] = 1;
        }
        func_0x82ba8618(0,piVar21,auStack_140);
        piVar6[0x22] = 1;
        piVar6[0x154] = 0;
        return;
      }
      local_270 = (ulonglong)*(int *)(pbVar14 + 8);
      fVar1 = 0.0;
      if (0.0 < (float)(longlong)local_270) {
        fVar1 = (float)(longlong)local_270;
      }
      fVar3 = (float)piVar6[0x75] + (float)piVar6[0x74];
      if ((float)piVar6[0x75] + (float)piVar6[0x74] < 0.0) {
        fVar3 = 0.0;
      }
      if (((float)piVar6[0x73] <= fVar3) || (1.0 <= fVar3 / (float)piVar6[0x73])) {
        piVar6[0x72] = (int)fVar1;
      }
      else {
        piVar6[0x86] = 1;
      }
      iVar7 = piVar6[0xac];
      uVar5 = func_0x82235e00(piVar6[9],*(undefined4 *)(pbVar14 + 4));
      local_28c = piVar6[0xa7];
      local_27c = 0;
      FUN_82efcac0(auStack_2a8,piVar6 + 0x102,0x18);
      func_0x82c26ac8(uVar5,piVar6,*(undefined8 *)(piVar6 + 0xf4),*(undefined8 *)(piVar6 + 0xf6),
                      *(undefined8 *)(piVar6 + 0xf8),*(undefined8 *)(piVar6 + 0xfa),
                      *(undefined8 *)(piVar6 + 0xfc),*(undefined8 *)(piVar6 + 0xfe),
                      *(undefined8 *)(piVar6 + 0x100));
      piVar6[0xac] = iVar7 + 1;
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 2:
  case 0xdf:
    uVar5 = func_0x82b98d40(piVar21,10);
    iVar7 = func_0x822c1278(piVar21,uVar5);
    if ((iVar7 != 0) && (*(short *)(iVar7 + 8) == 0x1fe)) {
      local_250 = 0;
      local_24c = 0;
      local_248 = 0;
      local_244 = 0xffffffff;
      local_23c = 0;
      dVar23 = 0.0;
      local_238 = 0;
      local_240 = 0;
      local_230 = 8;
      local_234 = 0;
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
      iVar7 = func_0x82b9a478(piVar21,0);
      iVar10 = (**(code **)(*piVar21 + 0xbc))(piVar21);
      if ((iVar10 < 0) || (9 < iVar10)) {
        piVar16 = (int *)0x0;
      }
      else {
        piVar16 = *(int **)((iVar10 + 0x5f) * 4 + DAT_83574a08);
      }
      if (iVar7 != 0) {
        piVar21 = piVar16;
      }
      local_180 = (float)dVar23;
      local_190 = 0;
      local_174 = (float)dVar23;
      local_18c = 0;
      local_188 = 0;
      local_184 = 0xffffffff;
      local_17c = 0;
      local_178 = 0;
      local_170 = 8;
      local_16c = 1;
      local_168 = 0;
      local_164 = 0xffffffff;
      local_160 = 0;
      local_15c = 0;
      local_158 = 0;
      local_154 = 0xffffffff;
      local_150 = 0xffffffff;
      local_14c = 0xffffffff;
      local_148 = 0;
      local_144 = 0;
      func_0x82c64728(piVar21,1,&local_190);
      lVar20 = 0;
      do {
        func_0x82d81568(piVar21,lVar20,1,0xffffffffffffffff);
        lVar20 = lVar20 + 1;
      } while ((int)lVar20 < 5);
      func_0x82c642a8(piVar21,&local_250,0);
      cVar13 = func_0x82904660(&local_250);
      if (cVar13 == '\0') goto switchD_82c2d7fc_caseD_6;
      if (local_238 == 0) {
        iVar7 = (**(code **)(*piVar21 + 0x17c))(piVar21);
        if (iVar7 != 0) {
LAB_82c2dfc4:
          piVar6[0x15b] = 1;
        }
      }
      else {
        iVar7 = (**(code **)(*piVar21 + 0x17c))(piVar21);
        if (iVar7 == 0) goto LAB_82c2dfc4;
      }
      func_0x82ba8618(dVar23,piVar21,&local_250);
    }
    piVar6[0x22] = 1;
    piVar6[0x154] = 0;
    break;
  case 3:
  case 4:
  case 5:
  case 0x49:
  case 0xd8:
    piVar6[0x22] = 1;
    piVar6[0x154] = 0;
    break;
  default:
    goto switchD_82c2d7fc_caseD_6;
  case 0x11:
    if (piVar21[0xbb6] == 0) {
      piVar6[0x154] = 0;
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x12:
    local_270 = (ulonglong)*(int *)(pbVar14 + 4);
    piVar6[0x5ba] = (int)(float)(longlong)local_270;
    func_0x82c28058(piVar6,param_2);
    break;
  case 0x20:
    if ((piVar21[0xbb6] == 0) &&
       (iVar7 = func_0x82c26518(piVar6,*(undefined4 *)(pbVar14 + 4)), 0 < iVar7)) {
      piVar21[0xc8e] = 1;
    }
    iVar7 = DAT_833dfa84;
    if (DAT_833dfa84 != 0) {
      uVar5 = func_0x82b98d40(piVar21,10);
      FUN_82efcac0(auStack_140,uVar5,0x50);
      iVar10 = func_0x82b9c870(piVar21,auStack_140);
      if ((((iVar10 != 0) && (DAT_8357776c != 0)) && (-1 < piVar21[0x199])) &&
         ((piVar21[0x199] < 2 &&
          (local_270 = func_0x82ccfe38(), 0x4000000 < (local_270 & 0xc000000))))) {
        if ((piVar21[0xb23] == 0) || (piVar21[0x3f2] != 0)) {
          uVar15 = 0xffffffffdeb1eed8;
        }
        else {
          local_260[0] = 0xc5afd6d43f195f3f;
          uVar15 = (ulonglong)*(uint *)((int)local_260 + piVar21[0x199] * 4);
        }
        func_0x827d2898(iVar7,0xffffffffdeb1eed8,uVar15);
        local_260[0] = 0xf00000010;
        iVar10 = func_0x82ccf2a0((int)&local_270 + 4);
        if (iVar10 == 0) {
          func_0x827d26f8(iVar7,0x1cd60747,*(undefined4 *)((int)local_260 + piVar21[0x199] * 4));
          return;
        }
        if (iVar10 == 2) {
          func_0x827d26f8(iVar7,0xffffffffd3b465f3,
                          *(undefined4 *)((int)local_260 + piVar21[0x199] * 4));
          return;
        }
      }
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x22:
    if ((piVar21[0xbb6] == 0) && (piVar6[0x2ef] == 0)) {
      piVar21[0xc6e] = 0x3f800000;
      piVar21[0xc6f] = -0x40800000;
      piVar21[0xc72] = 0;
      piVar21[0xc74] = -1;
      uVar5 = (**(code **)(*piVar21 + 0x17c))(piVar21);
      uVar5 = func_0x82d510c8(*(undefined4 *)(pbVar14 + 8),uVar5);
      uVar4 = (**(code **)(*piVar21 + 0x17c))(piVar21);
      uVar4 = func_0x82d51100(*(undefined4 *)(pbVar14 + 0xc),uVar4);
      func_0x82d511d8(piVar21[0x1c8a]);
      func_0x82d51648(piVar21[0x1c8a],*(undefined4 *)(pbVar14 + 4),uVar5,uVar4);
      if (*(int *)(pbVar14 + 4) == 0) {
        func_0x82cfab98(*(undefined4 *)(piVar21[0x1c8a] + 0x88),0xffffffffffffffff,
                        0xffffffffffffffff,0x10,0xffffffff82c1d438);
        iVar7 = (**(code **)(*piVar21 + 0x128))(piVar21);
        if (iVar7 != 0) {
          uVar4 = (**(code **)(*piVar21 + 0x128))(piVar21);
          func_0x82d63680(uVar4,0xffffffffffffffff,0xffffffffffffffff,0x10);
        }
        piVar21[0xc70] = 0;
        if (((int)uVar5 != 0) && ((int)uVar5 == 3)) {
          piVar21[0xc6d] = 2;
          return;
        }
        piVar21[0xc6d] = 1;
        return;
      }
      if (*(int *)(pbVar14 + 4) == 1) {
        uVar5 = func_0x82b98d40(piVar21,10);
        FUN_82efcac0(auStack_140,uVar5,0x50);
        iVar7 = func_0x822c1278(piVar21,auStack_140);
        if ((iVar7 != 0) && ((*(short *)(iVar7 + 10) == 0x25f || (*(short *)(iVar7 + 10) == 0x26b)))
           ) {
          piVar21[0xc6f] = DAT_8333a534;
          func_0x82cfab98(*(undefined4 *)(piVar21[0x1c8a] + 0x88),0xffffffffffffffff,
                          0xffffffffffffffff,0x40,0xffffffff82c1d438);
          iVar7 = (**(code **)(*piVar21 + 0x128))(piVar21);
          if (iVar7 != 0) {
            uVar5 = (**(code **)(*piVar21 + 0x128))(piVar21);
            func_0x82d63680(uVar5,0xffffffffffffffff,0xffffffffffffffff,0x40);
          }
          piVar21[0xc70] = 0;
          piVar21[0xc6d] = 1;
          return;
        }
      }
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x23:
    if (piVar21[0xbb6] == 0) {
      func_0x82c5f040(piVar21);
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x26:
    iVar7 = *(int *)(pbVar14 + 4);
    piVar21[0xf3e] = 0;
    piVar21[0xf3f] = iVar7;
    iVar10 = func_0x82c1dcc8(iVar7);
    piVar21[0xf43] = iVar7;
    piVar21[0xf40] = iVar10;
    iVar8 = func_0x82c1e6d8(iVar7);
    if (iVar8 != 0) {
      piVar21[0xf41] = 1;
      iVar9 = func_0x82c1e668(iVar7);
      if (iVar9 != 0) {
        piVar21[0xf44] = iVar7;
        piVar21[0xf42] = 1;
        func_0x82dbebf0(piVar21[0x154a],0xe);
      }
    }
    piVar21[0xb44] = iVar10;
    if (iVar8 != 0) {
      func_0x82c603a0(piVar21);
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x27:
    piVar21[0xf41] = 0;
    piVar21[0xf43] = -1;
    piVar21[0xf45] = 1;
    break;
  case 0x34:
    FUN_82c1f6a8(piVar6,param_2);
    break;
  case 0x50:
    iVar7 = piVar21[0x2ed];
    if (iVar7 != 0) {
      uVar5 = (**(code **)(*piVar21 + 0x17c))(piVar21);
      func_0x82be7098(iVar7,*(undefined4 *)(pbVar14 + 4),*(undefined4 *)(pbVar14 + 8),uVar5);
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x51:
    iVar7 = piVar21[0x2ed];
    if (iVar7 != 0) {
      uVar5 = (**(code **)(*piVar21 + 0x17c))(piVar21);
      func_0x82be6e90(iVar7,*(undefined4 *)(pbVar14 + 4),*(undefined4 *)(pbVar14 + 8),uVar5);
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x53:
    if (piVar6[0x13] != 0) goto LAB_82c2f1f4;
LAB_82c2f244:
    if (((piVar21 != (int *)0x0) && (piVar21[0x1bcc] != 0)) &&
       (iVar7 = func_0x82e306b8(piVar21[0x1bcc],1), iVar7 == 0)) {
      piVar6[0x428] = *(int *)(pbVar14 + 4);
      piVar6[0x429] = *(int *)(pbVar14 + 8);
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x54:
    if (piVar6[0x13] != 0) goto LAB_82c2f244;
LAB_82c2f1f4:
    if (((piVar21 != (int *)0x0) && (piVar21[0x1bcc] != 0)) &&
       (iVar7 = func_0x82e306b8(piVar21[0x1bcc],0), iVar7 == 0)) {
      piVar6[0x42c] = *(int *)(pbVar14 + 4);
      piVar6[0x42d] = *(int *)(pbVar14 + 8);
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x55:
    piVar6[0x33c] = *(int *)(pbVar14 + 4);
    break;
  case 0x56:
    piVar6[0x2ec] = (int)(float)(longlong)*(int *)(pbVar14 + 4);
    break;
  case 0x57:
    if (piVar21[0xbb6] == 0) {
      func_0x82c20838(piVar6,*(undefined4 *)(pbVar14 + 4),*(undefined4 *)(pbVar14 + 8));
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x58:
    if (piVar21[0xbb6] == 0) {
      piVar6 = piVar6 + 0x1bd;
      lVar20 = 0x57;
      do {
        piVar6 = piVar6 + 1;
        *piVar6 = 0;
        lVar20 = lVar20 + -1;
      } while (lVar20 != 0);
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x5b:
    func_0x82c25c10(piVar6,param_2);
    break;
  case 0x5c:
  case 0x5e:
  case 0x5f:
  case 0x67:
  case 0x68:
  case 0x6d:
  case 0x6e:
  case 0x71:
  case 0x72:
  case 0x96:
  case 0x97:
  case 0x9a:
  case 0x9b:
  case 0xca:
  case 0xcb:
  case 0xdd:
    func_0x82c28058(piVar6,param_2);
    break;
  case 0x5d:
    func_0x82c63f60(auStack_b0,piVar21,param_2);
    cVar13 = func_0x82904660(auStack_b0);
    if (cVar13 != '\0') {
      puVar17 = &local_270;
      local_270 = local_270 & 0xffffffffffffff;
      lVar20 = 9;
      do {
        puVar17 = (undefined8 *)((int)puVar17 + 1);
        *(undefined1 *)puVar17 = 0;
        lVar20 = lVar20 + -1;
      } while (lVar20 != 0);
      func_0x82b97ad0((ulonglong)(uint)piVar21[0x1bb9] + 0x294,&local_270);
      if ((local_270._0_1_ == 'H') || (local_270._0_1_ == 'G')) {
        piVar21[0xc6c] = 1;
      }
      if (piVar21[0x1b0e] != 0) {
        local_1e0 = 0;
        local_1dc = 0;
        local_1d8 = 0;
        local_1d4 = 0xffffffff;
        local_1cc = 0;
        local_1c8 = 0;
        local_1d0 = 0;
        local_1c0 = 8;
        local_1c4 = 0;
        local_1bc = 1;
        local_1b8 = 0;
        local_1b4 = 0xffffffff;
        local_1b0 = 0;
        local_1ac = 0;
        local_1a8 = 0;
        local_1a4 = 0xffffffff;
        local_1a0 = 0xffffffff;
        local_19c = 0xffffffff;
        local_198 = 0;
        local_194 = 0;
        func_0x82c64728(piVar21,2,&local_1e0);
        func_0x82754e60(piVar21[0x2fd],1,piVar21[0x165]);
      }
      func_0x82dbebf0(piVar21[0x154a],0);
      *(undefined4 *)(piVar21[0x1bb9] + 0x21c) = 1;
      func_0x8223d580(piVar21[0x1bb9],piVar6);
      local_98 = (**(code **)(*piVar21 + 0x17c))(piVar21);
      FUN_82efcac0(piVar21 + 0x1968,auStack_b0,0x50);
    }
    piVar6[0x22] = 1;
    piVar6[0x154] = 0;
    break;
  case 99:
  case 100:
  case 0x65:
  case 0x66:
  case 0x81:
  case 0x83:
  case 0xa1:
  case 0xa3:
  case 0xce:
  case 0xcf:
    func_0x82c213e0(piVar6,param_2);
    break;
  case 0x6b:
    iVar7 = *(int *)(pbVar14 + 4) + -1;
    if (iVar7 < 1) {
      if (iVar7 == -1) {
        piVar6[0x300] = 2;
        return;
      }
      if (-1 < iVar7) {
        piVar6[*(int *)(pbVar14 + 4) + 0x2ff] = 2;
        return;
      }
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x6c:
    iVar7 = *(int *)(pbVar14 + 4) + -1;
    if (iVar7 < 1) {
      if (iVar7 == -1) {
        piVar6[0x300] = 1;
        return;
      }
      if (-1 < iVar7) {
        piVar6[*(int *)(pbVar14 + 4) + 0x2ff] = 1;
        return;
      }
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x6f:
    lVar20 = 0;
    dVar23 = 0.20000000298023224;
    dVar24 = 0.0;
    do {
      iVar7 = func_0x82b7b3a8(DAT_83574a08,lVar20);
      if (iVar7 != 0) {
        uVar11 = *(undefined4 *)(pbVar14 + 4);
        *(undefined4 *)(iVar7 + 0x984) = 1;
        *(undefined4 *)(iVar7 + 0x97c) = 1;
        *(undefined4 *)(iVar7 + 0x374) = 0;
        *(undefined4 *)(iVar7 + 0x980) = uVar11;
        if (0 < *(int *)(pbVar14 + 8)) {
          *(float *)(iVar7 + 0x370) = (float)dVar24;
          *(undefined4 *)(iVar7 + 0x374) = 1;
          uVar11 = *(undefined4 *)(pbVar14 + 8);
          *(short *)(iVar7 + 0x930) = (short)uVar11;
          local_270 = (ulonglong)(short)uVar11;
          local_260[0] = (ulonglong)(int)((double)(longlong)local_270 * dVar23);
          *(short *)(iVar7 + 0x932) = (short)(int)((double)(longlong)local_270 * dVar23);
          if (0xc < (short)*(undefined4 *)(iVar7 + 0x930)) {
            *(undefined2 *)(iVar7 + 0x932) = 0xc;
          }
        }
      }
      lVar20 = lVar20 + 1;
    } while ((int)lVar20 < 2);
    break;
  case 0x73:
  case 0x75:
    FUN_82c1f8a0(piVar6,param_2);
    break;
  case 0x74:
  case 0x76:
    FUN_82c1f7f0(piVar6,param_2);
    break;
  case 0x7e:
    func_0x82c1dda8(param_2,piVar21);
    break;
  case 0x82:
  case 0x84:
  case 0xa2:
  case 0xa4:
  case 0xd0:
  case 0xd1:
    func_0x82c21888(piVar6,param_2);
    break;
  case 0x85:
    if (piVar21[0xbb6] == 0) {
      func_0x82c20ab8(piVar6,*(undefined4 *)(pbVar14 + 4),*(undefined4 *)(pbVar14 + 8));
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x8a:
    func_0x822426e0(piVar6,param_2);
    break;
  case 0x8b:
    if (piVar21[0xbb6] == 0) {
      piVar6 = piVar6 + 0x26b;
      lVar20 = 0x57;
      do {
        piVar6[-0x56] = 0;
        piVar6 = piVar6 + 1;
        *piVar6 = 0;
        lVar20 = lVar20 + -1;
      } while (lVar20 != 0);
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x8d:
  case 0xe7:
    if ((DAT_8333a2c8 == 0) && ((param_2 & 0xffffffff) == (ulonglong)(uint)piVar6[0x338])) {
      piVar6[0x165] = 1;
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0x9e:
    piVar6[0x305] = 2;
    break;
  case 0x9f:
    piVar6[0x305] = 1;
    break;
  case 0xab:
    piVar21[0x1a17] = 1;
    fVar1 = 0.0;
    uVar18 = *(int *)(pbVar14 + 4) - 1;
    fVar3 = (float)(longlong)(100 - *(int *)(pbVar14 + 8)) * 0.01;
    if ((0.0 <= fVar3) && (fVar1 = fVar3, 1.0 < fVar3)) {
      fVar1 = 1.0;
    }
    if (uVar18 == 0xffffffff) {
      piVar21[0x1a19] = (int)fVar1;
      piVar21[0x1a1a] = piVar21[0x1a19];
    }
    else if ((-1 < (int)uVar18) && ((int)uVar18 < 2)) {
      piVar21[*(int *)(pbVar14 + 4) + 0x1a18] = (int)fVar1;
    }
    if (fVar1 <= 0.0) {
      if ((int)uVar18 < 0) {
        piVar21[0x1a18] = piVar21[0x1a18] | 3;
        return;
      }
      piVar21[0x1a18] = 1 << (uVar18 & 0x3f) | piVar21[0x1a18];
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0xac:
    piVar6[0x2f9] = *(int *)(pbVar14 + 4);
    break;
  case 0xb4:
    piVar6[0x308] = *(int *)(pbVar14 + 4);
    break;
  case 0xb5:
    piVar6[0x308] = 0;
    goto switchD_82c2d7fc_caseD_6;
  case 0xb9:
    iVar7 = (**(code **)(*piVar21 + 0x180))(piVar21);
    if (iVar7 != 0) {
LAB_82c2f3cc:
      piVar6[0x2f7] = 1;
      return;
    }
    goto LAB_82c2f398;
  case 0xba:
    iVar7 = (**(code **)(*piVar21 + 0x180))(piVar21);
    if (iVar7 == 0) goto LAB_82c2f3cc;
LAB_82c2f398:
    piVar6[0x2f7] = 0;
    break;
  case 0xbb:
    piVar21[0xc9a] = 0;
    break;
  case 0xbd:
    (**(code **)(*piVar21 + 0x16c))(piVar21,piVar6,param_2);
    break;
  case 0xbe:
    (**(code **)(*piVar21 + 0x170))(piVar21,piVar6,param_2);
    break;
  case 0xbf:
    piVar6[0x2ea] = (int)(float)(longlong)*(int *)(pbVar14 + 4);
    break;
  case 0xc0:
    func_0x82c21948(piVar6,param_2);
    break;
  case 0xc3:
    iVar7 = *(int *)(pbVar14 + 4);
    uVar18 = *(uint *)(pbVar14 + 0xc);
    iVar10 = func_0x82b7b2f8(DAT_83574a08);
    if (*(int *)(iVar10 + 0x96c) == iVar7) {
      uVar18 = *(uint *)(iVar10 + 0x970);
    }
    uVar22 = (ulonglong)uVar18;
    uVar15 = func_0x82cd7d68(iVar10,8,iVar7);
    if ((int)uVar18 < 0) {
      if (0 < (int)uVar15) {
        trapWord(6,uVar15,0);
        uVar22 = (ulonglong)*(uint *)(DAT_83574a08 + 0xa0) -
                 (longlong)(int)((ulonglong)*(uint *)(DAT_83574a08 + 0xa0) / (uVar15 & 0xffffffff))
                 * (longlong)(int)uVar15;
      }
      uVar22 = ((uVar22 & 0xffffffff) >> 0x1f) - 1 & uVar22;
    }
    lVar20 = 0;
    dVar23 = 0.20000000298023224;
    dVar24 = 0.0;
    do {
      iVar10 = func_0x82b7b3a8(DAT_83574a08,lVar20);
      *(char *)(iVar10 + 0x445) = (char)uVar22;
      *(char *)(iVar10 + 0x444) = (char)iVar7;
      uVar5 = func_0x82cd1598(iVar10,*(int *)(iVar10 + 0x444) >> 0x18,
                              (*(int *)(iVar10 + 0x444) << 8) >> 0x18);
      FUN_82efcac0(auStack_140,uVar5,0x68);
      FUN_82efcac0(iVar10 + 0x470,auStack_140,0x68);
      *(float *)(iVar10 + 0x370) = (float)dVar24;
      *(undefined4 *)(iVar10 + 0x43c) = 1;
      *(undefined4 *)(iVar10 + 0x374) = 1;
      local_270 = (ulonglong)(short)*(undefined4 *)(pbVar14 + 8);
      *(short *)(iVar10 + 0x930) = (short)*(undefined4 *)(pbVar14 + 8);
      local_260[0] = (ulonglong)(int)((double)(longlong)local_270 * dVar23);
      *(short *)(iVar10 + 0x932) = (short)(int)((double)(longlong)local_270 * dVar23);
      func_0x82cd1d90(iVar10,piVar21);
      func_0x82cd1ff0(iVar10,piVar21);
      lVar20 = lVar20 + 1;
      *(undefined4 *)(iVar10 + 0x438) = 0;
      *(undefined4 *)(iVar10 + 0x454) = 0;
      *(undefined4 *)(iVar10 + 0x458) = 0;
    } while ((int)lVar20 < 2);
    break;
  case 0xc4:
    lVar20 = 0;
    dVar23 = 0.0;
    do {
      iVar10 = func_0x82b7b3a8(DAT_83574a08,lVar20);
      *(undefined4 *)(iVar10 + 0x434) = 1;
      iVar7 = piVar21[0x199];
      *(float *)(iVar10 + 0x370) = (float)dVar23;
      *(undefined4 *)(iVar10 + 0x438) = 0;
      *(undefined4 *)(iVar10 + 0x374) = 1;
      *(int *)(iVar10 + 0x440) = iVar7;
      func_0x82cd1620();
      iVar7 = piVar21[0x199];
      lVar20 = lVar20 + 1;
      *(undefined4 *)(iVar10 + 0x458) = 3;
      *(int *)(iVar10 + 0x454) = iVar7;
    } while ((int)lVar20 < 2);
    func_0x82b33760();
    func_0x82b38ae8();
    break;
  case 0xc5:
    piVar6[0x2f9] = -1;
    break;
  case 200:
    func_0x82c5db38(piVar21,1,*(undefined4 *)(pbVar14 + 4),*(undefined4 *)(pbVar14 + 8),
                    *(undefined4 *)(pbVar14 + 0xc));
    if (DAT_8333a2b8 != 0) {
      piVar21[0x1a17] = 1;
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0xc9:
    func_0x82c5db38(piVar21,0,0xffffffffffffffff,0xffffffffffffffff,0xffffffffffffffff);
    if (DAT_8333a2b8 != 0) {
      piVar21[0x1a17] = 0;
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0xcd:
    piVar6[0x306] = *(int *)(pbVar14 + 4);
    break;
  case 0xd3:
    piVar6[0x307] = *(int *)(pbVar14 + 4) + -1;
    break;
  case 0xde:
    piVar6[0x154] = 0;
    if (piVar21[0xc8f] == 0) {
      piVar6[0x15f] = 1;
      iVar7 = func_0x82c5dc88(piVar21,piVar6 + 0xcc);
      if (iVar7 != 0) {
        local_270 = (ulonglong)(int)(uint)*(ushort *)(pbVar14 + 2);
        func_0x82c1e120((double)local_270,piVar6,0x80);
        return;
      }
      if ((float)piVar6[0x84] == 0.0) {
        local_270 = (ulonglong)(int)(uint)*(ushort *)(pbVar14 + 2);
        func_0x82c1e0c8((double)local_270,piVar6,0x80);
        return;
      }
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0xe0:
    local_260[0] = local_260[0] & 0xffffffff;
    uVar5 = func_0x82c1e4f8(*(undefined4 *)(pbVar14 + 4));
    uVar5 = func_0x82efae98(DAT_83577bd8,uVar5,local_260);
    func_0x82b7fe00(auStack_140,piVar6 + 0x2c4,uVar5);
    break;
  case 0xe1:
  case 0xfa:
    uVar18 = *(uint *)(pbVar14 + 4);
    uVar2 = (int)uVar18 / 100 + ((int)uVar18 >> 0x1f);
    uVar15 = (ulonglong)uVar18 + ((longlong)(int)uVar2 + (ulonglong)(uVar2 >> 0x1f)) * -100;
    if (((int)uVar18 / 100 != 1) &&
       (((iVar7 = (int)uVar15, iVar7 != 0 && (iVar7 != 1)) ||
        (iVar10 = FUN_82c1f968(piVar6,iVar7 == 0), iVar10 != 0)))) {
      uVar11 = *(undefined4 *)(pbVar14 + 8);
      uVar12 = *(undefined4 *)(pbVar14 + 0xc);
      if (piVar6[0x13] != 0) {
        if (iVar7 != 4) {
          if (uVar15 == ((longlong)(iVar7 >> 1) + (ulonglong)(iVar7 < 0 && (uVar15 & 1) != 0) &
                        0x7fffffff) << 1) {
            uVar15 = uVar15 + 1;
          }
          else {
            uVar15 = uVar15 - 1;
          }
        }
        uVar11 = func_0x82e16eb0(uVar11);
        uVar12 = func_0x82e16eb0(uVar12);
      }
      if (((piVar21[0x1bcc] == 0) || (((int)uVar15 != 0 && ((int)uVar15 != 1)))) ||
         (iVar7 = func_0x82e306b8(piVar21[0x1bcc],uVar15 != 0), iVar7 == 0)) {
        func_0x82c1e778(auStack_140);
        local_13c = uVar11;
        local_138 = uVar12;
        func_0x82d81370((double)DAT_8333ab78,(double)DAT_8333ab7c,(double)DAT_8333ab80,piVar21,
                        piVar6[0x131],uVar15,1,auStack_140,-(uint)(bVar19 == 0xfa) & (uint)piVar21,0
                       );
        return;
      }
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0xe2:
  case 0xfb:
    uVar18 = *(uint *)(pbVar14 + 4);
    uVar2 = (int)uVar18 / 100 + ((int)uVar18 >> 0x1f);
    uVar15 = (ulonglong)uVar18 + ((longlong)(int)uVar2 + (ulonglong)(uVar2 >> 0x1f)) * -100;
    if ((int)uVar18 / 100 != 1) {
      if ((piVar6[0x13] != 0) && (iVar7 = (int)uVar15, iVar7 != 4)) {
        if (uVar15 == ((longlong)(iVar7 >> 1) + (ulonglong)(iVar7 < 0 && (uVar15 & 1) != 0) &
                      0x7fffffff) * 2) {
          uVar15 = uVar15 + 1;
        }
        else {
          uVar15 = uVar15 - 1;
        }
      }
      if ((piVar21[0x1bcc] == 0) ||
         ((((int)uVar15 != 0 && ((int)uVar15 != 1)) ||
          (iVar7 = func_0x82e306b8(piVar21[0x1bcc],uVar15 != 0), iVar7 == 0)))) {
        func_0x82d81370((double)DAT_8333ab78,(double)DAT_8333ab7c,(double)DAT_8333ab80,piVar21,
                        piVar6[0x131],uVar15,0,0,0,0);
        return;
      }
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0xe3:
    iVar10 = (**(code **)(*piVar21 + 0x17c))(piVar21);
    iVar7 = *(int *)(pbVar14 + 4);
    if (iVar10 != 0) {
      iVar7 = local_200[iVar7];
    }
    piVar6[0x2da] = iVar7;
    break;
  case 0xe4:
    piVar6[0x2da] = -1;
    break;
  case 0xe8:
    if (piVar21[0x1c8c] != 0) {
      func_0x82d53438(piVar21[0x1c8c],*(undefined4 *)(pbVar14 + 4),*(undefined4 *)(pbVar14 + 8));
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0xe9:
    if (piVar21[0x1c8c] != 0) {
      func_0x82d51730();
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0xec:
    piVar6[0x2d9] = *(int *)(pbVar14 + 4);
    func_0x82b9f758(piVar21,piVar6,piVar6 + 0xcc);
    piVar6[0x2e4] = 1;
    if ((piVar6[0x2d9] == 1) && ((0xf < piVar6[0x131] || (piVar21[piVar6[0x131] + 0x176d] == 0)))) {
      FUN_82efcac0(auStack_2a8,piVar6 + 0xda,0x18);
      func_0x82c1d978(piVar21,*(undefined8 *)(piVar6 + 0xcc),*(undefined8 *)(piVar6 + 0xce),
                      *(undefined8 *)(piVar6 + 0xd0),*(undefined8 *)(piVar6 + 0xd2),
                      *(undefined8 *)(piVar6 + 0xd4),*(undefined8 *)(piVar6 + 0xd6),
                      *(undefined8 *)(piVar6 + 0xd8));
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0xed:
    if (piVar21[0x1c8c] != 0) {
      func_0x82d51748();
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0xf4:
    func_0x82d7a9e8(piVar21,piVar6);
    break;
  case 0xfc:
    func_0x82c1cbc0(piVar21 + 0x1488);
    func_0x82c1cbc0(piVar21 + 0x1493);
    func_0x82c1cbc0(piVar21 + 0x149e);
    break;
  case 0xfd:
    uVar18 = piVar21[0x2ed];
    if ((ulonglong)uVar18 != 0) {
      uVar5 = (**(code **)(*piVar21 + 0x17c))(piVar21);
      func_0x82c1d560((ulonglong)uVar18 + 0xbbfc,*(undefined4 *)(pbVar14 + 4),1,
                      *(undefined4 *)(pbVar14 + 8),uVar5);
      return;
    }
    goto switchD_82c2d7fc_caseD_6;
  case 0xfe:
    uVar18 = piVar21[0x2ed];
    if ((ulonglong)uVar18 != 0) {
      uVar5 = (**(code **)(*piVar21 + 0x17c))(piVar21);
      func_0x82c1d560((ulonglong)uVar18 + 0xbbfc,*(undefined4 *)(pbVar14 + 4),0,0,uVar5);
      return;
    }
switchD_82c2d7fc_caseD_6:
  }
  return;
}

