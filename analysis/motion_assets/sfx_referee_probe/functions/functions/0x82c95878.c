// rea decompile_all
// name: FUN_82c95878
// address: 0x82c95878
// body: available
// range: 0x82c95878-0x82c95923 inclusive
// range: 0x82c95960-0x82c96657 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c95878(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar6;
  undefined8 uVar4;
  undefined4 uVar7;
  undefined8 uVar5;
  int iVar8;
  int iVar9;
  undefined4 *puVar11;
  longlong lVar10;
  longlong lVar12;
  ulonglong uVar13;
  longlong lVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  
  FUN_82efc900();
  FUN_82efd1b8();
  lVar12 = -0x8080;
  piVar6 = (int *)FUN_82efe0e4();
  lVar12 = ZEXT48(&stack0x00000000) + lVar12;
  iVar9 = (int)lVar12;
  *(BADSPACEBASE **)iVar9 = register0x0000000c;
  dVar16 = 1.0;
  if (piVar6[0x2b] != 0) {
    dVar16 = 0.30000001192092896;
  }
  dVar17 = 0.0;
  dVar15 = dVar17;
  dVar18 = dVar17;
  if (piVar6[0x2b] != 0) {
    dVar15 = 1.0;
    dVar18 = 0.8999999761581421;
  }
  if (piVar6[0x2d] != 0) {
    func_0x82e68c20();
  }
  switch(piVar6[0x2c]) {
  case 0:
    (**(code **)(*DAT_833dfa6c + 0x10))();
    uVar4 = func_0x8279c6c8();
    func_0x8279d358(0x15);
    if (piVar6[0x2b] == 0) {
      uVar13 = func_0x82220188(0x44);
      if ((uVar13 & 0xffffffff) == 0) {
        iVar9 = 0;
      }
      else {
        iVar9 = func_0x82e67ef0(uVar13,1,0x280,0x168);
      }
      piVar6[0x2d] = iVar9;
    }
    else if (piVar6[0x2b] == 1) {
      uVar13 = func_0x82220188(0x44);
      if ((uVar13 & 0xffffffff) == 0) {
        iVar9 = 0;
      }
      else {
        iVar9 = func_0x82e67ef0(uVar13,2,0x280,0x168);
      }
      piVar6[0x2d] = iVar9;
      FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffeb2f5a01,3);
    }
    func_0x8279d358(uVar4);
    if (piVar6[0x2d] != 0) {
      func_0x82e68f30(piVar6[0x2d],piVar6 + 0x38,piVar6[0x2f]);
      if (piVar6[0x2b] == 0) {
        uVar4 = 0xffffffff8213c1c4;
      }
      else {
        if (piVar6[0x2b] != 1) goto LAB_82c95a78;
        func_0x82e68248(piVar6[0x2d],0xffffffff8213c1c4,1);
        uVar4 = 0xffffffff8213c1b4;
      }
      func_0x82e68190(piVar6[0x2d],uVar4,1);
    }
