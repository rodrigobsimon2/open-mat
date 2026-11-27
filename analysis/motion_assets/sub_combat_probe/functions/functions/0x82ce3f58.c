// rea decompile_all
// name: FUN_82ce3f58
// address: 0x82ce3f58
// body: available
// range: 0x82ce3f58-0x82ce4eb7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 942ebbcf1a5ab41cce315fcd996b5bcbeda9ec1023765540973b41b3d9443aab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_combat_probe/seeds.tsv (sha256 d64b20a8f839b4a45300b542d90bb1517f299274d98f0109a5977f2de52923b9: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82ce3f58(void)

{
  short sVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  bool bVar8;
  uint uVar9;
  undefined8 in_r0;
  uint *puVar10;
  int iVar11;
  int iVar12;
  undefined4 uVar13;
  int *piVar14;
  int iVar15;
  ulonglong uVar16;
  undefined8 uVar17;
  uint *puVar18;
  undefined4 *puVar19;
  undefined4 *puVar20;
  ulonglong uVar21;
  uint uVar22;
  longlong lVar23;
  uint *puVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  undefined1 auVar30 [16];
  undefined8 local_180;
  undefined4 uStack_174;
  undefined4 local_170;
  undefined4 uStack_16c;
  undefined8 local_168;
  undefined4 local_160;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [16];
  undefined1 auStack_110 [16];
  undefined1 auStack_100 [16];
  undefined1 auStack_f0 [240];
  
  FUN_82efc8e0();
  puVar10 = (uint *)FUN_82efd1b8();
  uVar22 = *puVar10;
  if (uVar22 == 0xffffffff) goto LAB_82ce4ea8;
  if (uVar22 == 0) {
    func_0x827d8df0((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848);
    func_0x827d8ef8((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848);
    func_0x827d9010((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,0);
    func_0x827d9010((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,1);
    if (0.0 <= (float)puVar10[1]) {
      *(undefined4 *)(DAT_833c80a8 + 0x38) = 1;
      local_180 = (ulonglong)(float)puVar10[1];
      func_0x82746ae0(DAT_833c80a8,0,0,0,0xff,local_180._4_4_,0x32);
    }
    if (puVar10[0x97] != 0) {
      DAT_8344ad8c[0xc] = 0;
    }
    *puVar10 = 1;
    goto LAB_82ce4ea8;
  }
  if (uVar22 != 1) {
    if ((uVar22 < 3) &&
       (((float)puVar10[3] < 0.0 ||
        ((*(float *)(DAT_833c80a8 + 0x34) + 1.0 < *(float *)(DAT_833c80a8 + 0x30) &&
         (*(float *)(DAT_833c80a8 + 0x34) != 0.0)))))) {
      if (puVar10[0x97] != 0) {
        DAT_8344ad8c[0xc] = 1;
      }
      DAT_8333b798 = (uint)(puVar10[0xa2] == 0);
      if (((DAT_8344ad8c != (int *)0x0) && (iVar15 = *DAT_8344ad8c, iVar15 != 0)) &&
         (*(int *)(iVar15 + 0x2834) != 0)) {
        *(undefined4 *)(iVar15 + 0x2834) = 0;
        *(undefined2 *)(iVar15 + 0x282c) = 0x3e83;
        if ((DAT_83574a00 == 0) || (iVar11 = func_0x82ee8ca8(), iVar11 == 0)) {
          *(undefined4 *)(iVar15 + 0x2830) = 0;
        }
        else {
          if ((DAT_83574902 == '\x01') || (uVar17 = 0, DAT_83574902 == '\x02')) {
            uVar17 = 1;
          }
          func_0x82ee8b88(DAT_83574a00,0x3e83,0x1b,uVar17);
          *(undefined4 *)(iVar15 + 0x2830) = 1;
        }
      }
      func_0x827d9238((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848);
      *puVar10 = 0xffffffff;
      FUN_82efd204();
      return;
    }
    goto LAB_82ce4ea8;
  }
  dVar28 = 0.0;
  uVar17 = 0x3ff0000000000000;
  if ((0.0 <= (float)puVar10[1]) &&
     ((*(float *)(DAT_833c80a8 + 0x30) <= *(float *)(DAT_833c80a8 + 0x34) + 1.0 ||
      (*(float *)(DAT_833c80a8 + 0x34) == 0.0)))) goto LAB_82ce4ea8;
  if ((0.0 < (float)puVar10[4]) || (uVar22 = puVar10[0x90], 5 < uVar22)) goto LAB_82ce4d14;
  if (uVar22 != 1) {
    if (uVar22 == 2) {
      puVar24 = puVar10 + 0xc;
      iVar11 = 0;
      iVar15 = 0;
      puVar18 = puVar24;
LAB_82ce479c:
      if ((*puVar18 & 8) == 0) goto code_r0x82ce47ac;
      iVar15 = 0x17c;
      do {
        if (((-1 < iVar11) && (iVar11 < 10)) &&
           (iVar12 = *(int *)(iVar15 + DAT_83574a08), iVar12 != 0)) {
          uVar22 = *puVar24;
          uVar13 = *(undefined4 *)(iVar12 + 0x39f4);
          if ((uVar22 & 8) != 0) {
            FUN_82efcac0(auStack_f0,puVar24 + 0x15,0x50);
            *puVar24 = uVar22 & 0xfffffff7;
            FUN_82efcac0(iVar12 + 0x2dd4,auStack_f0,0x50);
          }
          if ((*puVar24 & 2) != 0) {
            local_168 = *(undefined8 *)(puVar24 + 0x2e);
            func_0x82df8268(uVar13,1,&local_170);
          }
          if ((*puVar24 & 4) != 0) {
            local_168 = *(undefined8 *)(puVar24 + 0x32);
            func_0x82df8268(uVar13,2,&local_170);
          }
        }
        iVar15 = iVar15 + 4;
        iVar11 = iVar11 + 1;
        puVar24 = puVar24 + 0x44;
      } while (iVar15 < 0x184);
      uVar22 = 3;
      puVar10[4] = 0x41200000;
      goto LAB_82ce4d10;
    }
    if (uVar22 == 3) {
      iVar12 = 0x17c;
      bVar8 = false;
      iVar11 = 0;
      puVar18 = puVar10 + 0xc;
      iVar15 = DAT_83574a08;
      do {
        if (((-1 < iVar11) && (iVar11 < 10)) && (iVar3 = *(int *)(iVar12 + iVar15), iVar3 != 0)) {
          uVar22 = *puVar18;
          uVar13 = *(undefined4 *)(iVar3 + 0x39f4);
          if ((uVar22 & 1) != 0) {
            FUN_82efcac0(auStack_f0,puVar18 + 1,0x50);
            *puVar18 = uVar22 & 0xfffffffe;
            FUN_82efcac0(iVar3 + 0x2dd4,auStack_f0,0x50);
          }
          if ((*puVar18 & 2) != 0) {
            local_168 = *(undefined8 *)(puVar18 + 0x2e);
            *puVar18 = *puVar18 & 0xfffffffd;
            func_0x82df8268(uVar13,1,&local_170,puVar18 + 0x2c);
          }
          if ((*puVar18 & 4) != 0) {
            local_168 = *(undefined8 *)(puVar18 + 0x32);
            *puVar18 = *puVar18 & 0xfffffffb;
            func_0x82df8268(uVar13,2,&local_170,puVar18 + 0x30);
          }
          func_0x82b96b98(iVar3);
          iVar15 = DAT_83574a08;
          if (!bVar8) {
            func_0x82b96bf0(iVar3,1);
            bVar8 = true;
            iVar15 = DAT_83574a08;
          }
        }
        iVar12 = iVar12 + 4;
        iVar11 = iVar11 + 1;
        puVar18 = puVar18 + 0x44;
      } while (iVar12 < 0x184);
      if (iVar15 != 0) {
        if (((puVar10[0x97] != 0) && (DAT_8344ac50 != 0)) && (*(int *)(DAT_8344ac50 + 4) == 0)) {
          uVar22 = 0;
          local_180 = *(ulonglong *)(iVar15 + 0x17c);
          piVar14 = (int *)&local_180;
          do {
            if (((*piVar14 != 0) && (iVar15 = func_0x822c2840(), iVar15 != 0)) &&
               ((sVar1 = *(short *)(iVar15 + 2), iVar15 = DAT_83574a08, sVar1 == 0x10 ||
                (((sVar1 == 0x11 || (sVar1 == 7)) || (sVar1 == 9)))))) goto LAB_82ce4b8c;
            uVar22 = uVar22 + 1;
            piVar14 = piVar14 + 1;
          } while (uVar22 < 2);
          piVar14 = (int *)&local_180;
          lVar23 = 2;
          dVar25 = -0.7853981852531433;
          dVar27 = 0.7853981852531433;
          do {
            piVar2 = (int *)*piVar14;
            if (piVar2 != (int *)0x0) {
              dVar29 = dVar25;
              if (piVar2[0x1b0e] != 0) {
                dVar29 = dVar27;
              }
              dVar26 = (double)(**(code **)(*piVar2 + 200))(piVar2);
              piVar2[0xf6f] = (int)(float)(dVar26 + dVar29);
              iVar11 = (**(code **)(*piVar2 + 4))(piVar2,0xffffffffffffffff);
              auVar30 = vectorSplatImmediateSignedWord128(0);
              auVar30 = vectorUnpackD3D128(auVar30,4);
              uVar13 = auVar30._8_4_;
              uVar4 = auVar30._12_4_;
              iVar15 = (int)in_r0;
              uVar17 = auVar30._8_8_;
              auVar7._0_8_ = uVar17;
              auVar7._8_4_ = uVar4;
              auVar7._12_4_ = uVar4;
              *(undefined1 (*) [16])((uint)(auStack_130 + iVar15) & 0xfffffff0) = auVar7;
              auVar6._0_8_ = uVar17;
              auVar6._8_4_ = uVar4;
              auVar6._12_4_ = uVar13;
              *(undefined1 (*) [16])((uint)(auStack_120 + iVar15) & 0xfffffff0) = auVar6;
              auVar5._0_8_ = uVar17;
              auVar5._8_4_ = uVar4;
              auVar5._12_4_ = uVar13;
              *(undefined1 (*) [16])((uint)(auStack_110 + iVar15) & 0xfffffff0) = auVar5;
              auVar30._0_8_ = uVar17;
              auVar30._8_4_ = uVar4;
              auVar30._12_4_ = uVar13;
              *(undefined1 (*) [16])((uint)(auStack_100 + iVar15) & 0xfffffff0) = auVar30;
              func_0x8279e418(dVar29,auStack_130);
              uVar17 = *(undefined8 *)(iVar11 + 0x30);
              local_168 = *(undefined8 *)(iVar11 + 0x38);
              func_0x82286450(auStack_130,&local_170,&local_170);
              local_170 = (undefined4)((ulonglong)uVar17 >> 0x20);
              uStack_16c = (undefined4)uVar17;
              *(undefined4 *)(iVar11 + 0x30) = local_170;
              *(undefined4 *)(iVar11 + 0x34) = uStack_16c;
              *(undefined4 *)(iVar11 + 0x38) = local_168._0_4_;
            }
            lVar23 = lVar23 + -1;
            piVar14 = piVar14 + 1;
            iVar15 = DAT_83574a08;
          } while (lVar23 != 0);
        }
LAB_82ce4b8c:
        iVar15 = func_0x82b7baa8(iVar15,0);
        if ((iVar15 != 0) && (*(int *)(iVar15 + 0x7714) == 1)) {
          func_0x82b7fe00(auStack_f0,iVar15 + 0x2dd4,500000);
        }
      }
      puVar10[0x90] = 4;
      puVar10[4] = 0x42700000;
      goto LAB_82ce4d14;
    }
    if (uVar22 == 4) {
      if (DAT_8344ad8c != (int *)0x0) {
        func_0x82bc8e78(DAT_8344ad8c,puVar10[0x91] == 1);
      }
      if (puVar10[0x91] != 0xffffffff) {
        if ((DAT_8344ad8c != (int *)0x0) && (*DAT_8344ad8c != 0)) {
          func_0x82bd6b20();
        }
        puVar10[0x91] = 0xffffffff;
      }
      uVar22 = 5;
      goto LAB_82ce4d10;
    }
    if (uVar22 == 0) {
      func_0x82b449b8(DAT_83574a08);
      uVar17 = func_0x82babc18();
      func_0x82babd08(uVar17,0x10);
      func_0x82b44938(DAT_83574a08);
      func_0x82b448b0(DAT_83574a08);
      puVar18 = puVar10 + 0xa0;
      iVar15 = 0;
      do {
        if ((iVar15 < 0) || (9 < iVar15)) {
          iVar11 = 0;
        }
        else {
          iVar11 = *(int *)((int)puVar18 + DAT_83574a08 + (-0x104 - (int)puVar10));
        }
        *(float *)(*(int *)(iVar11 + 0x6ee4) + 0x1c8) = (float)dVar28;
        iVar12 = *(int *)(iVar11 + 0x6ee4);
        *(float *)(iVar12 + 0x1c8) = (float)dVar28;
        *(uint *)(iVar12 + 0x1e0) = *(uint *)(iVar12 + 0x1e0) | 2;
        if (*(int *)(DAT_833564a8 + 0x100) != 0) {
          func_0x825961d8();
        }
        func_0x82d817c8(iVar11);
        if (*(int *)(DAT_833564a8 + 0x100) != 0) {
          func_0x82596210();
        }
        lVar23 = 0;
        do {
          func_0x82baa568(iVar11,lVar23,1);
          lVar23 = lVar23 + 1;
        } while ((int)lVar23 < 0xc);
        func_0x82b975c8(iVar11);
        uVar21 = local_180;
        *(undefined4 *)(iVar11 + 0x4214) = 0;
        local_168 = 0;
        local_180 = local_180 & 0xffffffff;
        local_160 = 0;
        if (*puVar18 == 1) {
          puVar19 = &uStack_174;
          puVar20 = (undefined4 *)(iVar11 + 0xdb0);
          local_180._4_4_ = (undefined4)uVar21;
          local_180 = CONCAT44(*(undefined4 *)(iVar11 + 0xdb0),local_180._4_4_);
          lVar23 = 5;
          do {
            puVar20 = puVar20 + 1;
            puVar19 = puVar19 + 1;
            *puVar19 = *puVar20;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
        }
        func_0x82c749d8(iVar11,1);
        if (*puVar18 == 1) {
          puVar19 = (undefined4 *)(iVar11 + 0xdb0);
          puVar20 = &uStack_174;
          *(int *)(iVar11 + 0xdb0) = local_180._0_4_;
          lVar23 = 5;
          do {
            puVar20 = puVar20 + 1;
            puVar19 = puVar19 + 1;
            *puVar19 = *puVar20;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
        }
        iVar15 = iVar15 + 1;
        puVar18 = puVar18 + 1;
      } while (iVar15 < 2);
      if ((DAT_83574900 == 0xd) && (puVar10[0x97] != 0)) {
        DAT_8333b798 = 1;
      }
      iVar15 = 0;
      puVar18 = puVar10 + 0xc;
      do {
        if ((*puVar18 & 1) != 0) {
          uVar22 = 0;
          puVar24 = puVar10 + 0x40;
          puVar18 = (uint *)(DAT_83574a08 + 0x17c);
          goto LAB_82ce4334;
        }
        iVar15 = iVar15 + 1;
        puVar18 = puVar18 + 0x44;
      } while (iVar15 < 2);
      puVar10[0x90] = 1;
      goto LAB_82ce4d14;
    }
    iVar15 = 0;
    if (DAT_8344adb8 != 0) {
      iVar15 = *(int *)(DAT_8344adb8 + 0xc);
    }
    if (((puVar10[0x97] == 0) && (DAT_83574900 != 0xf)) && (iVar15 == 0)) {
      if (((DAT_8344ad8c != (int *)0x0) && (*DAT_8344ad8c != 0)) &&
         (*(int *)(*DAT_8344ad8c + 0x2840) == 0)) {
        lVar23 = 0;
        iVar15 = 0x17c;
        do {
          if (((-1 < (int)lVar23) && ((int)lVar23 < 10)) && (*(int *)(iVar15 + DAT_83574a08) != 0))
          {
            func_0x82df7c48(*(int *)(iVar15 + DAT_83574a08),0,lVar23,0,0);
          }
          iVar15 = iVar15 + 4;
          lVar23 = lVar23 + 1;
        } while (iVar15 < 0x184);
        uVar22 = 0x42700000;
        goto LAB_82ce4d08;
      }
    }
    else {
      uVar22 = 0x42340000;
LAB_82ce4d08:
      puVar10[2] = uVar22;
    }
    uVar22 = 6;
    goto LAB_82ce4d10;
  }
  puVar24 = puVar10 + 0xc;
  bVar8 = false;
  iVar15 = 0;
  puVar18 = puVar24;
  do {
    if ((*puVar18 & 1) != 0) {
      bVar8 = true;
      break;
    }
    iVar15 = iVar15 + 1;
    puVar18 = puVar18 + 0x44;
  } while (iVar15 < 2);
  if (puVar10[0x93] == 0) {
    if (bVar8) goto LAB_82ce442c;
  }
  else {
    bVar8 = true;
LAB_82ce442c:
    iVar15 = 0;
    iVar11 = 0x17c;
    do {
      if (((-1 < iVar15) && (iVar15 < 10)) &&
         (iVar12 = *(int *)(iVar11 + DAT_83574a08), iVar12 != 0)) {
        func_0x82c8bf50(dVar28,uVar17,iVar12);
        func_0x82b97a90(iVar12);
        *(undefined4 *)(iVar12 + 0x3d08) = 0;
        *(undefined4 *)(iVar12 + 0x3d0c) = 0xffffffff;
        *(undefined4 *)(iVar12 + 0x3d10) = 0xffffffff;
        *(undefined4 *)(iVar12 + 0x3d14) = 0;
        *(undefined4 *)(iVar12 + 0x3d1c) = 0;
        *(undefined4 *)(iVar12 + 0x3d18) = 0;
      }
      iVar11 = iVar11 + 4;
      iVar15 = iVar15 + 1;
    } while (iVar11 < 0x181);
    func_0x82baa8f8();
    if (*(int *)(DAT_833564a8 + 0x100) != 0) {
      func_0x825961d8();
    }
    uVar21 = 0;
    iVar15 = 0x17c;
    do {
      if (((-1 < (int)uVar21) && ((int)uVar21 < 10)) &&
         (iVar11 = *(int *)(iVar15 + DAT_83574a08), iVar11 != 0)) {
        if ((*puVar24 & 0x10) == 0) {
LAB_82ce4504:
          uVar16 = uVar21;
        }
        else {
          *puVar24 = *puVar24 & 0xffffffef;
          uVar16 = (ulonglong)puVar24[0x34];
          if ((int)puVar24[0x34] < 0) goto LAB_82ce4504;
        }
        iVar12 = func_0x82b7add8(DAT_83574a08,uVar16);
        func_0x82ca4ee8((double)*(float *)(iVar12 + 0x10),iVar11,iVar12);
        func_0x82c5ec60(iVar11,0);
      }
      iVar15 = iVar15 + 4;
      uVar21 = uVar21 + 1;
      puVar24 = puVar24 + 0x44;
    } while (iVar15 < 0x184);
    if (puVar10[0x93] != 0) {
      if (puVar10[0x97] == 0) {
        local_150 = 0;
        local_14c = 0;
        local_148 = 1;
        local_144 = 0;
        local_140 = 0;
        local_13c = 0xffffffff;
        local_138 = 0xffffffff;
        func_0x82ef5118(DAT_83577bb0,puVar10[0x94],&local_150);
      }
      else {
        func_0x82ef51f8(DAT_83577bb0,puVar10[0x9f],puVar10 + 0x98);
      }
      puVar10[0x93] = 0;
    }
    if (*(int *)(DAT_833564a8 + 0x100) != 0) {
      func_0x82596210();
    }
  }
  if ((puVar10[0xc] & 0x10) != 0) {
    puVar10[0xc] = puVar10[0xc] & 0xffffffef;
  }
  if ((puVar10[0x50] & 0x10) != 0) {
    puVar10[0x50] = puVar10[0x50] & 0xffffffef;
  }
  if (-1 < (int)puVar10[0x95]) {
    if ((DAT_8344a8b8 == (int *)0x0) || (*DAT_8344a8b8 == 0)) {
      uVar13 = 0;
    }
    else {
      uVar13 = *(undefined4 *)(*DAT_8344a8b8 + 0x1c);
    }
    func_0x82cc3f70(uVar13);
    puVar10[0x95] = 0xffffffff;
  }
  if (puVar10[0x96] != 0) {
    if ((DAT_8344a8b8 == (int *)0x0) || (*DAT_8344a8b8 == 0)) {
      uVar13 = 0;
    }
    else {
      uVar13 = *(undefined4 *)(*DAT_8344a8b8 + 0x1c);
    }
    func_0x82cc3f70(uVar13,0);
    puVar10[0x96] = 0;
  }
  if ((DAT_83574a08 != 0) &&
     (piVar14 = (int *)func_0x82b7baa8(DAT_83574a08,0), piVar14 != (int *)0x0)) {
    if (piVar14[0x1dc5] == 1) {
      func_0x82baa8f8();
      iVar15 = (**(code **)(*piVar14 + 0x1e8))(piVar14);
      if (iVar15 == 0) {
        func_0x82b96768(piVar14);
      }
      if (*(int *)(DAT_833564a8 + 0x100) != 0) {
        func_0x825961d8();
      }
      iVar15 = func_0x82b7ae00(DAT_83574a08);
      func_0x82ca4ee8((double)*(float *)(iVar15 + 0x10),piVar14,iVar15);
      func_0x82ba8618(dVar28,piVar14,piVar14 + 0x184c);
      if (*(int *)(DAT_833564a8 + 0x100) != 0) {
        func_0x82596210();
      }
LAB_82ce4764:
      bVar8 = true;
    }
    else if (piVar14[0x1dc5] == 2) {
      func_0x82baa8f8();
      iVar15 = (**(code **)(*piVar14 + 0x1e8))(piVar14);
      if (iVar15 != 0) {
        func_0x82b967d0(piVar14);
        piVar14[0x1dc5] = 0;
        goto LAB_82ce4764;
      }
    }
    func_0x82cb9fc8(piVar14);
  }
  if (bVar8) {
    puVar10[4] = 0x41200000;
  }
  puVar10[0x90] = 2;
  goto LAB_82ce4d14;
code_r0x82ce47ac:
  iVar15 = iVar15 + 1;
  puVar18 = puVar18 + 0x44;
  if (1 < iVar15) goto code_r0x82ce47bc;
  goto LAB_82ce479c;
LAB_82ce4334:
  do {
    if (((-1 < (int)uVar22) && ((int)uVar22 < 10)) && ((ulonglong)*puVar18 != 0)) {
      if (((puVar24[-0x34] & 0x10) == 0) || (uVar9 = *puVar24, (int)*puVar24 < 0)) {
        uVar9 = uVar22;
      }
      if (uVar9 == 0) {
        func_0x82b7fe00(auStack_f0,(ulonglong)*puVar18 + 0x2dd4,0xdbc02);
        puVar10[0x90] = 1;
        puVar10[4] = 0x41200000;
        goto LAB_82ce4d14;
      }
    }
    uVar22 = uVar22 + 1;
    puVar18 = puVar18 + 1;
    puVar24 = puVar24 + 0x44;
  } while ((int)uVar22 < 2);
  puVar10[0x90] = 1;
  puVar10[4] = 0x41200000;
  goto LAB_82ce4d14;
code_r0x82ce47bc:
  uVar22 = 3;
LAB_82ce4d10:
  puVar10[0x90] = uVar22;
LAB_82ce4d14:
  if ((DAT_83574a00 == 0) || (iVar15 = func_0x82ee8910(), iVar15 == 0)) {
    if (dVar28 < (double)(float)puVar10[4]) {
      puVar10[4] = (uint)-(float)((double)DAT_833c80f0 * (double)DAT_8333a044 -
                                 (double)(float)puVar10[4]);
    }
    if (dVar28 < (double)(float)puVar10[2]) {
      dVar25 = -(double)(float)((double)DAT_833c80f0 * (double)DAT_8333a044 -
                               (double)(float)puVar10[2]);
      puVar10[2] = (uint)(float)dVar25;
      if (dVar28 < dVar25) goto LAB_82ce4ea8;
      puVar10[2] = 0xbf800000;
    }
    if (5 < (int)puVar10[0x90]) {
      puVar10[4] = (uint)(float)dVar28;
      if (dVar28 <= (double)(float)puVar10[3]) {
        *(undefined4 *)(DAT_833c80a8 + 0x38) = 1;
        local_180 = (ulonglong)(float)puVar10[3];
        func_0x82746ae0(DAT_833c80a8,0,0,0,0,local_180._4_4_,0x32);
      }
      *puVar10 = 2;
      FUN_82efd204();
      return;
    }
  }
LAB_82ce4ea8:
  FUN_82efd204();
  return;
}

