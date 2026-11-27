// rea decompile_all
// name: FUN_82d782a0
// address: 0x82d782a0
// body: available
// range: 0x82d782a0-0x82d7a6ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 681294ed3f6a79f7ff3c7bb5e395d5f4217630a6c8e367528cca2b6a5cafe2c3
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_minigame_probe/seeds.tsv (sha256 7bbb13b22fa1bd96b9b75c6f1125c9d2ba8c10dd9418b042ec02c667af2075bc: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d782a0(undefined8 param_1,ulonglong param_2)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  float fVar4;
  bool bVar5;
  int *piVar7;
  undefined8 uVar6;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined2 uVar14;
  int iVar11;
  short sVar15;
  undefined4 uVar12;
  char cVar16;
  int iVar13;
  undefined8 *puVar17;
  int *piVar18;
  undefined4 *puVar19;
  uint uVar20;
  undefined2 *puVar21;
  uint uVar22;
  int *piVar23;
  float *pfVar24;
  undefined4 *puVar25;
  ulonglong uVar26;
  longlong lVar27;
  ushort *puVar28;
  double dVar29;
  double dVar30;
  double dVar31;
  double dVar32;
  ulonglong local_210;
  undefined4 uStack_204;
  float local_200;
  float local_1fc;
  float local_1f8;
  float local_1f4;
  float local_1f0;
  int local_1e0;
  int local_1dc;
  int local_1ac;
  int local_1a8;
  int local_19c;
  int local_194;
  int local_190;
  int local_18c;
  int local_188;
  int local_184;
  int local_178;
  undefined1 auStack_140 [4];
  int local_13c;
  undefined1 auStack_f0 [240];
  
  FUN_82efc8e0();
  piVar7 = (int *)FUN_82efd1b8();
  iVar13 = (int)param_2;
  if ((*(int *)(iVar13 + 0x10) != 0) && (*(int *)(iVar13 + 0x10) != 1)) goto LAB_82d7a69c;
  if (piVar7[0x1bce] != 0) {
    func_0x82e73240(piVar7[0x1bce],param_2,1);
    func_0x82e72c30(piVar7[0x1bce],param_2);
  }
  FUN_82efcac0(&local_1e0,(ulonglong)(uint)piVar7[0x1bb9] + 0x330,0x50);
  if (local_1dc == 3) {
    uVar6 = func_0x82b9c7e8(piVar7,&local_1e0);
    iVar8 = func_0x82b97330(piVar7,uVar6);
  }
  else {
    uVar6 = func_0x82b994e8();
    iVar8 = func_0x82b99578(piVar7,uVar6);
  }
  uVar22 = piVar7[0x1bc5];
  uVar26 = (ulonglong)uVar22;
  FUN_82efcac0(&local_190,uVar26 + 0x330,0x50);
  if (local_18c == 3) {
    uVar6 = func_0x82b9c7e8(piVar7,&local_190);
    iVar9 = func_0x82b97330(piVar7,uVar6);
  }
  else {
    uVar6 = func_0x82b994e8();
    iVar9 = func_0x82b99578(piVar7,uVar6);
  }
  dVar32 = 0.0;
  if (((iVar8 == 0) ||
      ((((sVar15 = *(short *)(iVar8 + 2), sVar15 != 8 && (sVar15 != 9)) && (sVar15 != 6)) &&
       (sVar15 != 7)))) &&
     ((((iVar8 != 0 &&
        (((param_2 & 0xffffffff) == (ulonglong)(uint)piVar7[0x1bb9] ||
         ((param_2 & 0xffffffff) == (ulonglong)(uint)piVar7[0x1bc5])))) &&
       (iVar10 = func_0x82b95ed0(iVar8), iVar10 == 0)) &&
      (((iVar10 = func_0x82b95e80(iVar8), iVar10 == 0 &&
        (iVar10 = func_0x82b6dfa8(iVar8), iVar10 == 0)) &&
       (iVar10 = func_0x82b95f50(iVar8), iVar10 == 0)))))) {
    piVar7[0x1768] = 1;
    piVar7[0x1708] = (int)(float)dVar32;
  }
  func_0x82d76ad0(piVar7,param_2);
  iVar10 = iVar8;
  if ((((param_2 & 0xffffffff) == (ulonglong)(uint)piVar7[0x1bb9]) ||
      (iVar10 = iVar9, (param_2 & 0xffffffff) == (ulonglong)(uint)piVar7[0x1bc4])) &&
     (iVar10 = func_0x82b95ed0(iVar10), iVar10 == 0)) {
    piVar18 = piVar7 + 0x78a;
    lVar27 = 7;
    do {
      func_0x82c73380(piVar18);
      lVar27 = lVar27 + -1;
      piVar18 = piVar18 + 0x41;
    } while (lVar27 != 0);
  }
  if (((piVar7[0xb23] != 0) && (piVar7[0x3f2] == 0)) || (uVar12 = 0, piVar7[0xb24] != 0)) {
    uVar12 = 1;
  }
  *(undefined4 *)(iVar13 + 0xbd0) = uVar12;
  uVar20 = piVar7[0x1bb9];
  if ((param_2 & 0xffffffff) != (ulonglong)uVar20) {
    if ((param_2 & 0xffffffff) == uVar26) {
      iVar10 = func_0x82b6dfa8(iVar9);
      if (iVar10 != 0) {
        if (*(int *)(uVar22 + 0xce0) == 0) {
          uVar20 = 0xffffffff;
        }
        else {
          uVar20 = (uint)*(ushort *)(*(int *)(uVar22 + 0xce0) + 2);
        }
        local_210 = (ulonglong)(int)uVar20;
        *(float *)(uVar22 + 0xb88) = (float)(longlong)local_210;
        if (*(int *)(uVar22 + 0x298) == 0) {
          func_0x82b9ea70(piVar7,&local_190,iVar9,0);
        }
      }
      if ((iVar8 != 0) &&
         (((*(short *)(iVar8 + 4) == 3 && (*(short *)(iVar8 + 6) != 0x12)) ||
          (*(short *)(iVar8 + 8) == 0x1fe)))) {
        func_0x82b9eb90(piVar7,&local_190,iVar9,0);
      }
      if ((iVar9 == 0) ||
         (((*(short *)(iVar9 + 2) != 1 ||
           ((((sVar15 = *(short *)(iVar9 + 4), sVar15 != 1 && (sVar15 != 6)) && (sVar15 != 0xb)) &&
            ((sVar15 != 0x10 && (sVar15 != 0x16)))))) &&
          ((*(short *)(iVar9 + 6) != 400 && (*(short *)(iVar9 + 2) != 2)))))) {
        piVar7[0xe42] = 0;
        piVar7[0x1582] = piVar7[0x1583];
        piVar7[0xc66] = piVar7[0xc67];
        piVar7[0xc68] = piVar7[0xc69];
        piVar7[0xc6b] = piVar7[0xc6c];
      }
      piVar7[0x1583] = -2;
      piVar7[0xc67] = 0;
      piVar7[0xc69] = 0;
      piVar7[0xc6c] = 0;
      piVar7[0x14a9] = piVar7[0x14ad];
      piVar7[0x14aa] = piVar7[0x14ae];
      piVar7[0x14ab] = piVar7[0x14af];
      piVar7[0x14ac] = piVar7[0x14b0];
      piVar7[0x14ad] = -1;
      piVar7[0x14ae] = 0;
      *(undefined1 *)(piVar7 + 0x14af) = 0;
      *(undefined1 *)((int)piVar7 + 0x52bd) = 0;
      *(undefined1 *)((int)piVar7 + 0x52bf) = 0;
      *(undefined1 *)((int)piVar7 + 0x52be) = 0;
      *(undefined1 *)(piVar7 + 0x14b0) = 0xff;
      *(undefined1 *)((int)piVar7 + 0x52c1) = 0xff;
      *(undefined1 *)((int)piVar7 + 0x52c2) = 0;
      *(undefined1 *)((int)piVar7 + 0x52c3) = 0;
      func_0x82d76e68(piVar7,uVar26);
      (piVar7 + *(int *)(iVar13 + 0x4c4) * 0xb)[0x1a42] = 0x3f800000;
      (piVar7 + *(int *)(iVar13 + 0x4c4) * 0xb)[0x1a44] = 0x3f800000;
      (piVar7 + *(int *)(iVar13 + 0x4c4) * 0xb)[0x1a45] = 0x3f800000;
    }
    if (*(int *)(iVar13 + 0x2b0) == 0) {
      *(undefined4 *)(iVar13 + 0xbb0) = 0xbf800000;
      FUN_82efd204();
      return;
    }
    goto LAB_82d7a69c;
  }
  if (piVar7[0xbb6] != 0) goto LAB_82d7a69c;
  dVar30 = (double)*(float *)(uVar20 + 0x30);
  if ((piVar7[0x199] == 0) || (piVar7[0x199] == 1)) {
    func_0x82c1e1a8((ulonglong)uVar20,piVar7);
  }
  if (piVar7[0x1b20] != 0) {
    func_0x82c8fef8(piVar7);
    piVar7[0x1b20] = 0;
  }
  if (iVar8 != 0) {
    puVar28 = (ushort *)((int)piVar7 + 0x563e);
    puVar21 = (undefined2 *)(iVar8 + -2);
    piVar18 = piVar7 + 0x158f;
    lVar27 = 10;
    do {
      puVar21 = puVar21 + 1;
      piVar18 = (int *)((int)piVar18 + 2);
      *(undefined2 *)piVar18 = *puVar21;
      lVar27 = lVar27 + -1;
    } while (lVar27 != 0);
    if ((((piVar7[0x1b0e] != 0) && (iVar10 = func_0x82b9a478(piVar7,0), iVar10 == 0)) &&
        (iVar10 = func_0x82c1d3d8(puVar28), iVar10 == 0)) && ((*puVar28 & 1) != 0)) {
      *puVar28 = *puVar28 - 1;
    }
    if ((piVar7[0xf42] != 0) && (*puVar28 == 3)) {
      *puVar28 = 0xe;
    }
    func_0x82c5f358(piVar7,*puVar28);
    if ((piVar7[0xb25] != 0) || (piVar7[0xb26] != 0)) {
      if (piVar7[0x1b0e] == 0) {
        if ((*(short *)(iVar8 + 8) == 0x515) && (*(int *)(piVar7[0x1bb9] + 0x2b0) == 0))
        goto LAB_82d78820;
      }
      else if ((piVar7[0x1b18] != -1) &&
              (((*(short *)(iVar8 + 2) == 8 || (*(short *)(iVar8 + 2) == 9)) &&
               (*(short *)(iVar8 + 10) == 0x26a)))) {
LAB_82d78820:
        if (*(int *)(DAT_83574a08 + 0x314) != 0) {
          iVar10 = func_0x82baf1b0(piVar7[0x158e]);
          if ((iVar10 != 0) && (DAT_83576fd8 != 0)) {
            iVar10 = func_0x82edaa48(DAT_83576fd8,0xf,99,piVar7 + 0x158e,0);
            local_210 = (ulonglong)iVar10;
            fVar4 = (float)(longlong)local_210;
            if ((float)piVar7[0xb28] < fVar4) {
              iVar10 = (int)(fVar4 - (float)piVar7[0xb28]);
              local_210 = (ulonglong)iVar10;
              *(int *)(DAT_83574a08 + 0x31c) = iVar10 + *(int *)(DAT_83574a08 + 0x31c);
              piVar7[0xb28] = (int)fVar4;
            }
          }
        }
      }
    }
    uVar12 = DAT_83576fe8;
    local_210 = local_210 & 0xffffffff;
    uVar6 = func_0x822c2840(piVar7);
    uVar14 = func_0x82c5d490(piVar7);
    func_0x82edb008(uVar12,&local_210,uVar14,piVar7,uVar6);
    iVar11 = DAT_8344ac98;
    iVar10 = piVar7[0x199];
    if (((iVar10 == 0) || (iVar10 == 1)) &&
       ((DAT_8344ac98 != 0 && (local_210._0_4_ != *(int *)(iVar10 * 0x90 + DAT_8344ac98 + 0x4444))))
       ) {
      func_0x82b8a8a8(DAT_8344ac98,iVar10,1);
      func_0x82b8a8f0(iVar11,piVar7[0x199],local_210._0_4_);
    }
  }
  if (piVar7[0x154a] != 0) {
    lVar27 = (longlong)*(short *)((int)piVar7 + 0x563e);
    if ((*(int *)(piVar7[0x1bb9] + 0x29c) == 1) && (99 < *(short *)((int)piVar7 + 0x563e))) {
      lVar27 = lVar27 + 1;
    }
    func_0x82dbebf0(piVar7[0x154a],lVar27);
  }
  piVar18 = piVar7 + 0x1a3a;
  dVar31 = 1.0;
  piVar7[0x1a37] = 0x3f800000;
  lVar27 = 0x10;
  piVar7[0x1a3a] = 0x3f800000;
  piVar7[0x1a3f] = 0x3f800000;
  piVar7[0x1a40] = 0x3f800000;
  piVar7[0x1a41] = 0x3f800000;
  do {
    piVar18[8] = 0x3f800000;
    piVar18 = piVar18 + 0xb;
    *piVar18 = 0x3f800000;
    lVar27 = lVar27 + -1;
  } while (lVar27 != 0);
  piVar7[0x1af2] = 1;
  piVar7[0x1af4] = -1;
  piVar7[0x1af6] = -1;
  piVar7[0x14b3] = 0;
  if ((((piVar7[0x1b0e] == 0) || (iVar10 = piVar7[0x1b18], iVar10 == -1)) || (iVar10 < 0)) ||
     ((9 < iVar10 || (iVar10 = *(int *)((iVar10 + 0x5f) * 4 + DAT_83574a08), iVar10 == 0)))) {
    iVar10 = piVar7[0x1bb9];
  }
  else {
    iVar10 = *(int *)(iVar10 + 0x6ee4);
  }
  piVar7[0x1a35] = *(int *)(iVar10 + 0x2b0);
  *(undefined4 *)(piVar7[0x1bb9] + 0xbe0) = 0;
  if (((iVar8 != 0) && (*(short *)(iVar8 + 2) == 2)) &&
     ((dVar29 = (double)(**(code **)(*(int *)piVar7[0x1bb9] + 0x30))((int *)piVar7[0x1bb9],0xb9),
      dVar32 <= dVar29 ||
      (dVar29 = (double)(**(code **)(*(int *)piVar7[0x1bb9] + 0x30))((int *)piVar7[0x1bb9],0xba),
      dVar32 <= dVar29)))) {
    *(undefined4 *)(piVar7[0x1bb9] + 0xbe0) = 1;
  }
  if (0 < piVar7[0x1a35]) goto LAB_82d7a69c;
  if (iVar8 == 0) {
LAB_82d78aec:
    piVar7[0xe7a] = 0;
  }
  else {
    sVar15 = *(short *)(iVar8 + 4);
    if (sVar15 == 0x15) {
      piVar7[0xe73] = 1;
    }
    else if ((*(short *)(iVar8 + 2) == 1) &&
            ((((sVar15 == 1 || (sVar15 == 6)) || (sVar15 == 0xb)) ||
             ((sVar15 == 0x10 || (sVar15 == 0x16)))))) {
      piVar7[0xe73] = 0;
    }
    if (*(short *)(iVar8 + 2) != 5) goto LAB_82d78aec;
  }
  if ((piVar7[0xf47] != 0) && ((iVar8 == 0 || (*(short *)(iVar8 + 10) != 0x26a)))) {
    piVar7[0xf46] = 1;
    piVar7[0xf47] = 0;
  }
  piVar7[0xf4b] = 0;
  piVar7[0xe6c] = 0;
  if (piVar7[0xe6d] != 0) {
    piVar7[0xe6c] = piVar7[0xe6d];
    piVar7[0xe6d] = 0;
  }
  if (DAT_8333a4fc == 0) {
    piVar7[0x1086] = 0;
    iVar10 = piVar7[0x1085];
    iVar11 = func_0x82b994e8(piVar7,&local_1e0);
    if (DAT_8333a4f8 == 0) {
LAB_82d78c4c:
      piVar7[0x1085] = 0;
    }
    else {
      if (local_1dc != 3) {
        if (iVar11 != 0) {
          piVar7[0x1085] = *(uint *)(iVar11 + 0x1c) >> 9 & 1;
          goto LAB_82d78c50;
        }
        goto LAB_82d78c4c;
      }
      iVar11 = func_0x82b9c7e8(piVar7,&local_1e0);
      if (iVar11 == 0) goto LAB_82d78c4c;
      if (*(int *)(iVar11 + 8) == 1) {
        uVar22 = (int)(*(uint *)(iVar11 + 0x48) << 0x1c | *(uint *)(iVar11 + 0x48) >> 4) >> 0x1e;
        piVar7[0x1085] = -(uint)(uVar22 != 0xffffffff) & uVar22;
      }
      else {
        if (*(int *)(iVar11 + 8) != 2) goto LAB_82d78c4c;
        uVar22 = (int)(*(uint *)(iVar11 + 0x38) << 8 | *(uint *)(iVar11 + 0x38) >> 0x18) >> 0x1e;
        piVar7[0x1085] = -(uint)(uVar22 != 0xffffffff) & uVar22;
      }
    }
LAB_82d78c50:
    if (piVar7[0x1087] != 0) {
      piVar7[0x1090] = 1;
    }
    if ((iVar10 == 0) || (piVar7[0x1085] == 0)) {
      piVar7[0x1084] = 1;
    }
    piVar7[0x1087] = 0;
    piVar7[0x1088] = 0;
    if (((piVar7[0x1085] != 0) && (iVar8 != 0)) &&
       (((*(short *)(iVar8 + 4) == 1 ||
         ((*(short *)(iVar8 + 6) == 400 || (*(short *)(iVar8 + 8) == 0x515)))) ||
        (((*(short *)(iVar8 + 10) == 600 ||
          ((*(short *)(iVar8 + 8) == 500 || (*(short *)(iVar8 + 6) == 0x44c)))) &&
         (cVar16 = func_0x82b6f5d8(piVar7 + 0x1675), cVar16 != '\0')))))) {
      piVar7[0x1088] = 1;
    }
    iVar10 = func_0x82b6dfa8(iVar8);
    if ((iVar10 == 0) &&
       ((iVar8 == 0 ||
        ((((sVar15 = *(short *)(iVar8 + 4), sVar15 != 3 && (*(short *)(iVar8 + 8) != 0x1fa)) &&
          (sVar2 = *(short *)(iVar8 + 10), sVar2 != 0x25e)) &&
         ((((sVar2 != 0x26e && ((sVar15 != 3 || (*(short *)(iVar8 + 6) == 0x12)))) &&
           (*(short *)(iVar8 + 8) != 0x1fe)) &&
          ((((sVar15 != 4 && (sVar15 != 0x195)) &&
            ((*(short *)(iVar8 + 6) != 0x44f || (sVar2 != 0x25f)))) && (sVar15 != 2000)))))))))) {
      piVar7[0x1085] = 0;
    }
  }
  else {
    if (piVar7[0x1086] == 0) {
      piVar7[0x1084] = 1;
      piVar7[0x1086] = 1;
    }
    piVar7[0x1085] = 1;
    if ((iVar8 != 0) && ((*(short *)(iVar8 + 2) == 2 || (*(short *)(iVar8 + 2) == 3)))) {
      piVar7[0x1085] = 0;
    }
    if (piVar7[0x1085] == 0) {
      piVar7[0x1084] = 1;
    }
  }
  func_0x82c99678(piVar7,4);
  iVar10 = piVar7[0x2ed];
  if (iVar10 != 0) {
    lVar27 = 6;
    puVar25 = (undefined4 *)(iVar10 + 0xbd0c);
    do {
      puVar19 = puVar25;
      puVar19[1] = 0;
      lVar27 = lVar27 + -1;
      puVar25 = puVar19 + 1;
    } while (lVar27 != 0);
    *(undefined2 *)(puVar19 + 2) = 0;
    *(undefined1 *)((int)puVar19 + 10) = 0;
    FUN_82efca20(iVar10 + 0xbd2c,0xff,0x6c);
    func_0x82be6db8(iVar10);
  }
  iVar10 = piVar7[0xe71];
  piVar7[0xe71] = 0;
  piVar7[0xe70] = iVar10;
  func_0x82ba7828(piVar7);
  iVar10 = piVar7[0x3ba];
  piVar7[0xf45] = 0;
  if (iVar10 != 0) {
    *(undefined4 *)(iVar10 + 0x4cc) = 0;
    *(undefined4 *)(iVar10 + 0x4e4) = 0xffffffff;
    *(undefined8 *)(iVar10 + 0x4d0) = 0;
    *(undefined8 *)(iVar10 + 0x4d8) = 0;
    *(undefined4 *)(iVar10 + 0x4e0) = 0;
    *(undefined4 *)(iVar10 + 0x4f0) = 0;
  }
  piVar7[0x1a20] = 0;
  iVar10 = func_0x82b6dfa8(iVar8);
  if (iVar10 != 0) {
    piVar7[0x1a20] = 1;
  }
  if ((iVar8 == 0) ||
     ((((((sVar15 = *(short *)(iVar8 + 4), sVar15 != 3 &&
          (sVar2 = *(short *)(iVar8 + 8), sVar2 != 0x1fa)) &&
         (sVar3 = *(short *)(iVar8 + 10), sVar3 != 0x25e)) &&
        ((sVar3 != 0x26e && ((sVar15 != 3 || (*(short *)(iVar8 + 6) == 0x12)))))) &&
       ((sVar2 != 0x1fe && ((sVar3 != 400 && (sVar3 != 0x25f)))))) &&
      ((sVar3 != 0x26b &&
       ((((sVar2 != 0x206 && (sVar15 != 0xd)) && (sVar3 != 0x1fb)) &&
        ((sVar15 != 4 && (sVar15 != 0x195)))))))))) {
    func_0x82d511d8(piVar7[0x1c8a]);
    piVar7[0x197d] = 0;
    piVar7[0x197f] = -1;
  }
  piVar7[0x1b35] = 0;
  if (piVar7[0x1b0e] == 0) {
    piVar7[0x1b1b] = piVar7[0x199];
    piVar7[0x19d5] = 0;
    piVar7[0x19d6] = 0;
  }
  else {
    piVar7[0xc97] = 0;
    piVar7[0x1b23] = piVar7[0x1b1b];
    piVar7[0x1b21] = 0x42340000;
    piVar7[0x19d5] = 1;
    piVar7[0x19d6] = 1;
  }
  piVar7[0x1b1c] = (int)(float)dVar32;
  piVar7[0x1b1e] = 0;
  piVar7[0x1b1f] = 0;
  piVar7[0x1b30] = 0;
  piVar7[0x1b31] = 0;
  if (piVar7[0x151a] == 1) {
    if (*(int *)(piVar7[0x1bb9] + 0x330) == 0x2bc0) {
      func_0x82baa568(piVar7,10,0);
      func_0x82baa568(piVar7,0xb,0);
      dVar29 = 0.125;
      iVar10 = func_0x82c1e0b8(dVar32,piVar7[0x1bb9],0x12);
      if (iVar10 != 0) {
        local_210 = (ulonglong)*(int *)(iVar10 + 4);
        dVar29 = (double)(float)(dVar31 / (double)(longlong)local_210);
      }
      func_0x82b98d68(dVar29,piVar7,10);
      func_0x82b98d68(dVar29,piVar7,0xb);
    }
  }
  else {
    iVar10 = piVar7[0x1b33];
    piVar7[0x1b33] = 0;
    piVar7[0x1b32] = iVar10;
  }
  dVar29 = -1.0;
  if (piVar7[0x1b32] == 0) {
    if (piVar7[0x1b0e] == 0) {
LAB_82d79054:
      if (piVar7[0x1518] == 0) {
        piVar7[0x14e6] = 0;
        piVar7[0x14e7] = 0;
        piVar7[0x14e8] = 0;
        piVar7[0x14e9] = 0;
        piVar7[0x14ea] = 0;
        piVar7[0x14ec] = 0;
        piVar7[0x14ee] = -1;
        piVar7[0x14ff] = -1;
        piVar7[0x1501] = 0;
        piVar7[0x1503] = -1;
        piVar7[0x1515] = (int)(float)dVar32;
        piVar7[0x1519] = -0x40800000;
        piVar7[0x1514] = -1;
        piVar7[0x1516] = -1;
        piVar7[0x1517] = 0;
        piVar7[0x1518] = 0;
      }
      if (piVar7[0x1548] == 0) {
        piVar7[0x151a] = 0;
        piVar7[0x151b] = 0;
        piVar7[0x151c] = 0;
        piVar7[0x151e] = 0;
        piVar7[0x1520] = -1;
        piVar7[0x1531] = -1;
        piVar7[0x1533] = 0;
        piVar7[0x1535] = -1;
        piVar7[0x1546] = (int)(float)dVar32;
        piVar7[0x1549] = -0x40800000;
        piVar7[0x1547] = -1;
        piVar7[0x1548] = 0;
      }
      goto LAB_82d790e0;
    }
    if (iVar8 != 0) {
      sVar15 = *(short *)(iVar8 + 2);
      if (((sVar15 != 6) && (sVar15 != 7)) && ((sVar15 != 8 && ((sVar15 != 9 && (sVar15 != 0xe))))))
      goto LAB_82d790e0;
      goto LAB_82d79054;
    }
LAB_82d79120:
    piVar7[0xf41] = 0;
  }
  else {
LAB_82d790e0:
    if ((iVar8 == 0) ||
       ((((sVar15 = *(short *)(iVar8 + 2), sVar15 != 5 && (*(short *)(iVar8 + 6) != 0x130)) &&
         (*(short *)(iVar8 + 6) != 0x131)) && ((sVar15 != 8 && (sVar15 != 9)))))) goto LAB_82d79120;
    piVar7[0xf41] = 1;
  }
  if (iVar8 == 0) {
LAB_82d791c8:
    piVar7[0xf3e] = 2;
    piVar7[0xf3f] = -1;
    piVar7[0xf40] = 4;
  }
  else {
    sVar15 = *(short *)(iVar8 + 2);
    if ((sVar15 == 5) && ((piVar7[0xb25] != 0 || (piVar7[0xb26] != 0)))) {
      if (piVar7[0xf3e] == 0) {
        piVar7[0xf3e] = 1;
      }
    }
    else {
      if ((sVar15 == 8) || (sVar15 == 9)) {
        uVar14 = func_0x82c5d490(piVar7);
        iVar10 = func_0x82b95c00(uVar14);
        if (iVar10 != 0) {
          if (piVar7[0xf3e] == 0) {
            piVar7[0xf3e] = 1;
          }
          goto LAB_82d791d8;
        }
      }
      if ((*(short *)(iVar8 + 6) != 0x130) && (*(short *)(iVar8 + 6) != 0x131)) goto LAB_82d791c8;
    }
  }
LAB_82d791d8:
  sVar15 = func_0x82c5d490(piVar7);
  if ((((sVar15 != 4) && (sVar15 != 0xb)) && (sVar15 != 0xc)) &&
     ((sVar15 != 0xd && (sVar15 != 0xe)))) {
    piVar7[0xe78] = 0;
  }
  piVar7[0xe72] = 0;
  piVar7[0x1861] = 0;
  piVar7[0x1863] = -1;
  piVar7[0x1864] = (int)(float)dVar32;
  piVar7[0x1867] = (int)(float)dVar32;
  piVar7[0x1860] = -1;
  piVar7[0x1861] = 2;
  piVar7[0x1862] = 0;
  piVar7[0x1863] = -1;
  piVar7[0x186a] = 0;
  piVar7[0x186d] = 0;
  piVar7[0x186b] = -1;
  piVar7[0x186c] = 0;
  piVar7[0x186e] = 0;
  piVar7[0x186f] = -1;
  piVar7[0x1870] = -1;
  piVar7[0x1871] = -1;
  if (piVar7[0x1ba0] != 0) {
    func_0x82754e60(piVar7[0x2fd],piVar7[0x1ba1],piVar7[0x1ba2]);
    piVar7[0x1ba0] = 0;
    piVar7[0x1ba1] = 0;
    piVar7[0x1ba2] = 0;
  }
  iVar9 = func_0x82b6dfa8(iVar9);
  if (iVar9 == 0) {
    iVar9 = piVar7[0x1583];
    piVar7[0x1583] = -2;
    piVar7[0x1582] = iVar9;
    piVar7[0x14a9] = piVar7[0x14ad];
    piVar7[0x14aa] = piVar7[0x14ae];
    piVar7[0x14ab] = piVar7[0x14af];
    piVar7[0x14ac] = piVar7[0x14b0];
    piVar7[0x14ad] = -1;
    piVar7[0x14ae] = 0;
    *(undefined1 *)(piVar7 + 0x14af) = 0;
    *(undefined1 *)((int)piVar7 + 0x52bd) = 0;
    *(undefined1 *)((int)piVar7 + 0x52bf) = 0;
    *(undefined1 *)((int)piVar7 + 0x52be) = 0;
    *(undefined1 *)(piVar7 + 0x14b0) = 0xff;
    *(undefined1 *)((int)piVar7 + 0x52c1) = 0xff;
    *(undefined1 *)((int)piVar7 + 0x52c2) = 0;
    *(undefined1 *)((int)piVar7 + 0x52c3) = 0;
  }
  piVar7[0x1877] = -1;
  piVar7[0x1875] = 0;
  piVar7[0xc64] = piVar7[0xc65];
  piVar7[0xc65] = 0;
  if (dVar30 == dVar32) {
    lVar27 = 0;
    piVar18 = piVar7 + 0x1afa;
    do {
      if (piVar18[-3] != -1) {
        func_0x82b57a10((double)(float)piVar18[-2],piVar7[0x1e3],lVar27);
        piVar18[-3] = -1;
      }
      lVar27 = lVar27 + 1;
      piVar18 = piVar18 + 7;
    } while ((int)lVar27 < 3);
  }
  if (*(char *)(piVar7[0x1bb9] + 0x4d3) != '\0') {
    *(undefined8 *)(piVar7 + 0xf84) = *(undefined8 *)(piVar7 + 0x3c);
    *(undefined8 *)(piVar7 + 0xf86) = *(undefined8 *)(piVar7 + 0x3e);
  }
  func_0x82c8d6b0(piVar7);
  piVar7[0xc9a] = 1;
  piVar7[0xc9b] = 0;
  piVar7[0xc9c] = 2;
  *(float *)(piVar7[0x1bb9] + 0xb88) = (float)dVar29;
  *(float *)(piVar7[0x1bb9] + 0xba8) = (float)dVar29;
  *(float *)(piVar7[0x1bb9] + 0xbb0) = (float)dVar29;
  if (local_1dc == 3) {
    uVar6 = func_0x82b9c7e8(piVar7,&local_1e0);
    iVar9 = func_0x82b97330(piVar7,uVar6);
  }
  else {
    uVar6 = func_0x82b994e8();
    iVar9 = func_0x82b99578(piVar7,uVar6);
  }
  if ((iVar9 == 0) || (bVar1 = true, *(short *)(iVar9 + 4) != 3)) {
    bVar1 = false;
  }
  iVar9 = func_0x82b6dfa8(iVar8);
  if (iVar9 == 0) {
    if ((iVar8 == 0) || (*(short *)(iVar8 + 2) != 4)) {
      if (piVar7[0x1b0e] == 0) {
        if (bVar1) {
          piVar7[0xe47] = 0;
        }
        else {
          piVar7[0xe47] = 1;
        }
      }
      else {
        piVar7[0xe47] = 0;
      }
    }
    if (iVar8 != 0) {
      if ((*(short *)(iVar8 + 4) == 4) || (*(short *)(iVar8 + 4) == 0x195)) {
        iVar9 = *(int *)(piVar7[0x1bb9] + 0xce0);
        if (iVar9 == 0) {
          uVar22 = 0xffffffff;
        }
        else {
          uVar22 = (uint)*(ushort *)(iVar9 + 2);
        }
        local_210 = (ulonglong)(int)uVar22;
        *(float *)(piVar7[0x1bb9] + 0xb88) = (float)(longlong)local_210;
      }
      if (((*(short *)(iVar8 + 4) == 3) && (*(short *)(iVar8 + 6) != 0x12)) ||
         (*(short *)(iVar8 + 8) == 0x1fe)) {
        func_0x82b9eb90(piVar7,&local_1e0,iVar8,1);
      }
    }
    if (piVar7[0x1676] == 3) {
      uVar6 = func_0x82b9c7e8(piVar7,piVar7 + 0x1675);
      func_0x82b97330(piVar7,uVar6);
    }
    else {
      uVar6 = func_0x82b994e8();
      func_0x82b99578(piVar7,uVar6);
    }
    iVar9 = func_0x82b6dfa8();
    if (iVar9 == 0) {
      iVar9 = (**(code **)(*piVar7 + 0xbc))(piVar7);
      if ((iVar9 < 0) || (9 < iVar9)) {
        iVar9 = 0;
      }
      else {
        iVar9 = *(int *)((iVar9 + 0x5f) * 4 + DAT_83574a08);
      }
      piVar7[0xc92] = 0;
      if (iVar9 != 0) {
        *(undefined4 *)(iVar9 + 0x3264) = 0;
        func_0x82c8bde8();
      }
      piVar7[0xca1] = 0;
    }
  }
  else {
    if (piVar7[0x1676] == 3) {
      uVar6 = func_0x82b9c7e8(piVar7,piVar7 + 0x1675);
      uVar6 = func_0x82b97330(piVar7,uVar6);
    }
    else {
      uVar6 = func_0x82b994e8();
      uVar6 = func_0x82b99578(piVar7,uVar6);
    }
    cVar16 = func_0x82904660(piVar7 + 0x1675);
    if ((cVar16 != '\0') &&
       ((iVar9 = func_0x82b6dfa8(uVar6), iVar9 != 0 || (iVar9 = func_0x82bad050(uVar6), iVar9 != 0))
       )) {
      func_0x82baa568(piVar7,10,1);
    }
    if (local_1ac == 0) {
      piVar7[0xc90] = 0;
      piVar7[0xc92] = 0;
      piVar7[0xe47] = 0;
      piVar7[0xca0] = 0;
      func_0x82b9ea70(piVar7,&local_1e0,iVar8,1);
      dVar30 = (double)(**(code **)(*(int *)piVar7[0x1bb9] + 0x30))((int *)piVar7[0x1bb9],0x20);
      piVar7[0x1af4] = (int)dVar30;
      dVar30 = (double)(**(code **)(*(int *)piVar7[0x1bb9] + 0x30))((int *)piVar7[0x1bb9],0x21);
      piVar7[0x1af5] = (int)dVar30;
      iVar9 = *(int *)(piVar7[0x1bb9] + 0xce0);
      if (iVar9 == 0) {
        uVar22 = 0xffffffff;
      }
      else {
        uVar22 = (uint)*(ushort *)(iVar9 + 2);
      }
      local_210 = (ulonglong)(int)uVar22;
      *(float *)(piVar7[0x1bb9] + 0xb88) = (float)(longlong)local_210;
      func_0x82c1cbc0(piVar7 + 0x1488);
      func_0x82c1cbc0(piVar7 + 0x1493);
      func_0x82c1cbc0(piVar7 + 0x149e);
    }
  }
  piVar18 = piVar7 + 0x1675;
  if (piVar7[0x1676] == 1) {
    if ((DAT_8335645c & 1) == 0) {
      DAT_8335645c = DAT_8335645c | 1;
      DAT_83356458 = -1;
    }
    if (*piVar18 == DAT_83356458) goto LAB_82d796fc;
LAB_82d79728:
    bVar5 = true;
  }
  else {
LAB_82d796fc:
    if (((piVar7[0x1676] == 2) && (*piVar18 != -1)) || ((piVar7[0x1676] == 3 && (*piVar18 != 0))))
    goto LAB_82d79728;
    bVar5 = false;
  }
  if (bVar5) {
    if (piVar7[0x1676] == 3) {
      uVar6 = func_0x82b9c7e8(piVar7,piVar18);
      iVar9 = func_0x82b97330(piVar7,uVar6);
    }
    else {
      uVar6 = func_0x82b994e8();
      iVar9 = func_0x82b99578(piVar7,uVar6);
    }
    if ((iVar9 == 0) ||
       ((((*(short *)(iVar9 + 2) != 1 ||
          ((((sVar15 = *(short *)(iVar9 + 4), sVar15 != 1 && (sVar15 != 6)) && (sVar15 != 0xb)) &&
           ((sVar15 != 0x10 && (sVar15 != 0x16)))))) && (*(short *)(iVar9 + 6) != 400)) &&
        (*(short *)(iVar9 + 2) != 2)))) {
      if ((param_2 & 0xffffffff) == (ulonglong)(uint)piVar7[0x1bb9]) {
        iVar10 = local_1e0;
        if (local_1dc != 2) {
          iVar10 = -1;
        }
        if (piVar7[0x184c] == iVar10) {
          iVar10 = local_1e0;
          if (local_1dc != 2) {
            iVar10 = -1;
          }
          iVar11 = local_190;
          if (local_18c != 2) {
            iVar11 = -1;
          }
          if (iVar10 == iVar11) goto LAB_82d7982c;
        }
      }
    }
    else {
LAB_82d7982c:
      if ((iVar9 == 0) || (*(short *)(iVar9 + 2) != 2)) {
        func_0x82baa568(piVar7,10,1);
        piVar7[0x17a7] = 0;
        piVar7[0x17b7] = 0x3e99999a;
      }
      else {
        func_0x82baa568(piVar7,10,0);
      }
    }
  }
  bVar5 = true;
  iVar9 = func_0x82c99660(piVar7);
  if ((iVar9 != 0) ||
     (((((piVar7[0x3bc] != 0 || (piVar7[0x3be] != 0)) || (piVar7[0x3c0] != 0)) ||
       (((piVar7[0x3c1] != 0 || (piVar7[0x3c2] != 0)) || (piVar7[0x3c3] != 0)))) &&
      ((iVar8 == 0 ||
       (((*(short *)(iVar8 + 4) != 0x14 && (*(short *)(iVar8 + 6) != 0x19a)) &&
        ((*(short *)(iVar8 + 8) != 0x205 &&
         ((*(short *)(iVar8 + 10) != 0x269 && (*(short *)(iVar8 + 4) != 0x18)))))))))))) {
    bVar5 = false;
  }
  iVar9 = (**(code **)(*piVar7 + 0xbc))(piVar7);
  if ((((-1 < iVar9) && (iVar9 < 10)) &&
      (iVar9 = *(int *)((iVar9 + 0x5f) * 4 + DAT_83574a08), iVar9 != 0)) &&
     ((iVar10 = func_0x82c99660(iVar9), iVar10 != 0 ||
      ((*(int *)(iVar9 + 0xf0c) != 0 &&
       ((iVar9 = func_0x822c2840(iVar9), iVar9 == 0 ||
        (((*(short *)(iVar9 + 4) != 0x14 && (*(short *)(iVar9 + 6) != 0x19a)) &&
         ((*(short *)(iVar9 + 8) != 0x205 &&
          ((*(short *)(iVar9 + 10) != 0x269 && (*(short *)(iVar9 + 4) != 0x18)))))))))))))) {
    bVar5 = false;
  }
  iVar9 = *(int *)(*(int *)(piVar7[0x1e3] + 0xf8) + 8);
  if ((((iVar9 < 600) || (0x259 < iVar9)) && (bVar5)) &&
     (func_0x82b57c58(piVar7[0x1e3],1,0), *(int *)(piVar7[0x1e3] + 0xcc) < 0)) {
    local_210 = CONCAT44(0xffffffff,local_210._4_4_);
    uVar12 = (**(code **)(*piVar7 + 0x174))(piVar7,&local_210,0);
    *(undefined4 *)(piVar7[0x1e3] + 0xcc) = uVar12;
    *(undefined4 *)(piVar7[0x1e3] + 0xf0) = 0;
    func_0x82bf3c48(*(undefined4 *)(piVar7[0x1e3] + 0xf8),local_210._0_4_);
  }
  iVar9 = piVar7[0x1e3];
  if (-1 < *(int *)(iVar9 + 0xcc)) {
    func_0x82b57b50(iVar9,*(int *)(iVar9 + 0xcc),0x10,*(undefined4 *)(iVar9 + 0xf0),1);
    *(undefined4 *)(piVar7[0x1e3] + 0xcc) = 0xffffffff;
    *(undefined4 *)(piVar7[0x1e3] + 0xf0) = 0;
  }
  if (bVar1) {
    dVar30 = (double)(**(code **)(*(int *)piVar7[0x1bb9] + 0x30))((int *)piVar7[0x1bb9],0x22);
    piVar7[0x1af6] = (int)dVar30;
  }
  piVar7[0xe1e] = 0;
  piVar7[0xe20] = -1;
  piVar7[0xe1f] = 0;
  piVar7[0x1b1a] = 1;
  piVar18 = piVar7 + 0xf4d;
  lVar27 = 9;
  do {
    piVar18 = piVar18 + 1;
    *piVar18 = -1;
    lVar27 = lVar27 + -1;
  } while (lVar27 != 0);
  if (((iVar8 != 0) && (*(short *)(iVar8 + 2) == 1)) &&
     ((((sVar15 = *(short *)(iVar8 + 4), sVar15 == 1 || ((sVar15 == 6 || (sVar15 == 0xb)))) ||
       (sVar15 == 0x10)) || (sVar15 == 0x16)))) {
    *(float *)(piVar7[0x1bb9] + 0x1d8) = (float)dVar32;
    piVar7[0x1836] = 0;
  }
  piVar7[4000] = 0;
  piVar7[0xfa1] = (int)(float)dVar32;
  piVar7[0x19d4] = -1;
  piVar7[0x19a5] = piVar7[0x19a5] & 0x1fffffff;
  piVar7[0x19a4] = piVar7[0x19a3];
  if (piVar7[0x19a7] == 0) {
    if (piVar7[0x19a6] == 0) {
      if ((piVar7[0x1b0e] == 0) || (piVar7[0x1b18] == -1)) {
        if (iVar8 == 0) goto LAB_82d79c54;
        sVar15 = *(short *)(iVar8 + 2);
        if ((sVar15 == 7) && (*(short *)(iVar8 + 8) != 0x208)) {
          piVar7[0x19a3] = 3;
          sVar15 = *(short *)(iVar8 + 8);
          if ((((sVar15 == 0x1fa) || (sVar15 == 0x204)) ||
              ((sVar15 == 0x203 || (((sVar15 == 0x201 || (sVar15 == 0x209)) || (sVar15 == 0x202)))))
              ) && (*(int *)(iVar13 + 0x24) != 0)) {
            uVar26 = func_0x8223a410(*(int *)(iVar13 + 0x24),0,0xdf);
            if ((uVar26 & 0xffffffff) != 0) {
              func_0x82c63b10(auStack_f0,piVar7,uVar26);
              cVar16 = func_0x82904660(auStack_f0);
              if ((cVar16 == '\0') ||
                 ((iVar13 = func_0x822c1278(piVar7,auStack_f0), iVar13 != 0 &&
                  (((sVar15 = *(short *)(iVar13 + 2), sVar15 == 0x10 || (sVar15 == 0x11)) ||
                   ((sVar15 == 7 || (sVar15 == 9)))))))) goto LAB_82d79c58;
            }
LAB_82d79c54:
            piVar7[0x19a3] = 0;
          }
        }
        else if ((sVar15 == 9) &&
                ((*(short *)(iVar8 + 10) != 0x25f && (*(short *)(iVar8 + 10) != 0x26b)))) {
          piVar7[0x19a3] = 3;
        }
        else {
          if ((((sVar15 != 0x10) && ((sVar15 != 0x11 && ((sVar15 == 7 || (sVar15 != 9)))))) ||
              (sVar15 == 7)) ||
             ((((sVar15 == 9 || (*(short *)(iVar8 + 8) == 0x525)) ||
               (*(short *)(iVar8 + 8) == 0x526)) ||
              ((*(short *)(iVar8 + 4) == 0xd || (*(short *)(iVar8 + 10) == 0x1fb))))))
          goto LAB_82d79c54;
          piVar7[0x19a3] = 3;
        }
LAB_82d79c58:
        if (piVar7[0x1b0e] != 0) {
          iVar13 = (**(code **)(*piVar7 + 0xbc))(piVar7);
          if ((iVar13 < 0) || (9 < iVar13)) {
            iVar13 = 0;
          }
          else {
            iVar13 = *(int *)((iVar13 + 0x5f) * 4 + DAT_83574a08);
          }
          piVar18 = piVar7 + 0x19a6;
          puVar17 = (undefined8 *)(iVar13 + 0x6698);
          *(int *)(iVar13 + 0x668c) = piVar7[0x19a3];
          lVar27 = 10;
          do {
            piVar18 = piVar18 + 2;
            puVar17 = puVar17 + 1;
            *puVar17 = *(undefined8 *)piVar18;
            lVar27 = lVar27 + -1;
          } while (lVar27 != 0);
          *(int *)(iVar13 + 0x6694) = piVar7[0x19a5];
        }
      }
    }
    else {
      piVar7[0x19a3] = 0;
    }
  }
  if (piVar7[0x19a3] == 3) {
    iVar13 = piVar7[0xbb9];
    if ((iVar13 < 0) || (9 < iVar13)) {
      piVar18 = (int *)0x0;
    }
    else {
      piVar18 = *(int **)((iVar13 + 0x5f) * 4 + DAT_83574a08);
    }
    if ((piVar7[0x1b0e] == 0) || (piVar23 = piVar18, piVar7[0x1b0f] == -1)) {
      piVar23 = piVar7;
    }
    piVar23[0xed9] = (int)(float)dVar32;
    piVar23[0xed8] = 1;
    piVar23[0xeda] = (int)(float)dVar32;
    piVar23[0xedb] = -1;
    piVar23[0xedd] = (int)(float)dVar29;
    piVar23[0xedc] = -1;
    piVar23[0xecc] = 1;
    piVar23[0xed2] = (int)(float)dVar32;
    piVar23[0xed1] = (int)(float)dVar32;
    piVar23[0xed0] = (int)(float)dVar32;
    piVar23[0xed3] = (int)(float)dVar31;
    piVar23[0xed5] = 0;
    piVar23[0xed4] = (int)(float)dVar32;
    piVar18[0xed8] = 1;
    piVar18[0xed9] = (int)(float)dVar32;
    piVar18[0xedb] = -1;
    piVar18[0xeda] = (int)(float)dVar32;
    piVar18[0xedc] = -1;
    piVar18[0xedd] = (int)(float)dVar29;
    piVar18[0xecc] = 1;
    piVar18[0xed2] = (int)(float)dVar32;
    piVar18[0xed1] = (int)(float)dVar32;
    piVar18[0xed0] = (int)(float)dVar32;
    piVar18[0xed3] = (int)(float)dVar31;
    piVar18[0xed5] = 0;
    piVar18[0xed4] = (int)(float)dVar32;
    piVar23[0xed8] = 1;
    piVar23[0xeca] = piVar23[0xecb];
    piVar23[0xecc] = 1;
  }
  piVar7[0x156b] = 0;
  piVar7[0x156d] = 0;
  piVar7[0x156f] = -1;
  piVar7[0x1580] = 0;
  piVar7[0x1581] = 0;
  piVar7[0xc6d] = 0;
  if ((iVar8 == 0) ||
     ((((sVar15 = *(short *)(iVar8 + 4), sVar15 != 3 && (sVar15 != 4)) && (sVar15 != 0x195)) &&
      ((sVar15 != 0xd && (sVar15 != 0xe)))))) {
    piVar7[0xc85] = 0;
    piVar7[0xc86] = 0;
  }
  piVar7[0xc8c] = -1;
  piVar7[0xf43] = -1;
  if ((piVar7[0x19a3] == 0) || (piVar7[0x19a3] == 1)) {
    if (piVar7[0x1b0e] == 0) {
      piVar7[0xf9c] = 1;
    }
    else if ((iVar8 == 0) || ((*(short *)(iVar8 + 2) != 8 && (*(short *)(iVar8 + 2) != 9)))) {
      piVar7[0xf9c] = 2;
    }
    else {
      piVar7[0xf9c] = 1;
    }
  }
  else {
    piVar7[0xf9c] = 0;
  }
  func_0x82d76e68(piVar7,param_2);
  piVar7[0xf4c] = 1;
  iVar13 = piVar7[0x1a0];
  if ((((iVar13 == 7) || (iVar13 == 8)) || (iVar13 == 10)) || (iVar13 == 9)) {
    piVar7[0xf4c] = 0;
  }
  piVar7[0xc8f] = 0;
  if ((piVar7[0x1a1b] != 0) && (piVar7[0x1a1b] != 3)) {
    piVar7[0xf6f] = piVar7[0x1a13];
    piVar7[0x1a1b] = 0;
  }
  lVar27 = 2;
  pfVar24 = (float *)(piVar7 + 0x1a1b);
  do {
    pfVar24[-6] = (float)dVar31;
    pfVar24[-2] = (float)dVar32;
    pfVar24 = pfVar24 + 1;
    *pfVar24 = (float)dVar31;
    lVar27 = lVar27 + -1;
  } while (lVar27 != 0);
  piVar7[0x1a0b] = 0;
  if ((iVar8 == 0) ||
     (((*(short *)(iVar8 + 2) != 2 && (*(short *)(iVar8 + 2) != 3)) &&
      ((sVar15 = *(short *)(iVar8 + 4), sVar15 != 8 && ((sVar15 != 0x1a && (sVar15 != 10)))))))) {
    iVar13 = func_0x82b6dfa8(iVar8);
    if ((iVar13 == 0) &&
       ((iVar8 == 0 || ((*(short *)(iVar8 + 4) != 0x17 && (*(short *)(iVar8 + 4) != 0x22)))))) {
      if ((((local_1e0 == 0x680) || (local_1e0 == 0x684)) ||
          ((local_1e0 == 0x12e ||
           ((local_1e0 == 0x12f || (iVar13 = func_0x82b95cf8(iVar8), iVar13 != 0)))))) ||
         (((local_1dc == 2 &&
           (((((local_1e0 == 0x2cc || (local_1e0 == 0x2cd)) || (local_1e0 == 0x2ce)) ||
             ((local_1e0 == 0x2cf || (local_1e0 == 0x1986)))) || (local_1e0 == 0x1a4e)))) ||
          (((local_19c == 4 || (local_19c == 0x17)) || (local_19c == 0x1f)))))) {
LAB_82d7a148:
        piVar7[0x1a0b] = 1;
      }
      else if (piVar7 != (int *)0xffffa9c2) {
        if (*(short *)(piVar7 + 0x1591) == 300) goto LAB_82d7a148;
        if (piVar7 != (int *)0xffffa9c2) {
          if (*(short *)(piVar7 + 0x1591) == 0x12d) goto LAB_82d7a148;
          if (piVar7 != (int *)0xffffa9c2) {
            if (*(short *)(piVar7 + 0x1591) == 0x12e) goto LAB_82d7a148;
            if (piVar7 != (int *)0xffffa9c2) {
              if (*(short *)((int)piVar7 + 0x5646) == 0x12d) goto LAB_82d7a148;
              if (piVar7 != (int *)0xffffa9c2) {
                if ((*(short *)(piVar7 + 0x1590) == 6) || (*(short *)(piVar7 + 0x1590) == 7)) {
                  if (piVar7[0x1b0e] == 0) {
                    piVar7[0x1a0b] = 1;
                  }
                }
                else if (piVar7 != (int *)0xffffa9c2) {
                  if (*(short *)(piVar7 + 0x1591) == 0x195) {
                    piVar7[0x1a0b] = 1;
                  }
                  else if ((((piVar7 != (int *)0xffffa9c2) && (*(short *)(piVar7 + 0x1590) == 5)) &&
                           (piVar7 != (int *)0xffffa9c2)) &&
                          ((*(short *)(piVar7 + 0x1592) == 0x25f ||
                           (*(short *)(piVar7 + 0x1592) == 0x26b)))) goto LAB_82d7a148;
                }
              }
            }
          }
        }
      }
    }
    else {
      piVar7[0x1a0b] = (local_1ac == 0 ^ 1) + 1;
      if (((piVar7[0xe65] != 0) &&
          (((iVar8 == 0 || (*(short *)(iVar8 + 2) != 5)) &&
           (iVar13 = func_0x82b9c7e8(piVar7,&local_1e0), iVar13 != 0)))) &&
         (*(int *)(iVar13 + 8) == 1)) {
        bVar1 = (*(byte *)(iVar13 + 0x24) & 0x1f) == 0x17;
        goto LAB_82d7a1d0;
      }
    }
  }
  else {
    piVar7[0x1a0b] = 1;
    if (*(short *)(iVar8 + 8) != 0x23) {
      bVar1 = *(short *)(iVar8 + 8) == 0x21;
LAB_82d7a1d0:
      if (!bVar1) goto LAB_82d7a1d8;
    }
    piVar7[0x1a0b] = 0;
  }
LAB_82d7a1d8:
  piVar7[0x1a14] = -(uint)(piVar7[0x1a0b] != 0) & 3;
  if (piVar7[0x1a0b] != 0) {
    piVar7[0x1a13] = piVar7[0xf6f];
  }
  piVar7[0x1a0d] = 0x40490fdb;
  if (local_1a8 != 0) {
    piVar7[0x1a0b] = 0;
  }
  if (((piVar7[0x1b0e] != 0) && (iVar13 = func_0x82b9c7e8(piVar7,&local_1e0), iVar13 != 0)) &&
     ((*(int *)(iVar13 + 8) == 1 && ((*(byte *)(iVar13 + 0x24) & 0x1f) == 0x18)))) {
    piVar7[0x1a0b] = 0;
  }
  piVar7[0x1094] = (int)(float)dVar32;
  piVar7[0x15fe] = 0;
  piVar7[0x1600] = -1;
  piVar7[0xe42] = 0;
  piVar7[0xfd1] = 1;
  piVar7[0xfd2] = piVar7[0xfd3];
  piVar7[0xfd3] = 0;
  piVar7[0xb49] = 0;
  if (((piVar7[0x1b0e] != 0) || (iVar8 == 0)) ||
     ((((sVar15 = *(short *)(iVar8 + 8), sVar15 != 0x1f8 &&
        (((*(short *)(iVar8 + 10) != 0x262 && (sVar15 != 0x12d)) &&
         (sVar2 = *(short *)(iVar8 + 6), sVar2 != 0x194)))) &&
       (((sVar15 != 0x51c && (sVar15 != 0x1f7)) && (*(short *)(iVar8 + 10) != 0x261)))) &&
      (((sVar15 != 300 && (sVar2 != 0x193)) &&
       ((sVar15 != 0x191 && (((sVar2 != 0x19d && (sVar15 != 0x195)) && (sVar15 != 0x51b)))))))))) {
    piVar7[0x1b74] = 0;
    piVar7[0x1b7a] = (int)(float)dVar32;
    piVar7[0x1b79] = (int)(float)dVar32;
    piVar7[0x1b78] = (int)(float)dVar32;
    piVar7[0x1b7b] = (int)(float)dVar31;
    piVar7[0x1b7c] = -1;
  }
  piVar7[0xf6e] = 0;
  func_0x828d5820(piVar7,0x41);
  func_0x828d5820(piVar7,0x42);
  func_0x828d5820(piVar7,0x44);
  if (piVar7[0x1453] != 0x27) {
    func_0x828d5820(piVar7);
    piVar7[0x1453] = 0x27;
  }
  iVar13 = piVar7[0x2ed];
  if (iVar13 != 0) {
    lVar27 = 6;
    puVar25 = (undefined4 *)(iVar13 + 0xbd0c);
    do {
      puVar19 = puVar25;
      puVar19[1] = 0;
      lVar27 = lVar27 + -1;
      puVar25 = puVar19 + 1;
    } while (lVar27 != 0);
    *(undefined2 *)(puVar19 + 2) = 0;
    *(undefined1 *)((int)puVar19 + 10) = 0;
    FUN_82efca20(iVar13 + 0xbd2c,0xff,0x6c);
  }
  piVar7[0xe2f] = 0;
  piVar7[0xe32] = -1;
  piVar7[0xe31] = -1;
  piVar7[0xe30] = -1;
  piVar7[0x1a17] = 0;
  piVar7[0xe2b] = (int)(float)dVar32;
  iVar13 = piVar7[0xc6c];
  iVar8 = piVar7[0xc67];
  piVar7[0xc6c] = 0;
  piVar7[0xc67] = 0;
  piVar7[0xc66] = iVar8;
  piVar7[0xc68] = piVar7[0xc69];
  piVar7[0xc69] = 0;
  piVar7[0xc6b] = iVar13;
  if ((((ulonglong)(uint)piVar7[0x1bb9] == (param_2 & 0xffffffff)) && (local_194 == 0)) &&
     ((iVar13 = piVar7[0x1bb3], *(int *)(iVar13 + 0x150) == 1 && (*(int *)(iVar13 + 8) == -1)))) {
    func_0x82c00b38(iVar13,0);
  }
  if (piVar7[0x2ed] != 0) {
    if (local_1ac == 0) {
      local_1fc = (float)dVar31;
      local_1f8 = (float)dVar31;
LAB_82d7a484:
      local_1f0 = (float)dVar31;
      local_1f4 = (float)dVar31;
    }
    else {
      iVar13 = func_0x82efa278(piVar7[0xc10]);
      if (iVar13 == 0) {
        local_1fc = 0.5;
        local_1f8 = 0.5;
        goto LAB_82d7a484;
      }
      local_1fc = (float)dVar31;
      local_1f8 = (float)dVar31;
      local_1f4 = 0.5;
      local_1f0 = 0.5;
    }
    local_200 = (float)dVar31;
    puVar25 = &uStack_204;
    lVar27 = 5;
    puVar19 = (undefined4 *)(*(int *)(piVar7[0x2ed] + 0xbb78) + 0x54);
    do {
      puVar25 = puVar25 + 1;
      puVar19 = puVar19 + 1;
      *puVar19 = *puVar25;
      lVar27 = lVar27 + -1;
    } while (lVar27 != 0);
  }
  func_0x82d67c20(piVar7);
  if (piVar7[0x1cdf] != 0) {
    FUN_82efcac0(auStack_140,param_2 + 0x330,0x50);
    if (local_13c == 3) {
      uVar6 = func_0x82b9c7e8(piVar7,auStack_140);
      iVar13 = func_0x82b97330(piVar7,uVar6);
    }
    else {
      uVar6 = func_0x82b994e8();
      iVar13 = func_0x82b99578(piVar7,uVar6);
    }
    if (iVar13 == 0) {
LAB_82d7a548:
      if (piVar7[0xf41] == 0) {
        piVar7[0x1cde] = 0;
        piVar7[0x1cdf] = 0;
        piVar7[0x1ce4] = (int)(float)dVar32;
        piVar7[0x1ce7] = (int)(float)dVar32;
        piVar7[0x1ce0] = -1;
        piVar7[0x1ce1] = 2;
        piVar7[0x1ce2] = 0;
        piVar7[0x1ce3] = -1;
        piVar7[0x1cea] = 0;
        piVar7[0x1ced] = 0;
        piVar7[0x1ceb] = -1;
        piVar7[0x1cec] = 0;
        piVar7[0x1cee] = 0;
        piVar7[0x1cef] = -1;
        piVar7[0x1cf0] = -1;
        piVar7[0x1cf1] = -1;
        piVar7[0x1cf4] = 0;
        piVar7[0x1cf5] = 7;
        piVar7[0x1cf6] = 0;
      }
      else {
LAB_82d7a5ac:
        func_0x82c603a0(piVar7);
        func_0x82c640b0(piVar7);
      }
    }
    else if ((*(short *)(iVar13 + 6) != 0x130) && (*(short *)(iVar13 + 8) != 0x525)) {
      if (*(short *)(iVar13 + 2) != 5) goto LAB_82d7a548;
      goto LAB_82d7a5ac;
    }
  }
  if (piVar7[0x1cf8] != 0) {
    FUN_82efcac0(&local_190,param_2 + 0x330,0x50);
    if (piVar7[0x1cf7] != 0) {
      if ((((piVar7[0x1cfa] != local_18c) || (piVar7[0x1cf9] != local_190)) ||
          (piVar7[0x1cfb] != local_188)) ||
         ((piVar7[0x1cfc] != local_184 || (bVar1 = true, piVar7[0x1cff] != local_178)))) {
        bVar1 = false;
      }
      if (bVar1) {
        piVar7[0x1cf7] = 0;
        FUN_82efd204();
        return;
      }
    }
    piVar7[0x1cf7] = 1;
    piVar7[0x1cf8] = 0;
    piVar7[0x1cfd] = (int)(float)dVar32;
    piVar7[0x1d00] = (int)(float)dVar32;
    piVar7[0x1cf9] = -1;
    piVar7[0x1cfa] = 2;
    piVar7[0x1cfb] = 0;
    piVar7[0x1cfc] = -1;
    piVar7[0x1d03] = 0;
    piVar7[0x1d06] = 0;
    piVar7[0x1d04] = -1;
    piVar7[0x1d05] = 0;
    piVar7[0x1d07] = 0;
    piVar7[0x1d08] = -1;
    piVar7[0x1d09] = -1;
    piVar7[0x1d0a] = -1;
  }
LAB_82d7a69c:
  FUN_82efd204();
  return;
}