LAB_82c95a78:
    piVar6[2] = (int)(float)dVar17;
    piVar6[0x4f] = 0;
    if (piVar6[0x2f] == 0) {
      func_0x82cab800();
    }
    iVar9 = 1;
    break;
  case 1:
    if (piVar6[0x51] == -1) {
      piVar6[0x4f] = piVar6[0x4f] + 1;
    }
    if (piVar6[0x4f] == 10) {
      if (piVar6[0x2d] != 0) {
        *(undefined4 *)(piVar6[0x2d] + 8) = 1;
      }
      piVar6[0x48] = 1;
      piVar6[0x4f] = 0;
      piVar6[0x2c] = 2;
    }
    goto switchD_82c95920_default;
  case 2:
    if ((piVar6[0x52] != 0) && (piVar6[0x2d] != 0)) {
      func_0x82e68238();
    }
    if ((piVar6[0x2d] == 0) || (iVar8 = func_0x823d2280(), iVar8 == 0)) {
      if ((piVar6[0x4f] < piVar6[0x3c]) &&
         ((piVar6[0x2d] != 0 && (iVar8 = func_0x82e68308(), piVar6[0x52] == 0)))) {
        if (iVar8 == 0) {
          *(undefined4 *)(piVar6[0x2d] + 8) = 0;
        }
        else {
          iVar8 = piVar6[0x4f];
          iVar2 = piVar6[0x2d];
          piVar6[0x4f] = iVar8 + 1;
          *(longlong *)(iVar9 + 0x60) = (longlong)piVar6[0x3c];
          lVar12 = *(longlong *)(iVar9 + 0x60);
          *(longlong *)(iVar9 + 0x60) = (longlong)(iVar8 + 1);
          piVar6[2] = (int)(float)((double)((float)*(longlong *)(iVar9 + 0x60) / (float)lVar12) *
                                  dVar16);
          *(undefined4 *)(iVar2 + 8) = 1;
        }
      }
      if (piVar6[0x4f] < piVar6[0x3c]) goto switchD_82c95920_default;
      iVar9 = piVar6[0x2e];
      piVar6[2] = (int)(float)dVar16;
      if (iVar9 != 0) {
        func_0x82e679f8(iVar9);
        func_0x8279dfd0(iVar9,1);
      }
      iVar9 = 4;
      piVar6[0x2e] = 0;
    }
    else {
      iVar9 = 3;
    }
    break;
  case 3:
    if (piVar6[0x2d] != 0) {
      func_0x82e685f0();
      func_0x82e67ff0(piVar6[0x2d]);
      iVar9 = piVar6[0x2d];
      if (iVar9 != 0) {
        func_0x82e67f40(iVar9);
        func_0x8279dfd0(iVar9,1);
      }
      piVar6[0x2d] = 0;
    }
    piVar6[0x2c] = (-(uint)(piVar6[0x52] != 0) & 9) + 5;
    goto switchD_82c95920_default;
  case 4:
    if (piVar6[0x2d] != 0) {
      func_0x82e68510();
    }
    iVar8 = piVar6[0x3b];
    iVar2 = piVar6[0x3a];
    *(undefined4 *)(iVar9 + 0x60) = 0;
    uVar13 = func_0x827d8300((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x81c,0x15,iVar2,iVar8,
                             lVar12 + 0x60);
    iVar9 = *(int *)(iVar9 + 0x60);
    piVar6[0x30] = (int)uVar13;
    if (((iVar9 != 0) && ((uVar13 & 0xffffffff) != 0)) && (piVar6[0x2b] != 1)) {
      if (piVar6[0x2d] != 0) {
        func_0x82e68578(piVar6[0x2d],uVar13);
      }
      if (piVar6[0x30] != 0) {
        func_0x8279dfd0(piVar6[0x30],2);
      }
      piVar6[0x30] = 0;
    }
    iVar9 = 3;
    break;
  case 5:
    if (piVar6[0x2b] != 0) {
      if (piVar6[0x2b] == 1) {
        uVar4 = func_0x8279c6c8();
        func_0x8279d358(0x15);
        if (DAT_83450208 == 0) {
          func_0x8296f840();
        }
        puVar1 = (undefined4 *)piVar6[0x31];
        if (puVar1 != (undefined4 *)0x0) {
          (**(code **)*puVar1)(puVar1,1);
        }
        piVar6[0x31] = 0;
        iVar8 = func_0x82220188(0x4c);
        if (iVar8 == 0) {
          iVar8 = 0;
        }
        else {
          iVar8 = func_0x82cb0290();
        }
        piVar6[0x31] = iVar8;
        func_0x8279d358(uVar4);
        *(undefined4 *)(iVar9 + 0xa4) = 0;
        *(undefined4 *)(iVar9 + 0x9c) = 0;
        *(undefined4 *)(iVar9 + 0x98) = 0;
        *(undefined4 *)(iVar9 + 0xa0) = 0;
        *(undefined4 *)(iVar9 + 0xb0) = 0;
        *(undefined4 *)(iVar9 + 0x88) = 0x280;
        *(undefined4 *)(iVar9 + 0x8c) = 0x168;
        *(undefined4 *)(iVar9 + 0x90) = 0x1e;
        *(undefined4 *)(iVar9 + 0x94) = 0xa00;
        *(undefined4 *)(iVar9 + 0xa8) = 0;
        *(undefined4 *)(iVar9 + 0xac) = 1;
        *(undefined4 *)(iVar9 + 0x80) = 1;
        *(undefined4 *)(iVar9 + 0x84) = 1;
        uVar4 = func_0x8279c6c8();
        func_0x8279d358(0x15);
        func_0x82cb14e0(piVar6[0x31],0xffffffff82131fa8,0xffffffff8213c1c4,lVar12 + 0x80);
        func_0x8279d358(uVar4);
        piVar6[0x2c] = 6;
      }
      goto switchD_82c95920_default;
    }
    goto LAB_82c95e04;
  case 6:
    if ((piVar6[0x52] == 0) && (iVar9 = func_0x82cb0380(piVar6[0x31],5), iVar9 != -1)) {
      if (iVar9 == 0) {
        func_0x82cb03f8(piVar6[0x31],5);
        iVar9 = func_0x82220188(0x20);
        if (iVar9 == 0) {
          iVar9 = 0;
        }
        else {
          iVar9 = func_0x82338d68();
        }
        piVar6[0x32] = iVar9;
        *(int *)(iVar9 + 0x10) = piVar6[0x30];
        *(int *)piVar6[0x32] = piVar6[0x3c] << 1;
        func_0x82caed90(piVar6[0x32]);
        piVar6[0x2c] = 7;
      }
      else if (iVar9 == 1) {
        dVar15 = (double)func_0x82cb0468(piVar6[0x31],5);
        piVar6[2] = (int)(float)((double)(float)(dVar18 - dVar16) * dVar15 + dVar16);
        if (1.0 <= dVar15) {
          piVar6[2] = (int)(float)dVar18;
        }
      }
      goto switchD_82c95920_default;
    }
    goto LAB_82c95e04;
  case 7:
    if (piVar6[0x2b] == 1) {
      if (piVar6[0x52] == 0) {
        func_0x82caee48(piVar6[0x32]);
        if (*(int *)(piVar6[0x32] + 8) == 6) {
          func_0x82caee00();
          iVar8 = piVar6[0x32];
          if (iVar8 != 0) {
            func_0x82caf198(iVar8);
            func_0x8279dfd0(iVar8,1);
          }
          iVar8 = piVar6[0x31];
          *(undefined4 *)(iVar9 + 0x74) = 1;
          *(undefined4 *)(iVar9 + 0x70) = 0xffffffff;
          *(undefined4 *)(iVar9 + 0x78) = 1;
          piVar6[0x32] = 0;
          *(undefined4 *)(iVar9 + 0x7c) = 1;
          func_0x82cb13b0(iVar8,0xffffffff82101248,0xffffffff82131fa8,0xffffffff82131f9c,
                          lVar12 + 0x70);
          piVar6[0x2c] = 8;
        }
      }
      else {
        func_0x82caee00();
        iVar9 = piVar6[0x32];
        if (iVar9 != 0) {
          func_0x82caf198(iVar9);
          func_0x8279dfd0(iVar9,1);
        }
        piVar6[0x32] = 0;
      }
      goto switchD_82c95920_default;
    }
LAB_82c95e04:
    iVar9 = 9;
    break;
  case 8:
    iVar9 = func_0x82cb0380(piVar6[0x31],0);
    if (iVar9 == -1) {
      func_0x82cb03f8(piVar6[0x31],0);
      goto switchD_82c95920_default;
    }
    if (iVar9 != 0) {
      if (iVar9 == 1) {
        dVar16 = (double)func_0x82cb0468(piVar6[0x31],0);
        piVar6[2] = (int)(float)(dVar16 * (double)(float)(dVar15 - dVar18) + dVar18);
      }
      goto switchD_82c95920_default;
    }
    func_0x82cb03f8(piVar6[0x31],0);
    iVar9 = 9;
    break;
  case 9:
    if (piVar6[0x31] != 0) {
      func_0x82cb02f8();
      puVar1 = (undefined4 *)piVar6[0x31];
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)(puVar1,1);
      }
      piVar6[0x31] = 0;
    }
    if (piVar6[0x30] != 0) {
      func_0x8279dfd0(piVar6[0x30],2);
    }
    piVar6[0x30] = 0;
    if (DAT_83450208 != 0) {
      func_0x8296f9d8();
    }
    func_0x82c951c8(piVar6,0);
    if (piVar6[0x52] == 0) {
      if (piVar6[0x2f] == 0) {
        uVar4 = func_0x8279c6c8();
        func_0x8279d358(0x15);
        if (piVar6[0x2b] == 0) {
          iVar9 = func_0x82220188(0x22e0);
          piVar6[0x33] = iVar9;
        }
        else if (piVar6[0x2b] == 1) {
          uVar13 = func_0x82220188(0x2330);
          if ((uVar13 & 0xffffffff) == 0) {
            piVar6[0x34] = 0;
          }
          else {
            func_0x8280e2f8(uVar13 + 0x2064);
            piVar6[0x34] = (int)uVar13;
          }
        }
        func_0x8279d358(uVar4);
        piVar6[0x4c] = 0;
        piVar6[0x49] = piVar6[0x46];
        piVar6[0x4a] = piVar6[0x47];
        if (piVar6[0x2b] == 0) {
          iVar9 = piVar6[0x33] + 0xd8;
LAB_82c96130:
          piVar6[0x4b] = iVar9;
        }
        else if (piVar6[0x2b] == 1) {
          iVar9 = piVar6[0x34] + 0x58;
          goto LAB_82c96130;
        }
        func_0x8274a0d8(DAT_833c8100,0xffffffff82cabe40,piVar6 + 0x49);
        piVar6[0x2c] = 10;
      }
      else {
        piVar6[0x2c] = 0xe;
      }
    }
    else {
      piVar6[0x2c] = 0xe;
    }
    if (piVar6[0x2f] == 0) {
      func_0x82cab850();
    }
    goto switchD_82c95920_default;
  case 10:
    if (piVar6[0x4c] != 0) {
      uVar4 = func_0x8279c6c8();
      func_0x8279d358(0x15);
      iVar8 = func_0x8279df38(0x800000,0x10,0);
      piVar6[0x4d] = iVar8;
      if (piVar6[0x2b] == 0) {
        FUN_82efcac0((ulonglong)(uint)piVar6[0x33] + 0x48,piVar6 + 6,0x90);
        func_0x82cab7a0((ulonglong)(uint)piVar6[0x33] + 0x48);
        *(uint *)(piVar6[0x33] + 0x60) =
             (piVar6[0x4f] & 0x7fffU) << 8 | *(uint *)(piVar6[0x33] + 0x60) & 0xff8000ff;
        *(uint *)(piVar6[0x33] + 0x60) =
             piVar6[0x4f] / 0x1e << 0x17 | *(uint *)(piVar6[0x33] + 0x60) & 0x7fffff;
        uVar5 = func_0x82ca7fe8(0xffffffff83450230);
        func_0x82c94f50(lVar12 + 0x140);
        func_0x82c94fc8(lVar12 + 0x140,DAT_83577454,piVar6[0x33],0xffffffff8213c1c4,piVar6[0x4d],
                        0x800000,uVar5);
        func_0x82ee9128(DAT_83574a00,0x11,lVar12 + 0x140);
        *(undefined **)(iVar9 + 0x140) = &DAT_8213c1ac;
        func_0x82c94dd0(lVar12 + 0x140);
      }
      else if (piVar6[0x2b] == 1) {
        *(uint *)(piVar6[0x34] + 0x48) =
             piVar6[0x4f] / 0x1e << 0x1a | *(uint *)(piVar6[0x34] + 0x48) & 0x3ffffff;
        *(uint *)(piVar6[0x34] + 0x48) = *(uint *)(piVar6[0x34] + 0x48) & 0xfc7fffff | 0x1000000;
        *(undefined8 *)(piVar6[0x34] + 0x50) = 0;
        func_0x82cab7a0((ulonglong)(uint)piVar6[0x34] + 0x44);
        iVar8 = func_0x82220188(0x33a0);
        piVar6[0x35] = iVar8;
        *(undefined4 *)(iVar8 + 0x44) = *(undefined4 *)(piVar6[0x34] + 0x44);
        *(undefined4 *)(piVar6[0x35] + 0x20b8) = *(undefined4 *)(piVar6[0x34] + 0x44);
        FUN_82efcac0((ulonglong)(uint)piVar6[0x35] + 0x20c0,piVar6 + 8,0x88);
        *(short *)(piVar6[0x35] + 0x207a) = (short)piVar6[0x4f];
        lVar10 = 7;
        *(uint *)(piVar6[0x35] + 0x20d0) =
             (piVar6[0x4f] & 0x7fffU) << 8 | *(uint *)(piVar6[0x35] + 0x20d0) & 0xff8000ff;
        *(uint *)(piVar6[0x35] + 0x20d0) =
             piVar6[0x4f] / 0x1e << 0x17 | *(uint *)(piVar6[0x35] + 0x20d0) & 0x7fffff;
        *(uint *)(piVar6[0x35] + 0x48) = *(uint *)(piVar6[0x35] + 0x48) & 0xff83ffff | 0x40000;
        puVar1 = (undefined4 *)(piVar6[0x35] + 0x2058);
        do {
          puVar11 = puVar1;
          puVar1 = puVar11 + 1;
          *puVar1 = 0;
          lVar10 = lVar10 + -1;
        } while (lVar10 != 0);
        *(undefined2 *)(puVar11 + 2) = 0;
        *(undefined4 *)(piVar6[0x35] + 0x2058) = 0;
        *(uint *)(piVar6[0x35] + 0x48) =
             piVar6[0x4f] / 0x1e << 0x1a | *(uint *)(piVar6[0x35] + 0x48) & 0x3ffffff;
        *(uint *)(piVar6[0x35] + 0x48) = *(uint *)(piVar6[0x35] + 0x48) & 0xfc7fffff | 0x800000;
        *(undefined8 *)(piVar6[0x35] + 0x50) = 0;
        uVar7 = func_0x82ca7ff8(0xffffffff83450230);
        func_0x82b17528(lVar12 + 0x4f50);
        iVar8 = piVar6[0x4d];
        iVar2 = piVar6[0x35];
        iVar3 = piVar6[0x34];
        *(undefined4 *)(iVar9 + 0x54) = uVar7;
        func_0x82b17d10(lVar12 + 0x4f50,DAT_83577458,iVar2,0xffffffff8213c1b4,iVar3,
                        0xffffffff82101248,iVar8,0x800000);
        func_0x82ee9128(DAT_83574a00,0x15,lVar12 + 0x4f50);
        func_0x82aaae00(lVar12 + 0x4f50);
        piVar6[0x2c] = 0xb;
        func_0x8279d358(uVar4);
        goto switchD_82c95920_default;
      }
      piVar6[0x2c] = 0xb;
      func_0x8279d358(uVar4);
    }
    goto switchD_82c95920_default;
  case 0xb:
    iVar8 = func_0x82ee8f00(DAT_83574a00);
    if (iVar8 == 0) goto switchD_82c95920_default;
    if (piVar6[0x2b] == 1) {
      func_0x82cab8d0();
      func_0x82cabb48(1,(ulonglong)(uint)piVar6[0x35] + 0x20b8);
      lVar10 = lVar12 + 0xb8;
      lVar14 = 0xd;
      do {
        lVar10 = lVar10 + 8;
        *(undefined8 *)lVar10 = 0;
        lVar14 = lVar14 + -1;
      } while (lVar14 != 0);
      *(undefined4 *)((undefined8 *)lVar10 + 1) = 0;
      *(undefined4 *)(iVar9 + 0x138) = 0;
      *(undefined4 *)(iVar9 + 0x134) = 0;
      *(undefined4 *)(iVar9 + 300) = 7;
      *(undefined4 *)(iVar9 + 0xc0) = DAT_83577434;
      func_0x8234e5f0(lVar12 + 0x2b90);
      func_0x82a22ce8(lVar12 + 0x2b90,lVar12 + 0xc0);
      func_0x82ee9128(DAT_83574a00,0,lVar12 + 0x2b90);
      *(undefined **)(iVar9 + 0x2b90) = &DAT_82011b1c;
      func_0x82259088(lVar12 + 0x2b90);
      piVar6[0x2c] = 0xc;
      goto switchD_82c95920_default;
    }
    goto LAB_82c964dc;
  case 0xc:
    iVar9 = func_0x82ee8f00(DAT_83574a00);
    if (iVar9 == 0) goto switchD_82c95920_default;
