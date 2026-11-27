// rea decompile_all
// name: FUN_82dd1760
// address: 0x82dd1760
// body: available
// range: 0x82dd1760-0x82dd1e77 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 9415767a20e9e73bb6e4e09125494ea92571c60cad617515901528904eec86bb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82dd1e58 to 0x82efc930 FUN_82efc930 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dd1e74 to 0x82efc930 FUN_82efc930 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/position_consumer_probe/seeds.tsv (sha256 5faa5871d3c778d89d0bd42238f3e09d6e13a061cebe4a10963603d1dbcfefdb: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dd1760(undefined8 param_1,longlong param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  int *piVar5;
  short sVar11;
  short sVar12;
  undefined8 uVar3;
  int iVar6;
  int iVar7;
  int iVar8;
  char cVar14;
  int iVar9;
  undefined2 *puVar10;
  undefined2 uVar13;
  longlong lVar4;
  int *piVar15;
  ulonglong uVar16;
  char cVar17;
  double dVar18;
  undefined4 local_150;
  int local_14c [3];
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  float local_130;
  undefined4 local_12c;
  undefined4 local_128;
  float local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0 [3];
  undefined4 local_e4;
  undefined4 local_e0;
  uint local_d0;
  int local_cc;
  
  piVar5 = (int *)FUN_82efc8e0();
  local_14c[0] = 0;
  local_150 = 0;
  cVar17 = '\f';
  sVar11 = entry(*piVar5);
  sVar12 = func_0x82c5f3a8(*piVar5);
  uVar1 = DAT_83576fe8;
  uVar3 = func_0x822c2840(param_2);
  FUN_82edb008(uVar1,local_14c,sVar11,param_2,uVar3);
  uVar1 = DAT_83576fe8;
  uVar3 = func_0x822c2840(param_2);
  FUN_82edb008(uVar1,&local_150,sVar12,param_2,uVar3);
  piVar15 = (int *)param_2;
  iVar6 = (**(code **)(*piVar15 + 0xbc))(param_2);
  if ((iVar6 < 0) || (9 < iVar6)) {
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar7 = *(int *)(iVar6 + 0x6ee4);
  local_e4 = *(undefined4 *)(iVar7 + 0x28);
  local_e0 = *(undefined4 *)(iVar7 + 0x2c);
  uVar1 = *(undefined4 *)(iVar7 + 0x24);
  iVar7 = func_0x8223a410(*(undefined4 *)(piVar15[0x1bb9] + 0x24),0,0xdf);
  iVar8 = func_0x8223a410(uVar1,0,0xdf);
  cVar14 = func_0x82904660(param_2 + 0x59d4);
  if (cVar14 == '\0') {
    uVar2 = piVar15[0x1bb9];
  }
  else {
    uVar2 = piVar15[0x1bc5];
  }
  iVar9 = func_0x822c1278(param_2,(ulonglong)uVar2 + 0x330);
  cVar14 = func_0x82904660(iVar6 + 0x59d4);
  if (cVar14 == '\0') {
    uVar2 = *(uint *)(iVar6 + 0x6ee4);
  }
  else {
    uVar2 = *(uint *)(iVar6 + 0x6f14);
  }
  iVar6 = func_0x822c1278(iVar6,(ulonglong)uVar2 + 0x330);
  local_140 = 0;
  local_138 = 0;
  local_12c = 0;
  local_134 = 0xffffffff;
  dVar18 = 0.0;
  local_130 = 0.0;
  local_13c = 2;
  local_124 = 0.0;
  local_128 = 0;
  local_120 = 8;
  local_11c = 1;
  local_118 = 0;
  local_114 = 0xffffffff;
  local_110 = 0;
  local_10c = 0;
  local_108 = 0;
  local_104 = 0xffffffff;
  local_100 = 0xffffffff;
  local_fc = 0xffffffff;
  local_f8 = 0;
  local_f4 = 0;
  local_f0[0] = 0;
  if (iVar7 == 0) {
    if (iVar8 != 0) {
      uVar1 = *(undefined4 *)(iVar8 + 4);
      goto LAB_82dd1974;
    }
  }
  else {
    uVar1 = *(undefined4 *)(iVar7 + 4);
LAB_82dd1974:
    uVar3 = func_0x82c1e4f8(uVar1);
    local_140 = func_0x82efae98(DAT_83577bd8,uVar3,local_f0);
    local_124 = (float)dVar18;
    local_130 = (float)dVar18;
  }
  local_fc = 0xffffffff;
  local_100 = 0xffffffff;
  local_104 = 0xffffffff;
  local_108 = 0;
  local_10c = 0;
  local_110 = 0;
  local_114 = 0xffffffff;
  local_118 = 0;
  local_134 = 0xffffffff;
  local_138 = 0;
  local_13c = 2;
  uVar3 = func_0x82b994e8(param_2,&local_140);
  puVar10 = (undefined2 *)func_0x82b99578(param_2,uVar3);
  if (puVar10 == (undefined2 *)0x0) {
    iVar7 = func_0x82c8be68(param_2);
    uVar1 = DAT_83576fe8;
    if ((((iVar9 != 0) && ((*(short *)(iVar9 + 10) == 0x25f || (*(short *)(iVar9 + 10) == 0x26b))))
        || ((iVar6 != 0 && ((*(short *)(iVar6 + 10) == 0x25f || (*(short *)(iVar6 + 10) == 0x26b))))
           )) && ((-1 < *(int *)(iVar7 + 300) && (*(int *)(iVar7 + 300) < 2)))) {
      uVar13 = func_0x82c5d490(*(undefined4 *)(piVar15[0x154a] + 0x10));
      FUN_82edb008(uVar1,&local_150,uVar13,param_2,0);
      goto LAB_82dd1a9c;
    }
    uVar13 = func_0x82c5d490(*(undefined4 *)(piVar15[0x154a] + 0x10));
  }
  else {
    uVar13 = *puVar10;
    uVar1 = DAT_83576fe8;
  }
  FUN_82edafa0(uVar1,&local_150,uVar13);
LAB_82dd1a9c:
  FUN_82efcac0(&local_d0,(ulonglong)(uint)piVar15[0x1bb9] + 0x330,0x50);
  uVar16 = (ulonglong)local_d0;
  if (local_cc != 2) {
    uVar16 = 0xffffffffffffffff;
  }
  local_140 = func_0x82dbff70(param_2,0,uVar16);
  local_130 = (float)dVar18;
  local_13c = 2;
  local_124 = (float)dVar18;
  local_138 = 0;
  local_134 = 0xffffffff;
  local_118 = 0;
  local_10c = 0;
  local_114 = 0xffffffff;
  local_110 = 0;
  local_108 = 0;
  local_104 = 0xffffffff;
  local_100 = 0xffffffff;
  local_fc = 0xffffffff;
  uVar3 = func_0x82b994e8(param_2,&local_140);
  puVar10 = (undefined2 *)func_0x82b99578(param_2,uVar3);
  if ((puVar10 != (undefined2 *)0x0) && ((puVar10[1] == 6 || (puVar10[1] == 7)))) {
    FUN_82edb008(DAT_83576fe8,&local_150,*puVar10,param_2,0);
  }
  if (param_3 == 1) {
    iVar6 = func_0x822c2840(param_2);
    if ((iVar6 == 0) || ((*(short *)(iVar6 + 2) != 8 && (*(short *)(iVar6 + 2) != 9)))) {
      if (piVar15[0xe65] != 0) {
        lVar4 = func_0x82b33760();
        func_0x82cce190(lVar4 + 0x80,0x32,1);
      }
    }
    else if (((-1 < sVar12) && (iVar6 = func_0x82b9a478(param_2,0), iVar6 != 0)) &&
            (local_150._0_1_ == 'A')) {
      func_0x82b6f018(DAT_8344ac80,piVar15[0x199]);
      if (DAT_8344ac98 != 0) {
        func_0x82b8ac10(DAT_8344ac98,piVar15[0x199]);
      }
      iVar6 = piVar15[0x199];
      uVar3 = func_0x82b33760();
      func_0x82b388e0(uVar3,iVar6,0x5a);
    }
  }
  else if ((param_3 == 2) &&
          (((iVar6 = func_0x822c2840(param_2), iVar6 == 0 ||
            ((*(short *)(iVar6 + 2) != 8 && (*(short *)(iVar6 + 2) != 9)))) && (piVar15[0xe65] != 0)
           ))) {
    func_0x82b33760();
    func_0x82b3bb20();
  }
  uVar1 = DAT_83576fd8;
  uVar3 = func_0x82b9a478(param_2,0);
  iVar6 = func_0x82edaa48(uVar1,0,0,local_14c,uVar3,0);
  uVar3 = func_0x82b9a478(param_2,0);
  iVar7 = func_0x82edaa48(uVar1,0,0,&local_150,uVar3,0);
  if (iVar6 == 0x32) {
    if (iVar7 < 0x33) {
      if (iVar7 < 0x32) {
        cVar17 = '\v';
      }
      else {
        cVar17 = '\f';
      }
    }
    else {
      cVar17 = '\n';
    }
  }
  else if (iVar6 < 0x33) {
    if (iVar6 < 0x32) {
      if (iVar6 < iVar7) {
        if (iVar7 < 0x33) {
          cVar17 = (iVar7 != 0x32) + '\x06';
        }
        else {
          cVar17 = '\x05';
        }
      }
      else {
        cVar17 = (iVar6 != iVar7) + '\b';
      }
    }
  }
  else if (iVar6 < iVar7) {
    cVar17 = '\0';
  }
  else if (iVar7 == iVar6) {
    cVar17 = '\x01';
  }
  else if (iVar7 < iVar6) {
    if (iVar7 < 0x33) {
      cVar17 = (iVar7 != 0x32) + '\x03';
    }
    else {
      cVar17 = '\x02';
    }
  }
  if (((local_14c[0] == 0x41303500) || (local_14c[0] == 0x41303600)) || (local_14c[0] == 0x41303700)
     ) {
    cVar17 = '\0';
  }
  if (((param_3 == 1) && (199 < sVar11)) &&
     ((sVar11 < 0xfe && (((199 < sVar12 && (sVar12 < 0xfe)) && (DAT_8344ac98 != 0)))))) {
    if (((cVar17 == '\0') || (cVar17 == '\x05')) ||
       ((cVar17 == '\x06' || ((cVar17 == '\a' || (cVar17 == '\n')))))) {
      func_0x82b8aa60(DAT_8344ac98,*(undefined4 *)(*piVar5 + 0x664));
    }
    else if ((((cVar17 == '\x02') || (cVar17 == '\x03')) || (cVar17 == '\x04')) ||
            ((cVar17 == '\t' || (cVar17 == '\v')))) {
      func_0x82b8aaf0(DAT_8344ac98,*(undefined4 *)(*piVar5 + 0x664));
      FUN_82efc930(cVar17);
      return;
    }
  }
  FUN_82efc930(cVar17);
  return;
}

