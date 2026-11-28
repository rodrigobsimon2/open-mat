// rea decompile_all
// name: entry
// address: 0x82ed7eb0
// body: available
// range: 0x82ed7eb0-0x82ed98ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b2ffc99cd857641e4be70507d6c9ce7fb0419768d7c6726210c74a5f7369d58b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ed9890 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ed98a8 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sys_loader2_probe/seeds.tsv (sha256 b62e609b3311080778ca4784e8bcffea6ecace293bf10db5c69bb34abcd4a407: 1 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 0 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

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
  iVar7 = iRam835749c4;
  if (iRam835749c4 != 0) {
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ed3c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      uRam835749a8 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ed30,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar4 = func_0x82220188(0x1c);
      if ((uVar4 & 0xffffffff) == 0) {
        uRam835749b4 = 0;
      }
      else {
        uVar3 = func_0x82249e18(uVar2);
        uRam835749b4 = func_0x827a8198(uVar4,uVar3,0);
      }
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ed24,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar4 = func_0x82220188(0x1c);
      if ((uVar4 & 0xffffffff) == 0) {
        uRam835749b8 = 0;
      }
      else {
        uVar3 = func_0x82249e18(uVar2);
        uRam835749b8 = func_0x827a8198(uVar4,uVar3,0);
      }
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ed18,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar4 = func_0x82220188(0x1c);
      if ((uVar4 & 0xffffffff) == 0) {
        uRam835749bc = 0;
      }
      else {
        uVar3 = func_0x82249e18(uVar2);
        uRam835749bc = func_0x827a8198(uVar4,uVar3,0);
      }
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ed0c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar4 = func_0x82220188(0x1c);
      if ((uVar4 & 0xffffffff) == 0) {
        uRam835749c0 = 0;
      }
      else {
        uVar3 = func_0x82249e18(uVar2);
        uRam835749c0 = func_0x827a8198(uVar4,uVar3,0);
      }
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ed04,auStack_70);
    if ((iVar6 != 0) && (iVar7 = func_0x8224c598(iVar7,auStack_70,0), iVar7 != 0)) {
      uRam83574a18 = func_0x82249e18();
      uRam83574a1c = *(uint *)(iVar7 + 0x10) >> 3;
      func_0x8224bc88(iRam835749c4,iVar7);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ecf4,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      uRam83574a20 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ece8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      uRam83574a24 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ecd8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x82220188(0x9f4);
      if (iVar7 == 0) {
        uRam83574a28 = 0;
      }
      else {
        uRam83574a28 = func_0x827edc30();
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x827edc68(uRam83574a28,uVar3);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ecc8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      uRam83574a30 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ecb8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x82220188(0x358);
      if (iVar7 == 0) {
        uRam83574a2c = 0;
      }
      else {
        uRam83574a2c = func_0x82e778e0();
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x82e77918(uRam83574a2c,uVar3);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eca8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      uRam83574a34 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec98,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      uRam83574a38 = func_0x827a4b28(uVar3,0,0,0);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec88,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      uVar4 = func_0x82220188(0x14);
      if ((uVar4 & 0xffffffff) == 0) {
        uRam83574a40 = 0;
      }
      else {
        uRam83574a40 = func_0x82ef8330(uVar4,uVar3);
      }
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec7c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      uVar4 = func_0x82220188(0x98d0);
      if ((uVar4 & 0xffffffff) == 0) {
        uRam83574a3c = 0;
      }
      else {
        uRam83574a3c = func_0x8290fec8(uVar4,uVar3);
      }
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec70,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      func_0x8290e588(uRam83574a3c,uVar3);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec60,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uVar3 = func_0x82249e18();
      func_0x8290e588((ulonglong)uRam83574a3c + 8,uVar3);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec50,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uRam833444fc = func_0x82249e18();
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec40,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uRam83344504 = func_0x82249e18();
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec30,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uRam8334450c = func_0x82249e18();
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec24,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      func_0x82ed4698();
      puVar9 = puRam83576fdc;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      puVar9[1] = uVar8;
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec18,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      puRam83576fcc = (undefined4 *)func_0x82220188(4);
      uVar8 = func_0x82249e18(uVar2);
      *puRam83576fcc = uVar8;
      func_0x8224bc88(iRam835749c4,uVar2);
      func_0x82ed45b8();
      func_0x82ee75c8(uRam83576fd0);
      lVar12 = 5;
      pfVar11 = (float *)0x8333a194;
      do {
        dVar14 = (double)func_0x82edbfd8(uRam83576fd0,lVar12 + -1);
        pfVar11[-7] = (float)dVar14;
        dVar14 = (double)func_0x82edbfd8(uRam83576fd0,lVar12);
        lVar12 = lVar12 + 2;
        pfVar11 = pfVar11 + 1;
        *pfVar11 = (float)dVar14;
      } while ((int)lVar12 < 0x15);
      dVar14 = (double)func_0x82edbfd8(uRam83576fd0,0x16);
      fRam8333a1b8 = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(uRam83576fd0,0x17);
      fRam8333a1c4 = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(uRam83576fd0,0x19);
      fRam8333a1bc = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(uRam83576fd0,0x1a);
      fRam8333a1c8 = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(uRam83576fd0,0x1c);
      fRam8333a1c0 = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(uRam83576fd0,0x1d);
      fRam8333a1cc = (float)dVar14;
      dVar14 = (double)func_0x82edbfd8(uRam83576fd0,0x1e);
      fRam8333a1d0 = (float)dVar14;
      lVar13 = 0x40f;
      lVar12 = 7;
      pfVar11 = (float *)0x8333a1ec;
      do {
        dVar14 = (double)func_0x82edbfd8(uRam83576fd0,lVar13 + -7);
        pfVar11[-6] = (float)dVar14;
        dVar14 = (double)func_0x82edbfd8(uRam83576fd0,lVar13);
        pfVar11 = pfVar11 + 1;
        *pfVar11 = (float)dVar14;
        lVar12 = lVar12 + -1;
        lVar13 = lVar13 + 1;
      } while (lVar12 != 0);
      uRam8333a834 = func_0x82edbf90(uRam83576fd0,0xf8);
      uRam8333a838 = func_0x82edbf90(uRam83576fd0,0xf9);
      uRam8333ab49 = func_0x82edbf90(uRam83576fd0,0x3fc);
      uRam8333ab5e = func_0x82edbf90(uRam83576fd0,0x3fd);
      uRam8333ab65 = func_0x82edbf90(uRam83576fd0,0x3fe);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec0c,auStack_70);
    if ((iVar6 != 0) && (iVar7 = func_0x8224c598(iVar7,auStack_70,0), iVar7 != 0)) {
      lVar12 = func_0x82249e18();
      func_0x82eceea8(0xffffffff8333aaa8,lVar12 + 4);
      func_0x82eceea8(0xffffffff8333aad9,lVar12 + 0x2e);
      func_0x82eceea8(0xffffffff8333ab0a,lVar12 + 0x58);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ec00,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        uRam83577c00 = func_0x8279dd90(1,1);
      }
      else {
        uRam83577c00 = func_0x8279cf88(4);
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x82a77650(uRam83577c00,uVar3);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ebf4,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        uRam83577c04 = func_0x8279dd90(1,1);
      }
      else {
        uRam83577c04 = func_0x8279cf88(4);
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x82a77650(uRam83577c04,uVar3);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ebe8,auStack_70);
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
      puRam83576fe8 = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ebe0,auStack_70);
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
      puRam83576fec = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ebd4,auStack_70);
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
      puRam83576fe0 = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      puVar9[1] = uVar8;
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ebc8,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        puVar9 = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        puVar9 = (undefined4 *)func_0x8279cf88(0xc);
      }
      if (puVar9 == (undefined4 *)0x0) {
        puRam83574a58 = (undefined4 *)0x0;
      }
      else {
        puVar10 = (undefined4 *)func_0x82249e18(uVar2);
        puVar9[1] = 0;
        puVar9[2] = 0;
        *puVar9 = puVar10;
        puVar9[2] = *puVar10;
        puVar9[1] = puVar10 + 1;
        puRam83574a58 = puVar9;
      }
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215ebbc,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(1,1);
      }
      else {
        iVar7 = func_0x8279cf88(0xc);
      }
      if (iVar7 == 0) {
        iRam83574a7c = 0;
      }
      else {
        iRam83574a7c = func_0x82bcc838();
        if (iRam83574a7c != 0) {
          uVar3 = func_0x82249e18(uVar2);
          func_0x82bcc850(iRam83574a7c,uVar3);
        }
      }
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eba4,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(1,1);
      }
      else {
        iVar7 = func_0x8279cf88(4);
      }
      if (iVar7 == 0) {
        uRam83575e8c = 0;
      }
      else {
        uRam83575e8c = func_0x82efb758();
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x82a77650(uRam83575e8c,uVar3);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eb94,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uRam83575e80 = func_0x82249e18();
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eb88,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      uRam83575e84 = func_0x82249e18();
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eb78,auStack_70);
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
      puRam83576ff0 = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eb6c,auStack_70);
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
      puRam834501d4 = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eb5c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        puRam83577bb0 = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        puRam83577bb0 = (undefined4 *)func_0x8279cf88(8);
      }
      if (puRam83577bb0 == (undefined4 *)0x0) {
        puRam83577bb0 = (undefined4 *)0x0;
      }
      else {
        puRam83577bb0[1] = 0;
        *puRam83577bb0 = &UNK_820103e0;
      }
      uVar8 = func_0x82249e18(uVar2);
      puRam83577bb0[1] = uVar8;
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eb4c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(1,1);
      }
      else {
        iVar7 = func_0x8279cf88(8);
      }
      if (iVar7 == 0) {
        iRam83577c08 = 0;
      }
      else {
        iRam83577c08 = func_0x82efb710();
      }
      uVar8 = func_0x82249e18(uVar2);
      *(undefined4 *)(iRam83577c08 + 4) = uVar8;
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eb3c,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        puRam83577bac = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        puRam83577bac = (undefined4 *)func_0x8279cf88(0xc);
      }
      if (puRam83577bac == (undefined4 *)0x0) {
        puRam83577bac = (undefined4 *)0x0;
      }
      else {
        puRam83577bac[1] = 0;
        puRam83577bac[2] = 0;
        *puRam83577bac = &UNK_820103e0;
      }
      uVar3 = func_0x82249e18(uVar2);
      func_0x82ef45a0(puRam83577bac,uVar3);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eb30,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        puRam83577ba8 = (undefined4 *)func_0x8279dd90(1,1);
      }
      else {
        puRam83577ba8 = (undefined4 *)func_0x8279cf88(8);
      }
      if (puRam83577ba8 == (undefined4 *)0x0) {
        puRam83577ba8 = (undefined4 *)0x0;
      }
      else {
        puRam83577ba8[1] = 0;
        *puRam83577ba8 = &UNK_820103e0;
      }
      uVar8 = func_0x82249e18(uVar2);
      puRam83577ba8[1] = uVar8;
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eb20,auStack_70);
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
      puRam83577000 = puVar9;
      uVar8 = func_0x82249e18(uVar2);
      *puVar9 = uVar8;
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eb14,auStack_70);
    if ((iVar6 != 0) && (uVar2 = func_0x8224c598(iVar7,auStack_70,0), (uVar2 & 0xffffffff) != 0)) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(0xc2,1);
      }
      else {
        iVar7 = func_0x8279cf88(0xc20);
      }
      if (iVar7 == 0) {
        uRam83577bb4 = 0;
      }
      else {
        uRam83577bb4 = func_0x82ef8aa0();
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
          func_0x82ef8b18(uRam83577bb4,uVar4);
        }
      }
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eb04,auStack_70);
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
      uRam834501d0 = (undefined4)uVar3;
      uVar5 = func_0x82249e18(uVar2);
      func_0x82c59e08(uVar3,uVar5);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = iRam835749c4;
    iVar6 = func_0x8224a5b8(iRam835749c4,0xffffffff8215eaf4,auStack_70);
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
      uRam835338b0 = (undefined4)uVar3;
      uVar5 = func_0x82249e18(uVar2);
      func_0x82e35f90(uVar3,uVar5);
      func_0x8224bc88(iRam835749c4,uVar2);
    }
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      iVar7 = func_0x8279dd90(5,1);
    }
    else {
      iVar7 = func_0x8279cf88(0x4c);
    }
    if (iVar7 == 0) {
      piRam835329a4 = (int *)0x0;
    }
    else {
      piRam835329a4 = (int *)func_0x82d54b70();
      if (piRam835329a4 != (int *)0x0) {
        (**(code **)(*piRam835329a4 + 0x10))();
      }
    }
    func_0x8225cc58(0xffffffff835769e8);
    func_0x82ed7cc8(0);
    if (iRam8335d5a8 == 0) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(0xba,1);
      }
      else {
        iVar7 = func_0x8279cf88(0xba0);
      }
      if (iVar7 == 0) {
        iRam8335d5a8 = 0;
      }
      else {
        iRam8335d5a8 = func_0x82315518();
      }
    }
    if (iRam834501cc == 0) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(0x5e,1);
      }
      else {
        iVar7 = func_0x8279cf88(0x5d4);
      }
      if (iVar7 == 0) {
        iRam834501cc = 0;
      }
      else {
        iRam834501cc = func_0x82c552e8();
      }
    }
    if (iRam8344ac4c == 0) {
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        iVar7 = func_0x8279dd90(0xb,1);
      }
      else {
        iVar7 = func_0x8279cf88(0xa8);
      }
      if (iVar7 != 0) {
        iRam8344ac4c = func_0x82b438f0();
        func_0x8279d358(uVar1);
        FUN_82efc948();
        return;
      }
      iRam8344ac4c = 0;
    }
  }
  func_0x8279d358(uVar1);
  FUN_82efc948();
  return;
}

