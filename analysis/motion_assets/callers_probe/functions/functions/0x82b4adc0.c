// rea decompile_all
// name: FUN_82b4adc0
// address: 0x82b4adc0
// body: available
// range: 0x82b4adc0-0x82b4ba67 inclusive
// range: 0x82b4babc-0x82b4bf7f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82b4adc0(void)

{
  bool bVar1;
  undefined1 uVar2;
  undefined4 *puVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  ulonglong uVar3;
  uint uVar12;
  undefined8 uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  undefined2 *puVar13;
  int *piVar14;
  int iVar15;
  undefined4 *puVar16;
  undefined4 *puVar17;
  float *pfVar18;
  longlong lVar19;
  double dVar20;
  double dVar21;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  char *local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  char *local_8c;
  
  puVar7 = (undefined4 *)FUN_82efc8e4();
  func_0x827dab00();
  puVar17 = puVar7 + 0x1b;
  *puVar7 = &DAT_821332f0;
  puVar7[5] = 0;
  puVar7[6] = 0;
  puVar7[7] = 0;
  puVar7[8] = 0;
  puVar7[9] = 0;
  puVar7[10] = 0;
  puVar7[0xb] = 0;
  puVar7[0xc] = 0;
  puVar7[0xd] = 0;
  puVar7[0xe] = 0;
  puVar7[0xf] = 0;
  puVar7[0x10] = 0;
  puVar7[0x11] = 0;
  puVar7[0x12] = 0;
  puVar7[0x13] = 0;
  puVar7[0x14] = 0;
  puVar7[0x15] = 0;
  puVar7[0x16] = 0;
  puVar7[0x17] = 0;
  puVar7[0x18] = 0;
  puVar7[0x19] = 0;
  puVar7[0x1a] = 0;
  puVar7[0x22] = 0;
  puVar7[0x23] = 0;
  func_0x8224b0d0(puVar17);
  puVar16 = puVar7 + 0x2c;
  lVar19 = 0xc;
  do {
    puVar16[1] = 0;
    *(undefined1 *)(puVar16 + 2) = 0;
    puVar16[3] = 0;
    puVar16 = puVar16 + 4;
    *(undefined1 *)puVar16 = 0;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  puVar7[0xa6] = 0;
  puVar7[0xa7] = 0;
  puVar7[0xa9] = 0;
  puVar7[0xae] = 0;
  puVar7[0xaf] = 0;
  puVar7[0xe9a] = 0xffffffff;
  puVar7[0xf70] = 0;
  puVar7[0xf71] = 0;
  uVar8 = func_0x82ce7ea8(0);
  puVar7[2] = uVar8;
  uVar8 = func_0x82ce7ea8(1);
  puVar7[3] = uVar8;
  uVar8 = func_0x82ce7ea8(2);
  puVar7[4] = uVar8;
  func_0x822c6e48();
  piVar14 = puVar7 + 6;
  lVar19 = 10;
  do {
    iVar9 = func_0x8279d3b0();
    if (iVar9 == 0) {
      iVar9 = func_0x8279dd90(0x5d,1);
    }
    else {
      iVar9 = func_0x8279cf88(0x5d0);
    }
    if (iVar9 == 0) {
      iVar9 = 0;
    }
    else {
      iVar9 = func_0x82d0eac0();
    }
    iVar10 = func_0x8279d3b0();
    if (iVar10 == 0) {
      piVar11 = (int *)func_0x8279dd90(3,1);
    }
    else {
      piVar11 = (int *)func_0x8279cf88(0x30);
    }
    if (piVar11 == (int *)0x0) {
      piVar11 = (int *)0x0;
    }
    else {
      *piVar11 = (int)&DAT_82133290;
      piVar11[8] = 0;
      piVar11[9] = 0;
      func_0x8324bdc4(piVar11 + 1,0x400);
      piVar11[8] = 0;
      piVar11[9] = 1;
      piVar11[10] = 1;
      *piVar11 = (int)&DAT_8214f578;
      piVar11[0xb] = iVar9;
    }
    piVar14[-1] = iVar9;
    if (piVar11 != (int *)*piVar14) {
      if (piVar11 != (int *)0x0) {
        func_0x8324bda4(piVar11 + 1);
        piVar11[8] = 1;
        piVar11[10] = piVar11[10] + 1;
        piVar11[8] = 0;
        func_0x8324bdb4(piVar11 + 1);
      }
      if (*piVar14 != 0) {
        func_0x822c6270();
      }
      *piVar14 = (int)piVar11;
    }
    if (piVar11 != (int *)0x0) {
      func_0x8324bda4(piVar11 + 1);
      piVar11[8] = 1;
      piVar11[10] = piVar11[10] + -1;
      iVar9 = piVar11[10];
      piVar11[8] = 0;
      func_0x8324bdb4(piVar11 + 1);
      if (iVar9 == 0) {
        (**(code **)(*piVar11 + 4))(piVar11);
      }
    }
    lVar19 = lVar19 + -1;
    piVar14 = piVar14 + 2;
  } while (lVar19 != 0);
  puVar7[0xeaa] = DAT_8333a048;
  FUN_82efca20(puVar7 + 0x2d,0,0xc0);
  DAT_83541ec1 = 0;
  if (puVar7[0x22] != 0) {
    puVar7[0x22] = 0;
    func_0x8324bdb4(puVar17);
  }
  if (puVar7[0x23] != 0) {
    puVar7[0x23] = 0;
  }
  func_0x8324bdc4(puVar17,0x400);
  puVar7[0x22] = 0;
  puVar7[0x23] = 1;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    uVar3 = func_0x8279dd90(7,1);
  }
  else {
    uVar3 = func_0x8279cf88(100);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = func_0x82ceb7e0(uVar3,puVar7);
  }
  puVar7[0xfb7] = uVar8;
  DAT_83541ec2 = 0;
  DAT_83574960 = DAT_83574960 & 0xdf07bfff;
  lVar19 = 10;
  puVar7[0xfbc] = 0;
  puVar7[0xfbd] = 0;
  puVar7[0xfbe] = 0;
  puVar16 = puVar7 + 0x5e;
  puVar7[0x24] = 0;
  puVar7[0x25] = 0;
  puVar7[0x26] = 0;
  puVar7[0x27] = 0;
  puVar7[0x28] = 0;
  puVar7[0x29] = 0;
  puVar7[0x2a] = 0;
  puVar7[0x2b] = 0;
  puVar7[0x2c] = 0;
  do {
    puVar16 = puVar16 + 1;
    *puVar16 = 0;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  puVar16 = puVar7 + 0x68;
  lVar19 = 10;
  do {
    puVar16 = puVar16 + 1;
    *puVar16 = 0;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  puVar16 = puVar7 + 0x72;
  lVar19 = 10;
  do {
    puVar16 = puVar16 + 1;
    *puVar16 = 0;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  puVar7[0x8a] = 0;
  puVar7[0x8b] = 1;
  puVar7[0x8f] = 5;
  puVar7[0x91] = 7;
  puVar7[0x92] = 8;
  puVar7[0x93] = 9;
  puVar7[0x8c] = 2;
  puVar7[0x8d] = 3;
  puVar7[0x8e] = 4;
  puVar7[0x90] = 6;
  puVar7[0x7d] = 0xffffffff;
  puVar7[0x7e] = 0xffffffff;
  puVar7[0x7f] = 0;
  puVar7[0x80] = 1;
  puVar7[0x81] = 2;
  puVar7[0x82] = 3;
  puVar7[0x83] = 4;
  puVar7[0x84] = 5;
  puVar7[0x85] = 6;
  puVar7[0x86] = 7;
  puVar7[0x87] = 8;
  puVar7[0x88] = 9;
  puVar7[0x89] = 0xffffffff;
  func_0x82c4fc58(0xffffffffffffffff);
  puVar7[0xa0] = 0;
  puVar7[0xa1] = 0;
  puVar7[0xa2] = 0;
  puVar7[0xa3] = 0;
  puVar7[0xa4] = 0;
  puVar7[0xa5] = 0;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    iVar9 = func_0x8279dd90(1,1);
  }
  else {
    iVar9 = func_0x8279cf88(4);
  }
  if (iVar9 == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = func_0x82ce7810();
  }
  puVar7[0xa6] = uVar8;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    iVar9 = func_0x8279dd90(1,1);
  }
  else {
    iVar9 = func_0x8279cf88(8);
  }
  if (iVar9 == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = func_0x82ce7898();
  }
  puVar7[0xa7] = uVar8;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    iVar9 = func_0x8279dd90(1,1);
  }
  else {
    iVar9 = func_0x8279cf88(8);
  }
  if (iVar9 == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = func_0x82cf9d10();
  }
  puVar7[0xa9] = uVar8;
  if (DAT_83532810 == 0) {
    iVar9 = func_0x8279d3b0();
    if (iVar9 == 0) {
      iVar9 = func_0x8279dd90(1,1);
    }
    else {
      iVar9 = func_0x8279cf88(4);
    }
    if (iVar9 == 0) {
      DAT_83532810 = 0;
    }
    else {
      DAT_83532810 = func_0x82ce7788();
    }
  }
  puVar7[0xa8] = 0;
  puVar7[0xaa] = 0;
  puVar7[0xab] = 0;
  puVar7[0xac] = 0;
  puVar7[0xad] = 0;
  puVar7[0xae] = 0;
  puVar7[0xaf] = 0;
  puVar7[0xb0] = 0;
  puVar7[0xb1] = 0;
  puVar7[0xb2] = 0;
  puVar7[0xb3] = 0;
  puVar7[0xb4] = 0;
  puVar7[0xb5] = 0;
  puVar7[0xb6] = 0;
  puVar7[0xb7] = 0;
  uVar12 = func_0x82eda700(0xffffffff83574900,0);
  puVar7[0xb9] = 0;
  puVar7[0xb8] = uVar12 & 0xffff;
  puVar7[0xba] = 3;
  puVar7[0xbb] = 1;
  puVar7[0xbc] = 0;
  dVar21 = 0.0;
  puVar7[0xbd] = 0;
  puVar7[0xc1] = 0;
  puVar7[0xbe] = 0;
  puVar7[0xc2] = 0;
  puVar7[0xbf] = 0;
  puVar7[0xc6] = 0;
  puVar7[0xc0] = 0;
  puVar7[200] = 0;
  puVar7[0xc3] = 0xffffffff;
  puVar7[0xcf] = 0;
  puVar7[0xc4] = 0;
  puVar7[0xc5] = 0;
  puVar7[199] = 0;
  puVar7[0xc9] = 0;
  puVar7[0xca] = 0;
  puVar7[0xcb] = 0;
  puVar7[0xcd] = 0;
  puVar7[0xcc] = 0xfffe;
  puVar7[0xce] = 0;
  puVar7[0xd0] = 0;
  puVar7[0xd1] = 0;
  puVar7[0xd2] = 0;
  puVar7[0xd3] = 0;
  if (DAT_83577434 == 0) {
    uVar12 = 0;
  }
  else {
    uVar12 = *(uint *)(DAT_83577434 + 0x80) >> 0x1c;
  }
  func_0x82b44d20(puVar7 + 0xe70,DAT_83574900,uVar12);
  puVar7[0xe91] = (float)dVar21;
  puVar7[0xe90] = 0xffffffff;
  puVar17 = puVar7 + 0xd4;
  func_0x82b43be8(puVar17);
  puVar16 = puVar7 + 0x75a;
  func_0x82b43be8(puVar16);
  puVar7[0xde0] = 0xffffffff;
  puVar7[0xde2] = 0;
  puVar7[0xde1] = 0;
  puVar7[0xe21] = 0xffffffff;
  puVar7[0xe23] = 0;
  puVar7[0xe22] = 0;
  pfVar18 = (float *)(puVar7 + 0xe69);
  puVar7[0xe62] = 0xbf800000;
  puVar7[0xe67] = 0xbf800000;
  puVar7[0xe65] = 0xbf800000;
  puVar7[0xe63] = 0xbf800000;
  puVar7[0xe68] = 0xbf800000;
  puVar7[0xe66] = 0xbf800000;
  puVar7[0xe64] = 0xbf800000;
  puVar7[0xe69] = 0xbf800000;
  puVar7[0xe6e] = 0xbf800000;
  puVar7[0xe6c] = 0xbf800000;
  puVar7[0xe6a] = 0xbf800000;
  puVar7[0xe6f] = 0xbf800000;
  puVar7[0xe6d] = 0xbf800000;
  puVar7[0xe6b] = 0xbf800000;
  dVar20 = 1.0;
  if (DAT_83574928 == 4) {
    if (DAT_83574900 == 0xd) {
      puVar7[0xe62] = (float)dVar21;
      *puVar17 = 1;
      *pfVar18 = 1.0;
      puVar7[0xde0] = 0;
      *puVar16 = 0;
      puVar7[0xe21] = 1;
      goto LAB_82b4b508;
    }
  }
  else {
LAB_82b4b508:
    if ((DAT_83574928 == 0) && (DAT_83574900 == 0x15)) {
      func_0x82322688();
      iVar9 = func_0x82325000();
      if (iVar9 == 0) {
        puVar7[0xe62] = (float)dVar20;
        *puVar17 = 0;
        *pfVar18 = (float)dVar21;
        puVar7[0xde0] = 1;
        *puVar16 = 1;
        puVar7[0xe21] = 0;
      }
      else {
        puVar7[0xe62] = (float)dVar21;
        *puVar17 = 1;
        *pfVar18 = (float)dVar20;
        puVar7[0xde0] = 0;
        *puVar16 = 0;
        puVar7[0xe21] = 1;
      }
    }
  }
  puVar7[0xe92] = 0;
  puVar7[0xe93] = 0;
  puVar7[0xe94] = 0xffffffff;
  puVar7[0xe95] = 0xffffffff;
  puVar7[0xe96] = 0xffffffff;
  puVar7[0xe97] = 0;
  puVar7[0xe98] = 10;
  puVar7[0xe99] = 0;
  puVar7[0xe9b] = 0;
  puVar7[0xe9c] = 0xffffffff;
  puVar7[0xe9d] = 0;
  puVar7[0xe9f] = 0;
  puVar7[0xea0] = 0;
  puVar7[0xea1] = 0;
  puVar7[0xea2] = (float)dVar21;
  puVar7[0xea3] = 0;
  puVar7[0xea4] = (float)dVar21;
  puVar7[0xea5] = 0;
  puVar7[0xea6] = 0xffffffff;
  puVar7[0xea7] = 0;
  puVar7[0xea8] = 0;
  puVar7[0xea9] = 0;
  puVar7[0xeab] = 0;
  puVar7[0xf42] = 0;
  puVar7[0xf43] = 0;
  uVar8 = DAT_835749c4;
  iVar9 = func_0x8224a5b8(DAT_835749c4,0xffffffff82133374,&local_b0);
  if ((iVar9 != 0) && (uVar3 = func_0x8224c598(uVar8,&local_b0,0), (uVar3 & 0xffffffff) != 0)) {
    uVar4 = func_0x82249e18();
    uVar5 = FUN_827a4b28(uVar4,0,0,0);
    if ((uVar5 & 0xffffffff) != 0) {
      iVar9 = func_0x8279d3b0();
      if (iVar9 == 0) {
        uVar6 = func_0x8279dd90(0x39,1);
      }
      else {
        uVar6 = func_0x8279cf88(0x390);
      }
      if ((uVar6 & 0xffffffff) == 0) {
        uVar8 = 0;
      }
      else {
        uVar8 = func_0x82d01920(uVar6,uVar5);
      }
      puVar7[0xf42] = uVar8;
    }
    func_0x8224bc88(DAT_835749c4,uVar3);
  }
  puVar16 = puVar7 + 0xef0;
  lVar19 = 0x45;
  do {
    puVar16[-0x44] = 0;
    puVar16 = puVar16 + 1;
    *puVar16 = 0;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  puVar7[0xf36] = 0;
  puVar7[0xf37] = 0;
  if (DAT_83574928 == 4) {
    if ((DAT_83574900 == 0xd) || (DAT_83574900 == 0x15)) {
      iVar9 = func_0x8279d3b0();
      if (iVar9 == 0) {
        puVar13 = (undefined2 *)func_0x8279dd90(0x40,2);
        puVar7[0xf36] = puVar13;
      }
      else {
        puVar13 = (undefined2 *)func_0x8279cf88(0x400);
        puVar7[0xf36] = puVar13;
      }
    }
    else {
      iVar9 = func_0x8279d3b0();
      if (iVar9 == 0) {
        puVar13 = (undefined2 *)func_0x8279dd90(0x40,2);
      }
      else {
        puVar13 = (undefined2 *)func_0x8279cf88(0x400);
      }
      puVar7[0xf36] = puVar13;
      *puVar13 = 0;
      iVar9 = func_0x8279d3b0();
      if (iVar9 == 0) {
        puVar13 = (undefined2 *)func_0x8279dd90(0x40,2);
      }
      else {
        puVar13 = (undefined2 *)func_0x8279cf88(0x400);
      }
      puVar7[0xf37] = puVar13;
    }
    *puVar13 = 0;
  }
  puVar7[0xf38] = 0;
  puVar7[0xf39] = (float)dVar21;
  puVar7[0xf3a] = (float)dVar21;
  puVar7[0xf3b] = 0;
  puVar7[0xf3c] = 0;
  puVar7[0xf3d] = 0;
  puVar7[0xf3e] = 0;
  puVar7[0xf3f] = 0;
  puVar7[0xf40] = 1;
  puVar7[0xf41] = (float)dVar20;
  puVar7[0xf44] = 0xffffffff;
  puVar7[0xf47] = (float)dVar21;
  puVar7[0xf4d] = 0;
  puVar7[0xf46] = (float)dVar21;
  puVar7[0xf4c] = 0;
  puVar7[0xf45] = (float)dVar21;
  puVar7[0xf4b] = 0;
  puVar7[0xf48] = (float)dVar21;
  puVar7[0xf4a] = 0;
  puVar7[0xf49] = (float)dVar21;
  puVar7[0xf51] = 0xffffffff;
  puVar7[0xf4e] = (float)dVar21;
  puVar7[0xf50] = 0xffffffff;
  puVar7[0xf4f] = 0x43340000;
  puVar7[0xf56] = (float)dVar21;
  puVar7[0xf55] = (float)dVar21;
  puVar7[0xf54] = (float)dVar21;
  puVar7[0xf57] = (float)dVar20;
  puVar7[0xf5a] = (float)dVar21;
  puVar7[0xf59] = (float)dVar21;
  puVar7[0xf58] = (float)dVar21;
  puVar7[0xf5b] = (float)dVar20;
  puVar7[0xf5c] = puVar7[0xf5c] & 0x7ff;
  puVar7[0xf60] = (float)dVar21;
  puVar7[0xf61] = 0;
  puVar7[0xf6f] = 0;
  puVar7[0xf72] = 0;
  puVar7[0xf73] = 0;
  puVar7[0xf74] = 0;
  puVar7[0xf75] = 0;
  puVar7[0xf76] = (float)dVar21;
  puVar7[0xf77] = (float)dVar21;
  puVar7[0xf78] = 0;
  puVar7[0xf79] = (float)dVar21;
  puVar7[0xf7a] = (float)dVar21;
  puVar7[0xf7b] = (float)dVar21;
  puVar7[0xf7c] = 0;
  puVar7[0xf7d] = 0;
  puVar7[0xf7e] = 0xffffffff;
  puVar7[0xf7f] = 0;
  puVar7[0xf80] = 0;
  puVar7[0xf81] = 0;
  puVar7[0xf82] = 0;
  puVar7[0xf83] = 0;
  puVar7[0xf84] = 0;
  puVar7[0xf85] = 0;
  puVar7[0xf86] = 0;
  func_0x827d27a0(DAT_833dfa84,0);
  puVar7[0xf88] = 0;
  iVar9 = func_0x8279f528();
  bVar1 = true;
  if ((((((DAT_83574928 == 7) || (DAT_83574928 == 8)) || (DAT_83574928 == 9)) || (DAT_83574964 != 0)
       ) || ((DAT_8335c890 != 0 && (iVar10 = func_0x822b9758(), iVar10 != 0)))) ||
     ((iVar9 == 8 || ((iVar9 == 9 || (iVar9 = func_0x82ed0b50(), iVar9 == 0)))))) {
    bVar1 = false;
  }
  puVar7[0xf8a] = 0;
  if (DAT_83574964 == 0) {
    if (DAT_83574928 == 7) {
      iVar9 = func_0x8279d3b0();
      if (iVar9 == 0) {
        iVar9 = func_0x8279dd90(7,1);
      }
      else {
        iVar9 = func_0x8279cf88(100);
      }
      if (iVar9 == 0) {
LAB_82b4b974:
        piVar14 = (int *)0x0;
      }
      else {
        piVar14 = (int *)func_0x82cb5280();
      }
    }
    else {
      iVar9 = func_0x8279d3b0();
      if (iVar9 == 0) {
        iVar9 = func_0x8279dd90(6,1);
      }
      else {
        iVar9 = func_0x8279cf88(0x60);
      }
      if (iVar9 == 0) goto LAB_82b4b974;
      piVar14 = (int *)func_0x82c52b20();
    }
    puVar7[0xf8a] = piVar14;
    (**(code **)(*piVar14 + 0x18))();
  }
  uVar3 = (ulonglong)DAT_8344ac48;
  if ((bVar1) && (uVar3 != 0)) {
    iVar9 = puVar7[0xfb7];
    lVar19 = 10;
    puVar16 = (undefined4 *)(iVar9 + 0x24);
    *(undefined4 *)(iVar9 + 0x18) = 0xffffffff;
    *(undefined4 *)(iVar9 + 0x1c) = 0;
    *(undefined4 *)(iVar9 + 0x20) = 0;
    *(undefined4 *)(iVar9 + 0x24) = 0;
    do {
      puVar16 = puVar16 + 1;
      *puVar16 = 0xffffffff;
      lVar19 = lVar19 + -1;
    } while (lVar19 != 0);
    iVar9 = 0xf8d;
    *(undefined4 *)(puVar7[0xfb7] + 0x54) = 0;
    do {
      iVar10 = 0;
      lVar19 = 10;
      do {
        iVar15 = iVar9 + iVar10;
        iVar10 = iVar10 + 1;
        puVar7[iVar15] = 0;
        lVar19 = lVar19 + -1;
      } while (lVar19 != 0);
      iVar9 = iVar9 + 10;
    } while (iVar9 < 0xfb5);
    puVar7[0xf8c] = 0;
    if (((DAT_83574928 == 0) || (DAT_83574928 == 5)) || (DAT_83574928 == 6)) {
      switch(DAT_83574900) {
      case 1:
      case 2:
      case 3:
      case 7:
      case 8:
      case 9:
      case 10:
      case 0xb:
      case 0xc:
      case 0x10:
      case 0x11:
      case 0x12:
      case 0x13:
      case 0x14:
      case 0x15:
        puVar7[0xf8c] = 1;
        break;
      default:
        puVar7[0xf8c] = 0;
      }
    }
    iVar9 = puVar7[0xf8a];
    if (iVar9 != 0) {
      if (puVar7[0xf8c] != 0) {
        *(undefined4 *)(iVar9 + 4) = 2;
        uVar3 = func_0x82b3faa0();
        *(undefined4 *)(puVar7[0xfb7] + 0x50) = 0;
        goto LAB_82b4bb14;
      }
      *(undefined4 *)(iVar9 + 4) = 0;
    }
    uVar3 = func_0x82b3faa0();
    *(undefined4 *)(puVar7[0xfb7] + 0x50) = 0;
  }
  else {
    puVar7[0xf8c] = 0;
    *(undefined4 *)(puVar7[0xfb7] + 0x50) = 1;
  }
LAB_82b4bb14:
  if (DAT_83574928 == 7) {
    iVar9 = func_0x8279d3b0();
    if (iVar9 == 0) {
      uVar3 = func_0x8279dd90(0x15,1);
    }
    else {
      uVar3 = func_0x8279cf88(0x150);
    }
    if ((uVar3 & 0xffffffff) == 0) {
      uVar3 = 0;
      puVar7[0xf8b] = 0;
    }
    else {
      uVar3 = func_0x82c96b48(uVar3,puVar7[0xf8a]);
      puVar7[0xf8b] = (int)uVar3;
    }
  }
  else {
    puVar7[0xf8b] = 0;
  }
  puVar7[0xf89] = 0;
  puVar7[0xfb5] = 0;
  iVar9 = func_0x8279d3b0(uVar3);
  if (iVar9 == 0) {
    iVar9 = func_0x8279dd90(0x14,1);
  }
  else {
    iVar9 = func_0x8279cf88(0x138);
  }
  if (iVar9 == 0) {
    DAT_8344ac80 = 0;
  }
  else {
    uVar3 = func_0x82b6e0a8();
    DAT_8344ac80 = (undefined4)uVar3;
    if ((uVar3 & 0xffffffff) != 0) {
      if ((DAT_83574902 == '\x01') || (uVar2 = 0, DAT_83574902 == '\x02')) {
        uVar2 = 1;
      }
      func_0x82b6ea28(uVar3,uVar2,4);
      func_0x82b6e4a0(DAT_8344ac80,0);
    }
  }
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    iVar9 = func_0x8279dd90(4,1);
  }
  else {
    iVar9 = func_0x8279cf88(0x3c);
  }
  if (iVar9 == 0) {
    DAT_83532808 = 0;
  }
  else {
    DAT_83532808 = func_0x82ce5e98();
    if (DAT_83532808 != 0) {
      func_0x82ce5938();
    }
  }
  puVar7[0xf62] = 0;
  puVar7[0xf63] = 0;
  puVar7[0xf64] = 0;
  puVar16 = puVar7 + 0xf64;
  lVar19 = 10;
  do {
    puVar16 = puVar16 + 1;
    *puVar16 = 0;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  if ((DAT_8335c888 & 1) == 0) {
    DAT_8335c888 = DAT_8335c888 | 1;
    func_0x82efb758(0xffffffff8335c884);
    FUN_82efd158(0xffffffff8324b050);
  }
  func_0x82bfcf08(0xffffffff8335c884);
  local_a8 = 3;
  local_a4 = 2;
  local_94 = 4;
  local_90 = 2;
  local_b0 = 0x40000;
  local_a0 = "DrawChara0";
  local_8c = "DrawChara1";
  local_ac = 0x82c32c60;
  lVar19 = 0;
  local_9c = 0x40000;
  puVar17 = &local_b0;
  local_98 = 0x82c32c60;
  puVar16 = puVar7 + 0xf61;
  do {
    iVar9 = func_0x8279d3b0();
    if (iVar9 == 0) {
      uVar3 = func_0x8279dd90(8,1);
    }
    else {
      uVar3 = func_0x8279cf88(0x7c);
    }
    if ((uVar3 & 0xffffffff) == 0) {
      uVar8 = 0;
    }
    else {
      uVar8 = func_0x82c328e8(uVar3,puVar17,lVar19);
    }
    lVar19 = lVar19 + 1;
    puVar16 = puVar16 + 1;
    *puVar16 = uVar8;
    puVar17 = puVar17 + 5;
  } while ((int)lVar19 < 2);
  puVar7[0xf64] = 0;
  puVar16 = puVar7 + 0xf64;
  lVar19 = 10;
  do {
    puVar16 = puVar16 + 1;
    *puVar16 = 0;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  if ((((DAT_83574928 == 0) || (DAT_83574928 == 4)) ||
      ((DAT_83574928 == 10 ||
       (((DAT_83574928 == 3 || (DAT_83574928 == 0xd)) || (DAT_83574928 == 0xc)))))) &&
     ((DAT_8333a0dc != 0 || (DAT_83574928 == 0xd)))) {
    func_0x82baab98();
  }
  puVar7[0xfb6] = 0;
  puVar16 = puVar7 + 0x93;
  lVar19 = 6;
  do {
    puVar16 = puVar16 + 1;
    *puVar16 = 0;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  lVar19 = 6;
  puVar16 = puVar7 + 0x99;
  do {
    puVar16 = puVar16 + 1;
    *puVar16 = 0;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  func_0x82c35070();
  puVar7[1] = 0;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    iVar9 = func_0x8279dd90(4,1);
  }
  else {
    iVar9 = func_0x8279cf88(0x40);
  }
  if (iVar9 == 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = func_0x82bfec90();
  }
  DAT_8344ac50 = (undefined4)uVar4;
  func_0x82c058f0(uVar4,DAT_835748fc);
  puVar7[0x5d] = 0xffffffff;
  puVar7[0x5e] = 0;
  puVar7[0xfb8] = 0xffffffff;
  puVar7[0xfb9] = 0;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    uVar3 = func_0x8279dd90(0x32,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x31c);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = func_0x82ce81d0(uVar3,puVar7);
  }
  puVar7[0xfba] = uVar8;
  puVar7[0xfbb] = 1;
  puVar7[0xe9e] = 0;
  puVar7[0xf87] = 0;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    iVar9 = func_0x8279dd90(1,1);
  }
  else {
    iVar9 = func_0x8279cf88(4);
  }
  if (iVar9 != 0) {
    func_0x82cf2518();
  }
  if (DAT_83576fd0 != 0) {
    func_0x82edc020();
  }
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    *(undefined4 *)(DAT_833c88bc + 0xe8) = 1;
  }
  else {
    *(undefined4 *)(DAT_833c88bc + 0xe8) = 0;
  }
  if (DAT_83574a14 != 0) {
    func_0x82b4dc68();
  }
  return puVar7;
}

