// rea decompile_all
// name: entry
// address: 0x82ed4f28
// body: available
// range: 0x82ed4f28-0x82ed62c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a9bb93bc2dfdd712c8c5e6e52aed4b9dde644bb5b002a9d32e2df1b188330c58
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ed62c4 to 0x82efc950 FUN_82efc950 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sys_loader_probe/seeds.tsv (sha256 e8da8c67aa4340825cc6e5e17fdca34c4679ca10c36c7ef2bd0dd4c776200452: 1 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 0 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  undefined4 *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  int iVar7;
  ulonglong uVar4;
  undefined4 uVar8;
  int iVar9;
  ulonglong uVar5;
  undefined8 uVar6;
  undefined1 auStack_60 [96];
  
  FUN_82efc900();
  uVar2 = func_0x8279c638();
  uVar3 = func_0x8279c6c8();
  func_0x8279d358(uVar2);
  iVar9 = iRam835749f0;
  if (iRam835749f0 != 0) {
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215eae8,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      uRam83577bdc = func_0x82220188(8);
      uVar2 = func_0x82249e18(uVar4);
      func_0x82b79ec0(uRam83577bdc,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215eadc,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      uRam83577bd8 = func_0x82249e18();
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215eacc,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      uRam83577bd4 = func_0x82249e18();
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215eabc,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      uRam83577bd0 = func_0x82249e18();
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215eaac,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      uRam83577bcc = func_0x82249e18();
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea9c,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      uRam83577bc8 = func_0x82249e18();
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea8c,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      uRam83577bc4 = func_0x82249e18();
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea80,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed0458();
      uVar8 = uRam83541e0c;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82e96c08(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea74,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed4628();
      puVar1 = puRam83576fd8;
      uVar8 = func_0x82249e18(uVar4);
      *puVar1 = uVar8;
      puVar1[1] = uVar8;
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea68,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      iVar9 = func_0x82220188(4);
      if (iVar9 == 0) {
        puRam83576fc0 = (undefined4 *)0x0;
      }
      else {
        puRam83576fc0 = (undefined4 *)func_0x82efb758();
      }
      uVar8 = func_0x82249e18(uVar4);
      *puRam83576fc0 = uVar8;
      func_0x828d5820(puRam83576fc0);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea5c,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      iVar9 = func_0x82220188(4);
      if (iVar9 == 0) {
        puRam83576fc4 = (undefined4 *)0x0;
      }
      else {
        puRam83576fc4 = (undefined4 *)func_0x82efb758();
      }
      uVar8 = func_0x82249e18(uVar4);
      *puRam83576fc4 = uVar8;
      func_0x828d5820(puRam83576fc4);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea50,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      uRam835327f8 = func_0x82220188(4);
      uVar2 = func_0x82249e18(uVar4);
      func_0x82a77650(uRam835327f8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea44,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      piRam83577768 = (int *)func_0x82220188(0x184);
      uVar5 = func_0x82220188(0x1c);
      if ((uVar5 & 0xffffffff) != 0) {
        uVar2 = func_0x82249e18(uVar4);
        iVar9 = func_0x827a8198(uVar5,uVar2,0);
        if (iVar9 != 0) {
          *piRam83577768 = iVar9;
        }
      }
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea38,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      iVar9 = func_0x82220188(4);
      if (iVar9 == 0) {
        piRam83577be0 = (int *)0x0;
      }
      else {
        piRam83577be0 = (int *)func_0x82efb758();
      }
      uVar5 = func_0x82220188(0x1c);
      if ((uVar5 & 0xffffffff) != 0) {
        uVar2 = func_0x82249e18(uVar4);
        iVar9 = func_0x827a8198(uVar5,uVar2,0);
        if (iVar9 != 0) {
          *piRam83577be0 = iVar9;
        }
      }
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea2c,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      puRam8357776c = (undefined4 *)func_0x82220188(4);
      uVar8 = func_0x82249e18(uVar4);
      *puRam8357776c = uVar8;
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea20,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      uRam83577770 = func_0x82220188(8);
      uVar2 = func_0x82249e18(uVar4);
      func_0x82b79ec0(uRam83577770,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea14,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed0538();
      uVar8 = uRam83577bc0;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82efa8f8(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea0c,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ecff30();
      uVar8 = uRam83577c14;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82efc010(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215ea00,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed0228();
      uVar8 = uRam8344fb98;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82a77650(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e9f4,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed0148();
      uVar8 = uRam8344fb90;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82b79ec0(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e9e8,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed01b8();
      uVar8 = uRam8344fb94;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82b79ec0(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e9dc,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed0308();
      uVar8 = uRam83577c0c;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82a77650(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e9d0,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed0378();
      uVar8 = uRam83577c10;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82efbbd8(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e9c4,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed0298();
      uVar8 = uRam83532980;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82d44f28(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e9b8,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      puRam83577bf8 = (undefined4 *)func_0x82220188(8);
      if (puRam83577bf8 == (undefined4 *)0x0) {
        puRam83577bf8 = (undefined4 *)0x0;
      }
      else {
        puRam83577bf8[1] = 0;
        *puRam83577bf8 = &UNK_821625b4;
      }
      uVar8 = func_0x82249e18(uVar4);
      puRam83577bf8[1] = uVar8;
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e9ac,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      puRam83577bfc = (undefined4 *)func_0x82220188(8);
      if (puRam83577bfc == (undefined4 *)0x0) {
        puRam83577bfc = (undefined4 *)0x0;
      }
      else {
        puRam83577bfc[1] = 0;
        *puRam83577bfc = &UNK_821625b4;
      }
      uVar8 = func_0x82249e18(uVar4);
      puRam83577bfc[1] = uVar8;
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e9a0,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ecfe70();
      uVar8 = uRam83576ff4;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82edb6b8(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e994,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed04c8();
      uVar8 = uRam83532814;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82b79ec0(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8200f5bc,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x822c6360();
      uVar8 = uRam8344add0;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82bddf80(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e988,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      iVar9 = func_0x82220188(8);
      if (iVar9 == 0) {
        uRam83574a78 = 0;
      }
      else {
        uRam83574a78 = func_0x828235d0();
      }
      uVar2 = func_0x82249e18(uVar4);
      func_0x82ca8120(uRam83574a78,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e97c,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ecfe00();
      uVar8 = uRam83576fe4;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82edae40(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e970,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed05a8();
      uVar8 = uRam835327f4;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82b79ec0(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e95c,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed4780();
      puVar1 = puRam83576ff8;
      uVar8 = func_0x82249e18(uVar4);
      *puVar1 = uVar8;
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e944,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed4708();
      puVar1 = puRam83576ffc;
      uVar8 = func_0x82249e18(uVar4);
      *puVar1 = uVar8;
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    uVar2 = func_0x8279c638();
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e938,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      if (iRam8357498c == 0) {
        iVar9 = func_0x82220188(0x4c);
        if (iVar9 == 0) {
          iRam8357498c = 0;
        }
        else {
          iRam8357498c = func_0x82c87610();
        }
      }
      uVar6 = func_0x82249e18(uVar4);
      func_0x82c87d50(iRam8357498c,uVar6,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e928,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      if (iRam8357498c == 0) {
        iVar9 = func_0x82220188(0x4c);
        if (iVar9 == 0) {
          iRam8357498c = 0;
        }
        else {
          iRam8357498c = func_0x82c87610();
        }
      }
      uVar6 = func_0x82249e18(uVar4);
      func_0x82c87e18(iRam8357498c,uVar6,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e91c,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      if (iRam8357498c == 0) {
        iVar9 = func_0x82220188(0x4c);
        if (iVar9 == 0) {
          iRam8357498c = 0;
        }
        else {
          iRam8357498c = func_0x82c87610();
        }
      }
      uVar6 = func_0x82249e18(uVar4);
      func_0x82c87fb0(iRam8357498c,uVar6,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e90c,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      if (iRam8357498c == 0) {
        iVar9 = func_0x82220188(0x4c);
        if (iVar9 == 0) {
          iRam8357498c = 0;
        }
        else {
          iRam8357498c = func_0x82c87610();
        }
      }
      uVar6 = func_0x82249e18(uVar4);
      func_0x82c87ed0(iRam8357498c,uVar6,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = func_0x82ecea88();
    if ((iVar9 != 0) &&
       (uVar4 = func_0x82287620(iRam835749f0,0xffffffff8215e900,0), (uVar4 & 0xffffffff) != 0)) {
      if (iRam83574988 == 0) {
        iVar9 = func_0x82220188(0x4c);
        if (iVar9 == 0) {
          iRam83574988 = 0;
        }
        else {
          iRam83574988 = func_0x82c36860();
        }
      }
      uVar2 = func_0x82249e18(uVar4);
      func_0x82c36ac8(iRam83574988,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e8f4,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed0618();
      uVar8 = uRam8344ac8c;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82b79ec0(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e8e4,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed03e8();
      uVar8 = uRam8344adb4;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82b79ec0(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e8d4,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed47f8();
      puVar1 = puRam83577004;
      uVar8 = func_0x82249e18(uVar4);
      *puVar1 = uVar8;
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    iVar9 = iRam835749f0;
    iVar7 = func_0x8224a5b8(iRam835749f0,0xffffffff8215e8bc,auStack_60);
    if ((iVar7 != 0) && (uVar4 = func_0x8224c598(iVar9,auStack_60,0), (uVar4 & 0xffffffff) != 0)) {
      func_0x82ed06f8();
      uVar8 = uRam8344adb0;
      uVar2 = func_0x82249e18(uVar4);
      func_0x82bd5a10(uVar8,uVar2);
      func_0x8224bc88(iRam835749f0,uVar4);
    }
    if (iRam83574a0c != 0) {
      func_0x82bccc90();
    }
  }
  func_0x8279d358(uVar3);
  FUN_82efc950();
  return;
}

