// rea decompile_all
// name: FUN_8224da58
// address: 0x8224da58
// body: available
// range: 0x8224da58-0x8224df77 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_8224da58(undefined8 param_1,longlong param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  undefined8 *puVar12;
  float *pfVar13;
  undefined4 *puVar14;
  int in_r0;
  undefined1 *puVar15;
  longlong lVar16;
  int iVar17;
  longlong lVar18;
  longlong lVar19;
  longlong lVar20;
  double extraout_f1;
  undefined8 in_f31;
  undefined1 in_vs32 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar21 [16];
  undefined1 in_vs50 [16];
  undefined1 in_vs54 [16];
  undefined1 auVar22 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 in_vs63 [16];
  undefined1 auVar23 [16];
  float in_register_00010220;
  float in_register_00010230;
  float in_register_00010234;
  float in_register_00010238;
  float in_vr35;
  float in_register_00010250;
  float in_register_00010254;
  float in_register_00010258;
  float in_vr37;
  float in_register_000102c0;
  float in_register_000102c4;
  float in_register_000102c8;
  float in_vr44;
  float in_register_000102d0;
  float in_register_000102d4;
  float in_register_000102d8;
  float in_vr45;
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  float in_vr46;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_vr48;
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 auStack_130 [7];
  undefined1 uStack_129;
  undefined4 uStack_124;
  float fStack_120;
  undefined1 uStack_119;
  undefined4 uStack_118;
  float afStack_110 [4];
  int aiStack_100 [4];
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined1 auStack_e0 [12];
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  undefined1 auStack_b0 [12];
  undefined4 uStack_a4;
  undefined8 uStack_a0;
  
  puVar15 = (undefined1 *)FUN_82efc8d0();
  uStack_a0 = in_f31;
  uStack_d0 = 0x40c90fdb;
  uStack_cc = 0x40c90fdb;
  uStack_c8 = 0x40c90fdb;
  uStack_c4 = 0;
  aiStack_100[0] = 1;
  aiStack_100[1] = 1;
  aiStack_100[2] = 1;
  aiStack_100[0] = 0;
  _fStack_120 = 0xc0c90fdbc0490fdb;
  uStack_118 = 0;
  iVar17 = 0;
  afStack_110[0] = 0.0;
  afStack_110[1] = 3.1415927;
  afStack_110[2] = 6.2831855;
  fVar1 = 6.2831855;
  fVar2 = 6.2831855;
  fVar3 = 6.2831855;
  do {
    fVar5 = *(float *)((int)&fStack_120 + iVar17);
    fVar6 = *(float *)((int)afStack_110 + iVar17);
    lVar16 = 3;
    lVar18 = param_2;
    do {
      lVar19 = lVar18 + -0x10;
      lVar20 = 4;
      do {
        for (fVar4 = *(float *)((int)lVar19 + 0x10); fVar6 < fVar4; fVar4 = fVar4 - 6.2831855) {
        }
        for (; fVar4 < fVar5; fVar4 = fVar4 + 6.2831855) {
        }
        lVar19 = lVar19 + 0x10;
        *(float *)lVar19 = fVar4;
        lVar20 = lVar20 + -1;
      } while (lVar20 != 0);
      lVar16 = lVar16 + -1;
      lVar18 = lVar18 + 4;
    } while (lVar16 != 0);
    puVar12 = (undefined8 *)param_2;
    uStack_e8 = puVar12[1];
    uStack_f0 = *puVar12;
    altv207_13(in_vs32,in_vs62);
    auVar22 = altv207_13(in_vs32,in_vs61);
    altv207_13(in_vs32,in_vs60);
    in_vs60 = altv207_13(in_vs32,in_vs58);
    fVar5 = in_register_000103c0;
    if (in_register_000103c0 < in_register_000103e0) {
      fVar5 = in_register_000103e0;
    }
    fVar6 = in_register_000103c4;
    if (in_register_000103c4 < in_register_000103e4) {
      fVar6 = in_register_000103e4;
    }
    fVar4 = in_register_000103c8;
    if (in_register_000103c8 < in_register_000103e8) {
      fVar4 = in_register_000103e8;
    }
    fVar10 = in_vr60;
    if (in_vr60 < in_vr62) {
      fVar10 = in_vr62;
    }
    pfVar13 = (float *)((uint)(auStack_e0 + in_r0) & 0xfffffff0);
    *pfVar13 = fVar5;
    pfVar13[1] = fVar6;
    pfVar13[2] = fVar4;
    pfVar13[3] = fVar10;
    in_vs61 = altv207_13(in_vs32,in_vs63);
    altv207_13(in_vs32,in_vs43);
    pfVar13 = (float *)((uint)(auStack_130 + in_r0) & 0xfffffff0);
    *pfVar13 = in_register_000103f0;
    pfVar13[1] = in_register_000103f4;
    pfVar13[2] = in_register_000103f8;
    pfVar13[3] = in_vr63;
    fVar5 = in_register_000103f0;
    if (in_register_000103f0 < in_register_00010390) {
      fVar5 = in_register_00010390;
    }
    fVar6 = in_register_000103f4;
    if (in_register_000103f4 < in_register_00010394) {
      fVar6 = in_register_00010394;
    }
    fVar4 = in_register_000103f8;
    if (in_register_000103f8 < in_register_00010398) {
      fVar4 = in_register_00010398;
    }
    fVar10 = in_vr63;
    if (in_vr63 < in_vr57) {
      fVar10 = in_vr57;
    }
    pfVar13 = (float *)((uint)(auStack_e0 + in_r0) & 0xfffffff0);
    *pfVar13 = fVar5;
    pfVar13[1] = fVar6;
    pfVar13[2] = fVar4;
    pfVar13[3] = fVar10;
    fVar5 = in_register_000103d0;
    if (in_register_000103e0 < in_register_000103d0) {
      fVar5 = in_register_000103e0;
    }
    fVar6 = in_register_000103d4;
    if (in_register_000103e4 < in_register_000103d4) {
      fVar6 = in_register_000103e4;
    }
    fVar4 = in_register_000103d8;
    if (in_register_000103e8 < in_register_000103d8) {
      fVar4 = in_register_000103e8;
    }
    fVar10 = in_vr61;
    if (in_vr62 < in_vr61) {
      fVar10 = in_vr62;
    }
    pfVar13 = (float *)((int)&uStack_d0 + in_r0 & 0xfffffff0);
    *pfVar13 = fVar5;
    pfVar13[1] = fVar6;
    pfVar13[2] = fVar4;
    pfVar13[3] = fVar10;
    auVar23 = altv207_13(in_vs32,in_vs43);
    fVar5 = in_register_000103f0;
    if (in_register_00010390 < in_register_000103f0) {
      fVar5 = in_register_00010390;
    }
    fVar6 = in_register_000103f4;
    if (in_register_00010394 < in_register_000103f4) {
      fVar6 = in_register_00010394;
    }
    fVar4 = in_register_000103f8;
    if (in_register_00010398 < in_register_000103f8) {
      fVar4 = in_register_00010398;
    }
    fVar10 = in_vr63;
    if (in_vr57 < in_vr63) {
      fVar10 = in_vr57;
    }
    pfVar13 = (float *)((int)&uStack_f0 + in_r0 & 0xfffffff0);
    *pfVar13 = in_register_000103f0;
    pfVar13[1] = in_register_000103f4;
    pfVar13[2] = in_register_000103f8;
    pfVar13[3] = in_vr63;
    altv207_13(in_vs32,auVar23);
    fVar7 = in_register_000103f0;
    if (in_register_000103f0 < in_register_00010370) {
      fVar7 = in_register_00010370;
    }
    fVar8 = in_register_000103f4;
    if (in_register_000103f4 < in_register_00010374) {
      fVar8 = in_register_00010374;
    }
    fVar9 = in_register_000103f8;
    if (in_register_000103f8 < in_register_00010378) {
      fVar9 = in_register_00010378;
    }
    fVar11 = in_vr63;
    if (in_vr63 < in_vr55) {
      fVar11 = in_vr55;
    }
    pfVar13 = (float *)((uint)(auStack_130 + in_r0) & 0xfffffff0);
    *pfVar13 = in_register_000103f0;
    pfVar13[1] = in_register_000103f4;
    pfVar13[2] = in_register_000103f8;
    pfVar13[3] = in_vr63;
    pfVar13 = (float *)((uint)(auStack_e0 + in_r0) & 0xfffffff0);
    *pfVar13 = fVar7;
    pfVar13[1] = fVar8;
    pfVar13[2] = fVar9;
    pfVar13[3] = fVar11;
    pfVar13 = (float *)((int)&uStack_d0 + in_r0 & 0xfffffff0);
    *pfVar13 = fVar5;
    pfVar13[1] = fVar6;
    pfVar13[2] = fVar4;
    pfVar13[3] = fVar10;
    uStack_124 = (undefined4)uStack_e8;
    in_vs63 = altv207_13(in_vs32,in_vs42);
    fVar5 = in_register_000103f0;
    if (in_register_00010370 < in_register_000103f0) {
      fVar5 = in_register_00010370;
    }
    fVar6 = in_register_000103f4;
    if (in_register_00010374 < in_register_000103f4) {
      fVar6 = in_register_00010374;
    }
    fVar4 = in_register_000103f8;
    if (in_register_00010378 < in_register_000103f8) {
      fVar4 = in_register_00010378;
    }
    fVar10 = in_vr63;
    if (in_vr55 < in_vr63) {
      fVar10 = in_vr55;
    }
    uStack_d4 = uStack_124;
    in_vs62 = altv207_13(in_vs32,in_vs58);
    pfVar13 = (float *)((uint)(auStack_130 + in_r0) & 0xfffffff0);
    *pfVar13 = in_register_000103e0;
    pfVar13[1] = in_register_000103e4;
    pfVar13[2] = in_register_000103e8;
    pfVar13[3] = in_vr62;
    pfVar13 = (float *)((int)&uStack_d0 + in_r0 & 0xfffffff0);
    *pfVar13 = fVar5;
    pfVar13[1] = fVar6;
    pfVar13[2] = fVar4;
    pfVar13[3] = fVar10;
    pfVar13 = (float *)((int)&uStack_f0 + in_r0 & 0xfffffff0);
    *pfVar13 = in_register_000103f0;
    pfVar13[1] = in_register_000103f4;
    pfVar13[2] = in_register_000103f8;
    pfVar13[3] = in_vr63;
    uStack_c4 = uStack_124;
    auVar23 = altv207_13(in_vs32,in_vs39);
    pfVar13 = (float *)((uint)(auStack_b0 + in_r0) & 0xfffffff0);
    *pfVar13 = in_register_000103e0 - in_register_00010330;
    pfVar13[1] = in_register_000103e4 - in_register_00010334;
    pfVar13[2] = in_register_000103e8 - in_register_00010338;
    pfVar13[3] = in_vr62 - in_vr51;
    uStack_a4 = uStack_124;
    altv207_13(in_vs32,auVar22);
    puVar14 = (undefined4 *)((int)&fStack_c0 + in_r0 & 0xfffffff0);
    *puVar14 = in_register_00010310;
    puVar14[1] = in_register_00010314;
    puVar14[2] = in_register_00010318;
    puVar14[3] = in_vr49;
    if (fStack_c0 < fVar3) {
      fVar3 = fStack_c0;
    }
    if (fStack_bc < fVar2) {
      aiStack_100[1] = aiStack_100[0];
      fVar2 = fStack_bc;
    }
    if (fStack_b8 < fVar1) {
      aiStack_100[2] = aiStack_100[0];
      fVar1 = fStack_b8;
    }
    iVar17 = iVar17 + 4;
    aiStack_100[0] = aiStack_100[0] + 1;
  } while (iVar17 < 0xc);
  lVar18 = 3;
  do {
    iVar17 = *(int *)((int)aiStack_100 + ((int)param_2 - (int)puVar12));
    lVar16 = param_2 + -0x10;
    lVar19 = 4;
    fVar1 = (&fStack_120)[iVar17];
    do {
      for (fVar2 = *(float *)((int)lVar16 + 0x10); afStack_110[iVar17] < fVar2;
          fVar2 = fVar2 - 6.2831855) {
      }
      for (; fVar2 < fVar1; fVar2 = fVar2 + 6.2831855) {
      }
      lVar16 = lVar16 + 0x10;
      *(float *)lVar16 = fVar2;
      lVar19 = lVar19 + -1;
    } while (lVar19 != 0);
    lVar18 = lVar18 + -1;
    param_2 = param_2 + 4;
  } while (lVar18 != 0);
  altv207_13(in_vs32,in_vs62);
  altv207_13(in_vs32,in_vs61);
  auVar21 = altv207_13(in_vs32,in_vs60);
  altv207_13(in_vs32,in_vs42);
  if (in_register_00010300 < in_register_000102c0) {
    in_register_000102c0 = in_register_00010300;
  }
  if (in_register_00010304 < in_register_000102c4) {
    in_register_000102c4 = in_register_00010304;
  }
  if (in_register_00010308 < in_register_000102c8) {
    in_register_000102c8 = in_register_00010308;
  }
  if (in_vr48 < in_vr44) {
    in_vr44 = in_vr48;
  }
  altv207_13(in_vs32,in_vs41);
  if (in_register_000102d0 < in_register_00010300) {
    in_register_000102d0 = in_register_00010300;
  }
  if (in_register_000102d4 < in_register_00010304) {
    in_register_000102d4 = in_register_00010304;
  }
  if (in_register_000102d8 < in_register_00010308) {
    in_register_000102d8 = in_register_00010308;
  }
  if (in_vr45 < in_vr48) {
    in_vr45 = in_vr48;
  }
  pfVar13 = (float *)((uint)(auStack_e0 + in_r0) & 0xfffffff0);
  *pfVar13 = in_register_000102d0;
  pfVar13[1] = in_register_000102d4;
  pfVar13[2] = in_register_000102d8;
  pfVar13[3] = in_vr45;
  pfVar13 = (float *)((int)&uStack_d0 + in_r0 & 0xfffffff0);
  *pfVar13 = in_register_000102c0;
  pfVar13[1] = in_register_000102c4;
  pfVar13[2] = in_register_000102c8;
  pfVar13[3] = in_vr44;
  fVar1 = (float)(1.0 / extraout_f1);
  altv207_13(in_vs32,in_vs61);
  fVar2 = in_register_000103f0;
  if (in_register_000103f0 < in_register_000102f0) {
    fVar2 = in_register_000102f0;
  }
  fVar3 = in_register_000103f4;
  if (in_register_000103f4 < in_register_000102f4) {
    fVar3 = in_register_000102f4;
  }
  fVar5 = in_register_000103f8;
  if (in_register_000103f8 < in_register_000102f8) {
    fVar5 = in_register_000102f8;
  }
  fVar6 = in_vr63;
  if (in_vr63 < in_vr47) {
    fVar6 = in_vr47;
  }
  pfVar13 = (float *)((uint)(auStack_130 + in_r0) & 0xfffffff0);
  *pfVar13 = in_register_000103f0;
  pfVar13[1] = in_register_000103f4;
  pfVar13[2] = in_register_000103f8;
  pfVar13[3] = in_vr63;
  altv207_13(in_vs32,auVar22);
  fVar4 = in_register_000103f0;
  if (in_register_000102f0 < in_register_000103f0) {
    fVar4 = in_register_000102f0;
  }
  fVar10 = in_register_000103f4;
  if (in_register_000102f4 < in_register_000103f4) {
    fVar10 = in_register_000102f4;
  }
  fVar7 = in_register_000103f8;
  if (in_register_000102f8 < in_register_000103f8) {
    fVar7 = in_register_000102f8;
  }
  fVar8 = in_vr63;
  if (in_vr47 < in_vr63) {
    fVar8 = in_vr47;
  }
  pfVar13 = (float *)((int)&uStack_f0 + in_r0 & 0xfffffff0);
  *pfVar13 = in_register_000103f0;
  pfVar13[1] = in_register_000103f4;
  pfVar13[2] = in_register_000103f8;
  pfVar13[3] = in_vr63;
  pfVar13 = (float *)((uint)(auStack_e0 + in_r0) & 0xfffffff0);
  *pfVar13 = fVar2;
  pfVar13[1] = fVar3;
  pfVar13[2] = fVar5;
  pfVar13[3] = fVar6;
  pfVar13 = (float *)((int)&uStack_d0 + in_r0 & 0xfffffff0);
  *pfVar13 = fVar4;
  pfVar13[1] = fVar10;
  pfVar13[2] = fVar7;
  pfVar13[3] = fVar8;
  altv207_13(in_vs32,in_vs54);
  fVar2 = in_register_000103f0;
  if (in_register_000103f0 < in_register_000102e0) {
    fVar2 = in_register_000102e0;
  }
  fVar3 = in_register_000103f4;
  if (in_register_000103f4 < in_register_000102e4) {
    fVar3 = in_register_000102e4;
  }
  fVar5 = in_register_000103f8;
  if (in_register_000103f8 < in_register_000102e8) {
    fVar5 = in_register_000102e8;
  }
  fVar6 = in_vr63;
  if (in_vr63 < in_vr46) {
    fVar6 = in_vr46;
  }
  pfVar13 = (float *)((uint)(auStack_130 + in_r0) & 0xfffffff0);
  *pfVar13 = in_register_000103f0;
  pfVar13[1] = in_register_000103f4;
  pfVar13[2] = in_register_000103f8;
  pfVar13[3] = in_vr63;
  altv207_13(in_vs32,auVar23);
  fVar4 = in_register_000103e0;
  if (in_register_000102e0 < in_register_000103e0) {
    fVar4 = in_register_000102e0;
  }
  fVar10 = in_register_000103e4;
  if (in_register_000102e4 < in_register_000103e4) {
    fVar10 = in_register_000102e4;
  }
  fVar7 = in_register_000103e8;
  if (in_register_000102e8 < in_register_000103e8) {
    fVar7 = in_register_000102e8;
  }
  fVar8 = in_vr62;
  if (in_vr46 < in_vr62) {
    fVar8 = in_vr46;
  }
  pfVar13 = (float *)((int)&uStack_f0 + in_r0 & 0xfffffff0);
  *pfVar13 = in_register_000103e0;
  pfVar13[1] = in_register_000103e4;
  pfVar13[2] = in_register_000103e8;
  pfVar13[3] = in_vr62;
  pfVar13 = (float *)((int)&uStack_d0 + in_r0 & 0xfffffff0);
  *pfVar13 = fVar4;
  pfVar13[1] = fVar10;
  pfVar13[2] = fVar7;
  pfVar13[3] = fVar8;
  altv207_13(in_vs32,in_vs50);
  pfVar13 = (float *)((uint)(auStack_e0 + in_r0) & 0xfffffff0);
  *pfVar13 = fVar2;
  pfVar13[1] = fVar3;
  pfVar13[2] = fVar5;
  pfVar13[3] = fVar6;
  altv207_13(in_vs32,auVar21);
  pfVar13 = (float *)((uint)(auStack_130 + in_r0) & 0xfffffff0);
  *pfVar13 = in_register_000103f0;
  pfVar13[1] = in_register_000103f4;
  pfVar13[2] = in_register_000103f8;
  pfVar13[3] = in_vr63;
  pfVar13 = (float *)((uint)(auStack_b0 + in_r0) & 0xfffffff0);
  *pfVar13 = in_register_000103f0 + in_register_00010250;
  pfVar13[1] = in_register_000103f4 + in_register_00010254;
  pfVar13[2] = in_register_000103f8 + in_register_00010258;
  pfVar13[3] = in_vr63 + in_vr37;
  altv207_13(in_vs32,in_vs39);
  altv300_21(in_vs32,in_vs40);
  pfVar13 = (float *)((int)&fStack_c0 + in_r0 & 0xfffffff0);
  *pfVar13 = in_register_00010230 * in_register_00010220;
  pfVar13[1] = in_register_00010234 * in_register_00010220;
  pfVar13[2] = in_register_00010238 * in_register_00010220;
  pfVar13[3] = in_vr35 * in_register_00010220;
  uStack_129 = (undefined1)(int)(fStack_c0 * fVar1 * 127.0);
  *puVar15 = uStack_129;
  uStack_129 = (undefined1)(int)(fStack_bc * fVar1 * 127.0);
  uStack_119 = (undefined1)(int)(fStack_b8 * fVar1 * 127.0);
  puVar15[5] = uStack_129;
  puVar15[10] = uStack_119;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

