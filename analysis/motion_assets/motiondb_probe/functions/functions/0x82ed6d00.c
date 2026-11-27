// rea decompile_all
// name: FUN_82ed6d00
// address: 0x82ed6d00
// body: available
// range: 0x82ed6d00-0x82ed784b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ed6d00(void)

{
  int *piVar1;
  undefined4 *puVar2;
  ulonglong uVar3;
  longlong lVar4;
  int iVar6;
  longlong lVar5;
  
  FUN_82efc900();
  func_0x8225b140(0xffffffff83576f70);
  func_0x8225bdb8(0xffffffff835769e8);
  func_0x8225b6f8(0xffffffff83576f48);
  iVar6 = DAT_8344a8b8;
  if (DAT_8344a8b8 != 0) {
    func_0x82b33118(DAT_8344a8b8);
    func_0x8279dfd0(iVar6,1);
    DAT_8344a8b8 = 0;
  }
  if (DAT_83574980 != (undefined4 *)0x0) {
    (**(code **)*DAT_83574980)(DAT_83574980,1);
  }
  DAT_83574980 = (undefined4 *)0x0;
  if (DAT_83574984 != (undefined4 *)0x0) {
    (**(code **)*DAT_83574984)(DAT_83574984,1);
  }
  DAT_83574984 = (undefined4 *)0x0;
  func_0x8225d470();
  func_0x8225e488();
  iVar6 = DAT_8344ac7c;
  if (DAT_8344ac7c != 0) {
    func_0x82b6dee8(DAT_8344ac7c);
    func_0x8279dfd0(iVar6,1);
    DAT_8344ac7c = 0;
  }
  iVar6 = DAT_835329a0;
  if (DAT_835329a0 != 0) {
    func_0x82d53c60(DAT_835329a0);
    func_0x8279dfd0(iVar6,1);
    DAT_835329a0 = 0;
  }
  iVar6 = DAT_835327f0;
  if (DAT_835327f0 != 0) {
    func_0x82cc9130(DAT_835327f0);
    func_0x8279dfd0(iVar6,1);
    DAT_835327f0 = 0;
  }
  iVar6 = DAT_8344ac98;
  if (DAT_8344ac98 != 0) {
    func_0x82b8f910(DAT_8344ac98);
    func_0x8279dfd0(iVar6,1);
    DAT_8344ac98 = 0;
  }
  if (DAT_83574a0c != (undefined4 *)0x0) {
    (**(code **)*DAT_83574a0c)(DAT_83574a0c,1);
  }
  DAT_83574a0c = (undefined4 *)0x0;
  if (DAT_835749fc != (undefined4 *)0x0) {
    (**(code **)*DAT_835749fc)(DAT_835749fc,1);
  }
  DAT_835749fc = (undefined4 *)0x0;
  if (DAT_8335e8ac != (undefined4 *)0x0) {
    (**(code **)*DAT_8335e8ac)(DAT_8335e8ac,1);
    DAT_8335e8ac = (undefined4 *)0x0;
  }
  puVar2 = DAT_8344a8ac;
  if (DAT_8344a8ac != (undefined4 *)0x0) {
    func_0x82b29aa8(DAT_8344a8ac,0);
    func_0x82b29aa8(puVar2,1);
    if (DAT_8344a8ac != (undefined4 *)0x0) {
      (**(code **)*DAT_8344a8ac)(DAT_8344a8ac,1);
      DAT_8344a8ac = (undefined4 *)0x0;
    }
  }
  iVar6 = DAT_83575e8c;
  if (DAT_83575e8c != 0) {
    func_0x82efb758(DAT_83575e8c);
    func_0x8279dfd0(iVar6,1);
  }
  DAT_83575e8c = 0;
  if (DAT_835749c8 != (undefined4 *)0x0) {
    (**(code **)*DAT_835749c8)(DAT_835749c8,1);
  }
  DAT_835749c8 = (undefined4 *)0x0;
  if (DAT_835749e8 != (undefined4 *)0x0) {
    (**(code **)*DAT_835749e8)(DAT_835749e8,1);
  }
  DAT_835749e8 = (undefined4 *)0x0;
  if (DAT_835749cc != (undefined4 *)0x0) {
    (**(code **)*DAT_835749cc)(DAT_835749cc,1);
  }
  DAT_835749cc = (undefined4 *)0x0;
  if (DAT_835749b0 != (undefined4 *)0x0) {
    (**(code **)*DAT_835749b0)(DAT_835749b0,1);
  }
  DAT_835749b0 = (undefined4 *)0x0;
  iVar6 = 0;
  do {
    puVar2 = *(undefined4 **)(iVar6 + DAT_835749d0);
    if ((puVar2 != (undefined4 *)0x0) && (puVar2 != (undefined4 *)0x0)) {
      (**(code **)*puVar2)(puVar2,1);
    }
    *(undefined4 *)(iVar6 + DAT_835749d0) = 0;
    iVar6 = iVar6 + 4;
  } while (iVar6 < 0x44);
  if (DAT_835749d0 != 0) {
    func_0x8279dfd0(DAT_835749d0,2);
  }
  DAT_835749d0 = 0;
  if (DAT_835749dc != (undefined4 *)0x0) {
    (**(code **)*DAT_835749dc)(DAT_835749dc,1);
  }
  DAT_835749dc = (undefined4 *)0x0;
  if (DAT_835749d8 != (undefined4 *)0x0) {
    (**(code **)*DAT_835749d8)(DAT_835749d8,1);
  }
  DAT_835749d8 = (undefined4 *)0x0;
  if (DAT_835749e0 != (undefined4 *)0x0) {
    (**(code **)*DAT_835749e0)(DAT_835749e0,1);
  }
  DAT_835749e0 = (undefined4 *)0x0;
  if (DAT_835749ac != (undefined4 *)0x0) {
    (**(code **)*DAT_835749ac)(DAT_835749ac,1);
  }
  DAT_835749ac = (undefined4 *)0x0;
  if (DAT_835749e4 != (undefined4 *)0x0) {
    (**(code **)*DAT_835749e4)(DAT_835749e4,1);
  }
  DAT_835749e4 = (undefined4 *)0x0;
  if (DAT_835749ec != (undefined4 *)0x0) {
    (**(code **)*DAT_835749ec)(DAT_835749ec,1);
  }
  DAT_835749ec = (undefined4 *)0x0;
  if (DAT_835749d4 != (undefined4 *)0x0) {
    (**(code **)*DAT_835749d4)(DAT_835749d4,1);
  }
  DAT_835749d4 = (undefined4 *)0x0;
  if (DAT_835749f8 != (undefined4 *)0x0) {
    (**(code **)*DAT_835749f8)(DAT_835749f8,1);
  }
  DAT_835749f8 = (undefined4 *)0x0;
  DAT_835749a8 = 0;
  if (DAT_835749b4 != (int *)0x0) {
    (**(code **)(*DAT_835749b4 + 4))(DAT_835749b4,1);
  }
  DAT_835749b4 = (int *)0x0;
  if (DAT_835749b8 != (int *)0x0) {
    (**(code **)(*DAT_835749b8 + 4))(DAT_835749b8,1);
  }
  DAT_835749b8 = (int *)0x0;
  if (DAT_835749c0 != (int *)0x0) {
    (**(code **)(*DAT_835749c0 + 4))(DAT_835749c0,1);
  }
  DAT_835749c0 = (int *)0x0;
  if (DAT_835749bc != (int *)0x0) {
    (**(code **)(*DAT_835749bc + 4))(DAT_835749bc,1);
  }
  iVar6 = DAT_83574a28;
  DAT_835749bc = (int *)0x0;
  DAT_83574a1c = 0;
  DAT_83574a18 = 0;
  if (DAT_83574a28 != 0) {
    func_0x828d5820(DAT_83574a28);
    func_0x8279dfd0(iVar6,1);
  }
  iVar6 = DAT_83574a40;
  DAT_83574a28 = 0;
  if (DAT_83574a40 != 0) {
    func_0x82ef8a58(DAT_83574a40);
    func_0x8279dfd0(iVar6,1);
  }
  DAT_83574a40 = 0;
  DAT_83574a20 = 0;
  DAT_83574a24 = 0;
  if (DAT_83541e80 != (undefined4 *)0x0) {
    (**(code **)*DAT_83541e80)(DAT_83541e80,1);
  }
  DAT_83541e80 = (undefined4 *)0x0;
  if (DAT_83577bb4 != 0) {
    piVar1 = *(int **)(DAT_83577bb4 + 4);
    if ((piVar1 != (int *)0x0) && (piVar1 != (int *)0x0)) {
      (**(code **)(*piVar1 + 4))(piVar1,1);
    }
    *(undefined4 *)(DAT_83577bb4 + 4) = 0;
    iVar6 = DAT_83577bb4;
    if (DAT_83577bb4 != 0) {
      func_0x828235d0(DAT_83577bb4);
      func_0x8279dfd0(iVar6,1);
    }
  }
  DAT_83577bb4 = 0;
  if (DAT_83577768 != (int *)0x0) {
    piVar1 = (int *)*DAT_83577768;
    if ((piVar1 != (int *)0x0) && (piVar1 != (int *)0x0)) {
      (**(code **)(*piVar1 + 4))(piVar1,1);
    }
    *DAT_83577768 = 0;
    if (DAT_83577768 != (int *)0x0) {
      func_0x8279dfd0(DAT_83577768,1);
    }
  }
  DAT_83577768 = (int *)0x0;
  if (DAT_8357776c != 0) {
    func_0x8279dfd0(DAT_8357776c,1);
  }
  DAT_8357776c = 0;
  if (DAT_83576fc8 != 0) {
    func_0x8279dfd0(DAT_83576fc8,1);
  }
  DAT_83576fc8 = 0;
  if (DAT_83576fcc != 0) {
    func_0x8279dfd0(DAT_83576fcc,1);
  }
  piVar1 = DAT_83576fd0;
  DAT_83576fcc = 0;
  if (DAT_83576fd0 != (int *)0x0) {
    if (DAT_83576fd0[1] != 0) {
      func_0x8279dfd0(DAT_83576fd0[1],2);
    }
    piVar1[1] = 0;
    if (*piVar1 != 0) {
      func_0x8279dfd0(*piVar1,2);
    }
    *piVar1 = 0;
    func_0x8279dfd0(piVar1,1);
    DAT_83576fd0 = (int *)0x0;
  }
  if (DAT_83577c00 != 0) {
    func_0x8279dfd0(DAT_83577c00,1);
  }
  DAT_83577c00 = 0;
  if (DAT_83577c04 != 0) {
    func_0x8279dfd0(DAT_83577c04,1);
  }
  DAT_83577c04 = 0;
  if (DAT_83576fe8 != 0) {
    func_0x8279dfd0(DAT_83576fe8,1);
    DAT_83576fe8 = 0;
  }
  if (DAT_83576fec != 0) {
    func_0x8279dfd0(DAT_83576fec,1);
    DAT_83576fec = 0;
  }
  if (DAT_83576fdc != 0) {
    func_0x8279dfd0(DAT_83576fdc,1);
    DAT_83576fdc = 0;
  }
  if (DAT_83576fe0 != 0) {
    func_0x8279dfd0(DAT_83576fe0,1);
    DAT_83576fe0 = 0;
  }
  func_0x82ee7720();
  if (DAT_83574a58 != 0) {
    func_0x8279dfd0(DAT_83574a58,1);
  }
  DAT_83574a58 = 0;
  if (DAT_83576ff0 != 0) {
    func_0x8279dfd0(DAT_83576ff0,1);
    DAT_83576ff0 = 0;
  }
  iVar6 = DAT_834501d4;
  if (DAT_834501d4 != 0) {
    func_0x828d5820(DAT_834501d4);
    func_0x8279dfd0(iVar6,1);
    DAT_834501d4 = 0;
  }
  if (DAT_83577bb0 != (undefined4 *)0x0) {
    (**(code **)*DAT_83577bb0)(DAT_83577bb0,1);
  }
  DAT_83577bb0 = (undefined4 *)0x0;
  if (DAT_83577c08 != (undefined4 *)0x0) {
    (**(code **)*DAT_83577c08)(DAT_83577c08,1);
  }
  DAT_83577c08 = (undefined4 *)0x0;
  if (DAT_83577bac != (undefined4 *)0x0) {
    (**(code **)*DAT_83577bac)(DAT_83577bac,1);
  }
  DAT_83577bac = (undefined4 *)0x0;
  if (DAT_83577ba8 != (undefined4 *)0x0) {
    (**(code **)*DAT_83577ba8)(DAT_83577ba8,1);
  }
  DAT_83577ba8 = (undefined4 *)0x0;
  if (DAT_83577000 != 0) {
    func_0x8279dfd0(DAT_83577000,1);
    DAT_83577000 = 0;
  }
  if (DAT_835329a4 != (undefined4 *)0x0) {
    (**(code **)*DAT_835329a4)(DAT_835329a4,1);
    DAT_835329a4 = (undefined4 *)0x0;
  }
  uVar3 = (ulonglong)DAT_83577434;
  if (uVar3 != 0) {
    lVar4 = 0x1d;
    lVar5 = uVar3 + 0x18ee4;
    do {
      lVar5 = lVar5 + -0xd0;
      func_0x828d5820(lVar5);
      lVar4 = lVar4 + -1;
    } while (-1 < lVar4);
    func_0x828d5820(uVar3 + 0x270);
    func_0x82ed16a8(uVar3 + 0xd0);
    func_0x8279dfd0(uVar3,1);
  }
  DAT_83577434 = 0;
  uVar3 = (ulonglong)DAT_83577438;
  if (uVar3 != 0) {
    func_0x828d5820(uVar3 + 0x30c94);
    func_0x8279dfd0(uVar3,1);
  }
  DAT_83577438 = 0;
  uVar3 = (ulonglong)DAT_8357743c;
  if (uVar3 != 0) {
    func_0x828d5820(uVar3 + 0x30c94);
    func_0x8279dfd0(uVar3,1);
  }
  DAT_8357743c = 0;
  if (DAT_83574a14 != (int *)0x0) {
    (**(code **)(*DAT_83574a14 + 0x2c))(DAT_83574a14,1);
  }
  DAT_83574a14 = (int *)0x0;
  if (DAT_83574a10 != (undefined4 *)0x0) {
    (**(code **)*DAT_83574a10)(DAT_83574a10,1);
  }
  DAT_83574a10 = (undefined4 *)0x0;
  if (DAT_835749c4 != (undefined4 *)0x0) {
    (**(code **)*DAT_835749c4)(DAT_835749c4,1);
  }
  DAT_835749c4 = (undefined4 *)0x0;
  return;
}