LAB_82c964dc:
    iVar9 = 0xd;
    break;
  case 0xd:
    if (piVar6[0x4d] != 0) {
      func_0x8279dfd0(piVar6[0x4d],0);
    }
    piVar6[0x4d] = 0;
    if (piVar6[0x33] != 0) {
      func_0x8279dfd0(piVar6[0x33],1);
    }
    uVar13 = (ulonglong)(uint)piVar6[0x34];
    piVar6[0x33] = 0;
    if (uVar13 != 0) {
      func_0x828d5820(uVar13 + 0x2064);
      func_0x8279dfd0(uVar13,1);
    }
    piVar6[0x34] = 0;
    if (piVar6[0x35] != 0) {
      func_0x8279dfd0(piVar6[0x35],1);
    }
    iVar9 = 0xe;
    piVar6[0x35] = 0;
    break;
  case 0xe:
    if (piVar6[0x52] == 0) {
      piVar6[4] = 0;
    }
    else {
      func_0x82cab8a0(0);
      func_0x827d7df0((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x81c,1);
      FUN_827d6b48(*(undefined4 *)(DAT_833dfa84 + 0x48));
      *(undefined4 *)(*piVar6 + 0x3df0) = 0;
      piVar6[0x51] = 2;
      piVar6[4] = 2;
    }
    if ((piVar6[0x2b] == 1) &&
       (((DAT_83450200 == 0 || (*(int *)(DAT_83450200 + 0x343cc) == 0)) ||
        (*(int *)(*(int *)(DAT_83450200 + 0x343cc) + 0x343dc) == 0)))) {
      FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff84ceee2b,3);
    }
    iVar9 = 0xf;
    piVar6[0x52] = 0;
    break;
  default:
    goto switchD_82c95920_default;
  }
  piVar6[0x2c] = iVar9;
switchD_82c95920_default:
  if (piVar6[0x31] != 0) {
    func_0x82cb12c0();
  }
  if (piVar6[0x2f] == 0) {
    func_0x82ee8e48((double)(float)piVar6[2],DAT_83574a00);
  }
  FUN_82efd204();
  return;
}

