// rea decompile_all
// name: FUN_82b78060
// address: 0x82b78060
// body: available
// range: 0x82b78060-0x82b78727 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82b78060(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined8 *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  int iVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  longlong lVar16;
  float *pfVar17;
  longlong lVar18;
  double dVar19;
  double dVar20;
  
  puVar1 = (undefined4 *)FUN_82efc8e0();
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  func_0x82d61488(puVar1 + 4);
  puVar1[0x48] = 0;
  puVar1[0x49] = 0;
  puVar1[0x58] = 0;
  puVar1[0x59] = 0;
  puVar1[0x5a] = 0;
  puVar1[0x5f] = 0;
  puVar1[0x60] = 0;
  puVar1[0x68] = 0;
  puVar1[0x69] = 0;
  func_0x8224b0d0(puVar1 + 0x61);
  puVar1[0x6a] = 0;
  puVar1[0x6d] = 1;
  puVar1[0x6e] = 0;
  func_0x8275d778(puVar1 + 0x70);
  puVar1[0x178] = 0;
  func_0x82d61078(puVar1 + 0x17c);
  puVar8 = puVar1 + 0x59a;
  puVar1[0x588] = 0;
  lVar16 = 0x5db;
  puVar1[0x594] = 0;
  puVar1[0x595] = 0;
  puVar1[0x596] = 0;
  puVar1[0x597] = 0;
  puVar1[0x598] = 0;
  puVar1[0x599] = 0;
  puVar9 = puVar8;
  do {
    func_0x82d54ec8(puVar9);
    lVar16 = lVar16 + -1;
    puVar9 = puVar9 + 0xc;
  } while (-1 < lVar16);
  puVar14 = puVar1 + 0xc6fb;
  lVar16 = 0x77;
  puVar1[0xc6fa] = 0;
  puVar9 = puVar14;
  do {
    func_0x82d55c28(puVar9);
    lVar16 = lVar16 + -1;
    puVar9 = puVar9 + 0x11;
  } while (-1 < lVar16);
  puVar15 = puVar1 + 0xd867;
  lVar16 = 0xf;
  puVar1[0xd866] = 0;
  puVar9 = puVar15;
  do {
    func_0x82d54ec8(puVar9);
    lVar16 = lVar16 + -1;
    puVar9 = puVar9 + 0xc;
  } while (-1 < lVar16);
  puVar1[0xd929] = 0;
  func_0x82d568d8(puVar1 + 0xd98e);
  puVar1[0xd9f3] = 0;
  FUN_82b713f0(puVar1 + 0xda08);
  puVar11 = puVar1 + 0xda9c;
  lVar16 = 1;
  puVar1[0xda98] = 0;
  puVar9 = puVar11;
  do {
    func_0x82c49180(puVar9);
    lVar16 = lVar16 + -1;
    puVar9 = puVar9 + 0x40;
  } while (-1 < lVar16);
  puVar12 = puVar1 + 0xdb20;
  lVar16 = 1;
  puVar1[0xdb1c] = 0;
  puVar9 = puVar12;
  do {
    func_0x82c49180(puVar9);
    lVar16 = lVar16 + -1;
    puVar9 = puVar9 + 0x40;
  } while (-1 < lVar16);
  puVar1[0x10e4e] = 0;
  puVar1[0x10e4f] = 0;
  puVar1[0x10e50] = 0;
  dVar20 = 0.0;
  puVar1[0x10e51] = 0;
  puVar1[0x10e58] = 0;
  puVar1[0x10e52] = 100;
  puVar1[0x10e4d] = 0;
  puVar1[0x10e59] = 0;
  DAT_8344ac84 = puVar1;
  func_0x822f1728(puVar1 + 4);
  func_0x8275d0b0(puVar1 + 0x70);
  dVar19 = 1.0;
  puVar1[0x16c] = 0x3f800000;
  puVar1[0x16d] = 0x3f800000;
  puVar1[0x16e] = 0x3f800000;
  puVar1[0x16f] = 0x3f800000;
  puVar1[0x170] = 0x3f800000;
  puVar1[0x171] = 0x3f800000;
  puVar1[0x172] = 0x3f800000;
  puVar1[0x173] = 0x3f800000;
  puVar1[0x174] = 0x3f800000;
  puVar1[0x175] = 0x3f800000;
  puVar1[0x176] = 0x3f800000;
  puVar1[0x177] = 0x3f800000;
  puVar1[0x4c] = 0x3f800000;
  puVar1[0x4d] = 0x3f800000;
  puVar1[0x4e] = 0x3f800000;
  puVar1[0x4f] = 0x3f800000;
  puVar1[0x50] = (float)dVar20;
  puVar1[0x51] = (float)dVar20;
  puVar1[0x52] = (float)dVar20;
  puVar1[0x53] = (float)dVar20;
  puVar1[0x54] = (float)dVar20;
  puVar1[0x55] = (float)dVar20;
  puVar1[0x56] = (float)dVar20;
  puVar1[0x57] = (float)dVar20;
  FUN_82d61280(puVar1 + 0x17c);
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    iVar2 = func_0x8279dd90(2,1);
  }
  else {
    iVar2 = func_0x8279cf88(0x20);
  }
  if (iVar2 == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x82d5e950();
  }
  iVar2 = puVar1[0x588];
  if (iVar2 != 0) {
    func_0x82d5e9a0(iVar2);
    func_0x8279dfd0(iVar2,1);
  }
  puVar1[0x588] = uVar3;
  puVar1[0x58e] = (float)dVar20;
  puVar1[0x58d] = (float)dVar20;
  puVar1[0x58c] = (float)dVar20;
  puVar1[0x58f] = (float)dVar19;
  puVar1[0x592] = (float)dVar20;
  puVar9 = puVar1 + 0xc11b;
  puVar1[0x591] = (float)dVar20;
  puVar13 = puVar1 + 0x4bec;
  puVar1[0x590] = (float)dVar20;
  pfVar17 = (float *)(puVar1 + 0xdba7);
  puVar1[0x593] = (float)dVar19;
  puVar1[0x5b] = 0;
  puVar1[0x5c] = 0;
  lVar16 = 0x5dc;
  puVar1[0x5d] = 0;
  puVar1[0x5e] = 0;
  puVar1[0x6b] = 0;
  puVar1[0x6c] = 0;
  do {
    func_0x82d54e88(puVar8);
    puVar7 = (undefined8 *)(puVar13 + -2);
    lVar18 = 10;
    do {
      puVar7 = puVar7 + 1;
      *puVar7 = 0;
      lVar18 = lVar18 + -1;
    } while (lVar18 != 0);
    puVar9 = puVar9 + 1;
    *puVar9 = 0xffffffff;
    pfVar17[3] = (float)dVar20;
    pfVar17[4] = (float)dVar20;
    pfVar17[1] = 0.0;
    pfVar17[5] = (float)dVar20;
    pfVar17[2] = -NAN;
    pfVar17[6] = (float)dVar20;
    lVar16 = lVar16 + -1;
    pfVar17[7] = (float)dVar20;
    puVar8 = puVar8 + 0xc;
    pfVar17 = pfVar17 + 8;
    *pfVar17 = (float)dVar20;
    puVar13 = puVar13 + 0x14;
  } while (lVar16 != 0);
  puVar9 = puVar1 + 0xcef4;
  pfVar17 = (float *)(puVar1 + 0x10a87);
  *(undefined8 *)(puVar1 + 0xc6f8) = 0;
  lVar16 = 0x78;
  do {
    func_0x82d553d0(puVar14);
    puVar7 = (undefined8 *)(puVar9 + -2);
    lVar18 = 10;
    do {
      puVar7 = puVar7 + 1;
      *puVar7 = 0;
      lVar18 = lVar18 + -1;
    } while (lVar18 != 0);
    pfVar17[3] = (float)dVar20;
    pfVar17[1] = 0.0;
    pfVar17[4] = (float)dVar20;
    pfVar17[2] = -NAN;
    pfVar17[5] = (float)dVar20;
    lVar16 = lVar16 + -1;
    pfVar17[6] = (float)dVar20;
    puVar9 = puVar9 + 0x14;
    pfVar17[7] = (float)dVar20;
    puVar14 = puVar14 + 0x11;
    pfVar17 = pfVar17 + 8;
    *pfVar17 = (float)dVar20;
  } while (lVar16 != 0);
  puVar9 = puVar1 + 0xd853;
  lVar16 = 0x10;
  do {
    puVar9 = puVar9 + 1;
    *puVar9 = 1;
    lVar16 = lVar16 + -1;
  } while (lVar16 != 0);
  lVar16 = 0x10;
  *(undefined8 *)(puVar1 + 0xd864) = 0;
  do {
    func_0x82d54e88(puVar15);
    lVar16 = lVar16 + -1;
    puVar15 = puVar15 + 0xc;
  } while (lVar16 != 0);
  puVar9 = puVar1 + 0xd93d;
  lVar16 = 0x14;
  puVar1[0xd927] = 0;
  puVar1[0xd928] = 0;
  puVar8 = puVar1 + 0xd951;
  do {
    puVar9[-0x13] = 0;
    puVar9 = puVar9 + 1;
    *puVar9 = 0;
    puVar8[1] = 0xffffffff;
    puVar8[2] = 0;
    puVar8 = puVar8 + 3;
    *puVar8 = 0;
    lVar16 = lVar16 + -1;
  } while (lVar16 != 0);
  puVar9 = puVar1 + 0xd9a2;
  puVar8 = puVar1 + 0xd9b6;
  lVar16 = 0x14;
  do {
    puVar9[-0x13] = 0;
    puVar9 = puVar9 + 1;
    *puVar9 = 0;
    puVar8[1] = 0xffffffff;
    puVar8[2] = 0;
    puVar8 = puVar8 + 3;
    *puVar8 = 0;
    lVar16 = lVar16 + -1;
  } while (lVar16 != 0);
  puVar9 = puVar1 + 0xd9f3;
  lVar16 = 0x14;
  do {
    puVar9 = puVar9 + 1;
    *puVar9 = 0;
    lVar16 = lVar16 + -1;
  } while (lVar16 != 0);
  func_0x82c49250(puVar11);
  func_0x82c49250(puVar1 + 0xdadc);
  func_0x82c49250(puVar12);
  func_0x82c49250(puVar1 + 0xdb60);
  iVar2 = 0x11a12;
  iVar5 = 0;
  puVar1[0x10e56] = (float)dVar20;
  iVar4 = 0x10e5a;
  puVar1[0x10e55] = (float)dVar20;
  puVar1[0x10e54] = (float)dVar20;
  puVar1[0x10e57] = (float)dVar19;
  do {
    iVar10 = 0;
    lVar16 = 0x5dc;
    do {
      iVar6 = iVar4 + iVar10;
      iVar10 = iVar10 + 1;
      *(undefined2 *)(puVar1 + iVar6) = 0xffff;
      *(undefined2 *)((int)(puVar1 + iVar6) + 2) = 0;
      lVar16 = lVar16 + -1;
    } while (lVar16 != 0);
    iVar10 = 0;
    lVar16 = 0x10;
    do {
      iVar6 = iVar2 + iVar10;
      iVar10 = iVar10 + 1;
      *(undefined2 *)(puVar1 + iVar6) = 0xffff;
      *(undefined2 *)((int)(puVar1 + iVar6) + 2) = 0;
      lVar16 = lVar16 + -1;
    } while (lVar16 != 0);
    iVar10 = 0;
    lVar16 = 0x78;
    do {
      iVar6 = iVar5 + iVar10;
      iVar10 = iVar10 + 1;
      puVar9 = puVar1 + iVar6 * 3;
      *(undefined2 *)(puVar9 + 0x11a32) = 0xffff;
      *(undefined2 *)((int)puVar9 + 0x468ca) = 0;
      *(undefined2 *)(puVar9 + 0x11a33) = 0xffff;
      *(undefined2 *)((int)puVar9 + 0x468ce) = 0;
      *(undefined2 *)(puVar9 + 0x11a34) = 0;
      *(undefined2 *)((int)puVar9 + 0x468d2) = 0;
      lVar16 = lVar16 + -1;
    } while (lVar16 != 0);
    iVar4 = iVar4 + 0x5dc;
    iVar2 = iVar2 + 0x10;
    iVar5 = iVar5 + 0x78;
  } while (iVar4 < 0x11a12);
  puVar1[0xdba0] = 0;
  puVar1[0xdba1] = 0;
  puVar1[0xdba2] = 0;
  puVar1[0xdba3] = 0;
  puVar1[0xdba4] = 0;
  puVar1[0xdba5] = 0;
  puVar1[0xdba6] = 0;
  puVar1[0xdba7] = 0;
  puVar1[0x10e48] = 0;
  puVar1[0x10e49] = puVar11;
  puVar1[0x10e4a] = puVar1 + 0xdadc;
  puVar1[0x10e4b] = puVar12;
  puVar1[0x10e4c] = puVar1 + 0xdb60;
  puVar1[0x10e4d] = puVar1 + 0xda08;
  puVar1[0x11d02] = 0;
  puVar1[0x11d03] = 0;
  FUN_82efca20(puVar1 + 0x11d04,0,0x80);
  return puVar1;
}

