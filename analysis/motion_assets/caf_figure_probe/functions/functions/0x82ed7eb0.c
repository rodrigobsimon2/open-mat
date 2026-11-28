// rea decompile_all
// name: FUN_82ed7eb0
// address: 0x82ed7eb0
// body: available
// range: 0x82ed7eb0-0x82ed98ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ed7eb0(void)

{
  undefined8 uVar1;
  int iVar6;
  ulonglong uVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  int iVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  undefined8 uVar5;
  float *pfVar11;
  longlong lVar12;
  longlong lVar13;
  double dVar14;
  undefined1 auStack_70 [112];
  
  FUN_82efc8f8();
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(6);
  iVar7 = DAT_835749c4;
  if (DAT_835749c4 != 0) {
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ed3c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      DAT_835749a8 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ed30,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar4 = func_0x82220188(0x1c);
      if ((uVar4 & 0xffffffff) == 0) {
        DAT_835749b4 = 0;
      }
      else {
        uVar3 = func_0x82249e18(uVar2);
        DAT_835749b4 = func_0x827a8198(uVar4,uVar3,0);
      }
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ed24,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar4 = func_0x82220188(0x1c);
      if ((uVar4 & 0xffffffff) == 0) {
        DAT_835749b8 = 0;
      }
      else {
        uVar3 = func_0x82249e18(uVar2);
        DAT_835749b8 = func_0x827a8198(uVar4,uVar3,0);
      }
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ed18,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar4 = func_0x82220188(0x1c);
      if ((uVar4 & 0xffffffff) == 0) {
        DAT_835749bc = 0;
      }
      else {
        uVar3 = func_0x82249e18(uVar2);
        DAT_835749bc = func_0x827a8198(uVar4,uVar3,0);
      }
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ed0c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar4 = func_0x82220188(0x1c);
      if ((uVar4 & 0xffffffff) == 0) {
        DAT_835749c0 = 0;
      }
      else {
        uVar3 = func_0x82249e18(uVar2);
        DAT_835749c0 = func_0x827a8198(uVar4,uVar3,0);
      }
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ed04,auStack_70);
    if ((iVar6 != 0) && (iVar7 = func_0x8224c598(iVar7,auStack_70,0), iVar7 != 0)) {
      DAT_83574a18 = func_0x82249e18();
      DAT_83574a1c = *(uint *)(iVar7 + 0x10) >> 3;
      func_0x8224bc88(DAT_835749c4,iVar7);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ecf4,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      DAT_83574a20 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ece8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      DAT_83574a24 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ecd8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x82220188(0x9f4);
      if (iVar7 == 0) {
        DAT_83574a28 = 0;
      }
      else {
        DAT_83574a28 = func_0x827edc30();
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x827edc68(DAT_83574a28,uVar3);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ecc8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      DAT_83574a30 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ecb8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x82220188(0x358);
      if (iVar7 == 0) {
        DAT_83574a2c = 0;
      }
      else {
        DAT_83574a2c = func_0x82e778e0();
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x82e77918(DAT_83574a2c,uVar3);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eca8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      DAT_83574a34 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec98,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      DAT_83574a38 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec88,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      uVar4 = func_0x82220188(0x14);
      if ((uVar4 & 0xffffffff) == 0) {
        DAT_83574a40 = 0;
      }
      else {
        DAT_83574a40 = func_0x82ef8330(uVar4,uVar3);
      }
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec7c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      uVar4 = func_0x82220188(0x98d0);
      if ((uVar4 & 0xffffffff) == 0) {
        DAT_83574a3c = 0;
      }
      else {
        DAT_83574a3c = func_0x8290fec8(uVar4,uVar3);
      }
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec70,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      func_0x8290e588(DAT_83574a3c,uVar3);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec60,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      func_0x8290e588((ulonglong)DAT_83574a3c + 8,uVar3);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec50,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      DAT_833444fc = func_0x82249e18();
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec40,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      DAT_83344504 = func_0x82249e18();
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec30,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      DAT_8334450c = func_0x82249e18();
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec24,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      func_0x82ed4698();
      puVar9 = DAT_83576fdc;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      puVar9[1] = uVar8;
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec18,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      DAT_83576fcc = (undefined4 *)func_0x82220188(4);
      uVar8 = func_0x82249e18(uVar2);
      *DAT_83576fcc = uVar8;
      func_0x8224bc88(DAT_835749c4,uVar2);
      func_0x82ed45b8();
      func_0x82ee75c8(DAT_83576fd0);
      lVar12 = 5;
      pfVar11 = (float *)0x8333a194;
      do {
        dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,lVar12 + -1);
        pfVar11[-7] = (float)dVar14;
        dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,lVar12);
        lVar12 = lVar12 + 2;
        pfVar11 = pfVar11 + 1;
        *pfVar11 = (float)dVar14;
      } while ((int)lVar12 < 0x15);
      dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,0x16);
      DAT_8333a1b8 = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,0x17);
      DAT_8333a1c4 = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,0x19);
      DAT_8333a1bc = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,0x1a);
      DAT_8333a1c8 = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,0x1c);
      DAT_8333a1c0 = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,0x1d);
      DAT_8333a1cc = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,0x1e);
      DAT_8333a1d0 = (float)dVar14;
      lVar13 = 0x40f;
      lVar12 = 7;
      pfVar11 = (float *)0x8333a1ec;
      do {
        dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,lVar13 + -7);
        pfVar11[-6] = (float)dVar14;
        dVar14 = (double)func_0x82edbfd8(DAT_83576fd0,lVar13);
        pfVar11 = pfVar11 + 1;
        *pfVar11 = (float)dVar14;
        lVar12 = lVar12 + -1;
        lVar13 = lVar13 + 1;
      } while (lVar12 != 0);
      DAT_8333a834 = func_0x82edbf90(DAT_83576fd0,0xf8);
      DAT_8333a838 = func_0x82edbf90(DAT_83576fd0,0xf9);
      DAT_8333ab49 = func_0x82edbf90(DAT_83576fd0,0x3fc);
      DAT_8333ab5e = func_0x82edbf90(DAT_83576fd0,0x3fd);
      DAT_8333ab65 = func_0x82edbf90(DAT_83576fd0,0x3fe);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec0c,auStack_70);
    if ((iVar6 != 0) && (iVar7 = func_0x8224c598(iVar7,auStack_70,0), iVar7 != 0)) {
      lVar12 = func_0x82249e18();
      func_0x82eceea8(0xffffffff8333aaa8,lVar12 + 4);
      func_0x82eceea8(0xffffffff8333aad9,lVar12 + 0x2e);
      func_0x82eceea8(0xffffffff8333ab0a,lVar12 + 0x58);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ec00,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        DAT_83577c00 = func_0x8279dd90(1,1);
      }
      else {
        DAT_83577c00 = func_0x8279cf88(4);
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x82a77650(DAT_83577c00,uVar3);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ebf4,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        DAT_83577c04 = func_0x8279dd90(1,1);
      }
      else {
        DAT_83577c04 = func_0x8279cf88(4);
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x82a77650(DAT_83577c04,uVar3);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ebe8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        puVar9 = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        puVar9 = (undefined4 *)func_0x8279cf88(8);
      }
      if (puVar9 == (undefined4 *)0x0) {
        puVar9 = (undefined4 *)0x0;
      }
      else {
        *puVar9 = 0;
        puVar9[1] = 0;
      }
      DAT_83576fe8 = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ebe0,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        puVar9 = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        puVar9 = (undefined4 *)func_0x8279cf88(4);
      }
      if (puVar9 == (undefined4 *)0x0) {
        puVar9 = (undefined4 *)0x0;
      }
      else {
        *puVar9 = 0;
      }
      DAT_83576fec = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ebd4,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        puVar9 = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        puVar9 = (undefined4 *)func_0x8279cf88(8);
      }
      if (puVar9 == (undefined4 *)0x0) {
        puVar9 = (undefined4 *)0x0;
      }
      else {
        *puVar9 = 0;
        puVar9[1] = 0;
      }
      DAT_83576fe0 = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      puVar9[1] = uVar8;
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ebc8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        puVar9 = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        puVar9 = (undefined4 *)func_0x8279cf88(0xc);
      }
      if (puVar9 == (undefined4 *)0x0) {
        DAT_83574a58 = (undefined4 *)0x0;
      }
      else {
        puVar10 = (undefined4 *)func_0x82249e18(uVar2);
        puVar9[1] = 0;
        puVar9[2] = 0;
        *puVar9 = puVar10;
        puVar9[2] = *puVar10;
        puVar9[1] = puVar10 + 1;
        DAT_83574a58 = puVar9;
      }
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215ebbc,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(1,1);
      }
      else {
        iVar7 = func_0x8279cf88(0xc);
      }
      if (iVar7 == 0) {
        DAT_83574a7c = 0;
      }
      else {
        DAT_83574a7c = func_0x82bcc838();
        if (DAT_83574a7c != 0) {
          uVar3 = func_0x82249e18(uVar2);
          func_0x82bcc850(DAT_83574a7c,uVar3);
        }
      }
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eba4,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(1,1);
      }
      else {
        iVar7 = func_0x8279cf88(4);
      }
      if (iVar7 == 0) {
        DAT_83575e8c = 0;
      }
      else {
        DAT_83575e8c = func_0x82efb758();
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x82a77650(DAT_83575e8c,uVar3);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eb94,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      DAT_83575e80 = func_0x82249e18();
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eb88,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      DAT_83575e84 = func_0x82249e18();
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eb78,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      FUN_82efcac0(0xffffffff8333ac80,uVar3,0x2e0);
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        puVar9 = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        puVar9 = (undefined4 *)func_0x8279cf88(4);
      }
      if (puVar9 == (undefined4 *)0x0) {
        puVar9 = (undefined4 *)0x0;
      }
      else {
        *puVar9 = 0;
      }
      DAT_83576ff0 = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eb6c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(1,1);
      }
      else {
        iVar7 = func_0x8279cf88(4);
      }
      if (iVar7 == 0) {
        puVar9 = (undefined4 *)0x0;
      }
      else {
        puVar9 = (undefined4 *)func_0x82efb758();
      }
      DAT_834501d4 = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eb5c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        DAT_83577bb0 = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        DAT_83577bb0 = (undefined4 *)func_0x8279cf88(8);
      }
      if (DAT_83577bb0 == (undefined4 *)0x0) {
        DAT_83577bb0 = (undefined4 *)0x0;
      }
      else {
        DAT_83577bb0[1] = 0;
        *DAT_83577bb0 = &DAT_820103e0;
      }
      uVar8 = func_0x82249e18(uVar2);
      DAT_83577bb0[1] = uVar8;
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eb4c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(1,1);
      }
      else {
        iVar7 = func_0x8279cf88(8);
      }
      if (iVar7 == 0) {
        DAT_83577c08 = 0;
      }
      else {
        DAT_83577c08 = func_0x82efb710();
      }
      uVar8 = func_0x82249e18(uVar2);
      *(undefined4 *)(DAT_83577c08 + 4) = uVar8;
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eb3c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        DAT_83577bac = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        DAT_83577bac = (undefined4 *)func_0x8279cf88(0xc);
      }
      if (DAT_83577bac == (undefined4 *)0x0) {
        DAT_83577bac = (undefined4 *)0x0;
      }
      else {
        DAT_83577bac[1] = 0;
        DAT_83577bac[2] = 0;
        *DAT_83577bac = &DAT_820103e0;
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x82ef45a0(DAT_83577bac,uVar3);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eb30,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        DAT_83577ba8 = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        DAT_83577ba8 = (undefined4 *)func_0x8279cf88(8);
      }
      if (DAT_83577ba8 == (undefined4 *)0x0) {
        DAT_83577ba8 = (undefined4 *)0x0;
      }
      else {
        DAT_83577ba8[1] = 0;
        *DAT_83577ba8 = &DAT_820103e0;
      }
      uVar8 = func_0x82249e18(uVar2);
      DAT_83577ba8[1] = uVar8;
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eb20,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        puVar9 = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        puVar9 = (undefined4 *)func_0x8279cf88(4);
      }
      if (puVar9 == (undefined4 *)0x0) {
        puVar9 = (undefined4 *)0x0;
      }
      else {
        *puVar9 = 0;
      }
      DAT_83577000 = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eb14,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(0xc2,1);
      }
      else {
        iVar7 = func_0x8279cf88(0xc20);
      }
      if (iVar7 == 0) {
        DAT_83577bb4 = 0;
      }
      else {
        DAT_83577bb4 = func_0x82ef8aa0();
      }
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        uVar4 = func_0x8279dd90(2,1);
      }
      else {
        uVar4 = func_0x8279cf88(0x1c);
      }
      if ((uVar4 & 0xffffffff) != 0) {
        uVar3 = func_0x82249e18(uVar2);
        uVar4 = func_0x827a8198(uVar4,uVar3,0);
        if ((uVar4 & 0xffffffff) != 0) {
          func_0x82ef8b18(DAT_83577bb4,uVar4);
        }
      }
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eb04,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(4,1);
      }
      else {
        iVar7 = func_0x8279cf88(0x40);
      }
      if (iVar7 == 0) {
        uVar3 = 0;
      }
      else {
        uVar3 = func_0x82c59db0();
      }
      DAT_834501d0 = (undefined4)uVar3;
      uVar5 = func_0x82249e18(uVar2);
      func_0x82c59e08(uVar3,uVar5);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = DAT_835749c4;
    iVar6 = func_0x8224a5b8(DAT_835749c4,0xffffffff8215eaf4,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(9,1);
      }
      else {
        iVar7 = func_0x8279cf88(0x90);
      }
      if (iVar7 == 0) {
        uVar3 = 0;
      }
      else {
        uVar3 = func_0x82e36210();
      }
      DAT_835338b0 = (undefined4)uVar3;
      uVar5 = func_0x82249e18(uVar2);
      func_0x82e35f90(uVar3,uVar5);
      func_0x8224bc88(DAT_835749c4,uVar2);
    }
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      iVar7 = func_0x8279dd90(5,1);
    }
    else {
      iVar7 = func_0x8279cf88(0x4c);
    }
    if (iVar7 == 0) {
      DAT_835329a4 = (int *)0x0;
    }
    else {
      DAT_835329a4 = (int *)func_0x82d54b70();
      if (DAT_835329a4 != (int *)0x0) {
        (**(code **)(*DAT_835329a4 + 0x10))();
      }
    }
    func_0x8225cc58(0xffffffff835769e8);
    func_0x82ed7cc8(0);
    if (DAT_8335d5a8 == 0) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(0xba,1);
      }
      else {
        iVar7 = func_0x8279cf88(0xba0);
      }
      if (iVar7 == 0) {
        DAT_8335d5a8 = 0;
      }
      else {
        DAT_8335d5a8 = func_0x82315518();
      }
    }
    if (DAT_834501cc == 0) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(0x5e,1);
      }
      else {
        iVar7 = func_0x8279cf88(0x5d4);
      }
      if (iVar7 == 0) {
        DAT_834501cc = 0;
      }
      else {
        DAT_834501cc = func_0x82c552e8();
      }
    }
    if (DAT_8344ac4c == 0) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(0xb,1);
      }
      else {
        iVar7 = func_0x8279cf88(0xa8);
      }
      if (iVar7 != 0) {
        DAT_8344ac4c = func_0x82b438f0();
        func_0x8279d358(uVar1);
        return;
      }
      DAT_8344ac4c = 0;
    }
  }
  func_0x8279d358(uVar1);
  return;
}

