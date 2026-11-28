// rea decompile_all
// name: FUN_82bcf1d8
// address: 0x82bcf1d8
// body: available
// range: 0x82bcf1d8-0x82bcfafb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 318a9d9b83980b5f3718510ca55888d25f624cb818c80d32910f2e031e789892
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure3_probe/seeds.tsv (sha256 be93030cd18bfdd32853cd9e324ec0bdc49d3f34bff58ae7cfdd5b7a7fa6b14d: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82bcf1d8(undefined8 param_1,int param_2,int param_3,undefined4 param_4,ulonglong param_5)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  int iVar9;
  undefined8 uVar5;
  undefined4 uVar10;
  int iVar11;
  char cVar14;
  int iVar12;
  ulonglong uVar6;
  int *piVar13;
  undefined8 uVar7;
  undefined8 uVar8;
  char *pcVar15;
  longlong lVar16;
  uint uVar17;
  int iVar18;
  char *pcVar19;
  int iVar20;
  int local_6d0;
  char *local_6cc;
  int local_6c8;
  char *local_6c4;
  char local_6c0;
  undefined1 auStack_6bf [151];
  uint local_628;
  uint local_5f8;
  undefined **local_530;
  undefined1 local_52c;
  undefined **local_420;
  undefined1 local_41c;
  char local_310;
  undefined1 auStack_30f [255];
  undefined1 auStack_210 [308];
  uint local_dc;
  
  iVar9 = FUN_82efc8dc();
  iVar18 = iVar9 + 0x3c8;
  func_0x8324bda4(iVar18);
  *(undefined4 *)(iVar9 + 0x3e4) = 1;
  if (param_3 == -1) {
    param_3 = param_2;
  }
  *(undefined4 *)(iVar9 + 0x24) = param_4;
  *(undefined4 *)(iVar9 + 0x9e8) = 0;
  uVar10 = *(undefined4 *)(iVar9 + 0x28);
  *(byte *)(iVar9 + 0x3f0) = *(byte *)(iVar9 + 0x3f0) | 0x20;
  uVar5 = func_0x8279c6c8();
  func_0x8279d358(uVar10);
  if (param_3 == 0xf41dc) {
    *(undefined4 *)(iVar9 + 0x3ec) = 1;
    goto LAB_82bcfadc;
  }
  *(undefined4 *)(iVar9 + 0x974) = *(undefined4 *)(&DAT_83542194 + *(int *)(iVar9 + 0x14) * 0x50e8);
  uVar10 = func_0x82c46220();
  *(undefined4 *)(iVar9 + 0x3f4) = uVar10;
  *(int *)(iVar9 + 0x18) = param_3;
  iVar11 = param_3 / 100 + (param_3 >> 0x1f);
  *(int *)(iVar9 + 0x20) = param_3 + (iVar11 - (iVar11 >> 0x1f)) * -100;
  if (DAT_83574928 == 0xd) {
    param_3 = param_3 / 100;
    *(int *)(iVar9 + 0x1c) = param_3;
    if (((((699 < param_3) && (param_3 < 0x3a2)) || ((0x2d6 < param_3 && (param_3 < 0x38e)))) ||
        (((0x3dd < param_3 && (param_3 < 0x3e0)) || ((0x5d7 < param_3 && (param_3 < 0x5da)))))) &&
       (iVar11 = func_0x82ed16f0(param_3,&local_6c0), iVar11 != 0)) {
      *(uint *)(iVar9 + 0x1c) = local_5f8 >> 0x15;
    }
  }
  else {
    if ((((DAT_83574a00 == 0) || (*(int *)(DAT_83574a00 + 8) != 1)) ||
        (cVar14 = func_0x82ee8980(), cVar14 == '\x0f')) ||
       (cVar14 = func_0x82ee8980(DAT_83574a00), cVar14 == '\n')) {
      *(int *)(iVar9 + 0x1c) = param_3 / 100;
      if ((((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) &&
          (uVar17 = *(uint *)(&DAT_835420a0 + *(int *)(iVar9 + 0x14) * 0x50e8), uVar17 != 0)) ||
         (uVar17 = *(uint *)(&DAT_835420d0 + *(int *)(iVar9 + 0x14) * 0x50e8) >> 0x15, uVar17 != 0))
      {
        *(uint *)(iVar9 + 0x1c) = uVar17;
      }
      local_628 = *(uint *)(iVar9 + 0x1c);
      if ((0x5db < (int)local_628) && ((int)local_628 < 2000)) {
        local_628 = local_628 - 0x5dc;
      }
    }
    else {
      iVar11 = param_2 / 100;
      lVar16 = (longlong)iVar11;
      *(int *)(iVar9 + 0x1c) = iVar11;
      if ((0x5db < iVar11) && (iVar11 < 2000)) {
        lVar16 = lVar16 + -0x5dc;
      }
      *(int *)(iVar9 + 0x1c) = (int)lVar16;
      iVar11 = func_0x82ed16f0(lVar16,&local_6c0);
      if ((iVar11 == 0) ||
         ((((DAT_83574902 == '\x01' || (DAT_83574902 == '\x02')) || (local_628 == 0)) &&
          (local_628 = local_5f8 >> 0x15, local_628 == 0)))) goto LAB_82bcf458;
    }
    *(uint *)(iVar9 + 0x1c) = local_628;
  }
LAB_82bcf458:
  iVar11 = *(int *)(iVar9 + 0x1c);
  if ((iVar11 < 0x56e) || (bVar4 = true, 0x56f < iVar11)) {
    bVar4 = false;
  }
  if ((((iVar11 < 700) || (0x3a1 < iVar11)) && ((iVar11 < 0x2d7 || (0x38d < iVar11)))) &&
     (((iVar11 < 0x3de || (0x3df < iVar11)) && ((iVar11 < 0x5d8 || (0x5d9 < iVar11)))))) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  if ((iVar11 < 0x4b0) || (bVar2 = true, 0x4d7 < iVar11)) {
    bVar2 = false;
  }
  local_6cc = (char *)0x0;
  param_2 = param_2 / 100;
  local_6d0 = 0;
  pcVar19 = (char *)0x0;
  if ((param_2 < 0x514) || (bVar1 = true, 0x563 < param_2)) {
    bVar1 = false;
  }
  local_310 = '\0';
  FUN_82efca20(auStack_30f,0,0xff);
  iVar11 = DAT_83444460;
  if (bVar1) {
    if ((DAT_83444460 == 0) || ((*(uint *)(DAT_83444460 + 0x98) & 0x80000000) == 0)) {
      func_0x82ecf980(0x10001,0);
      *(undefined4 *)(iVar9 + 0x9e8) = 1;
      func_0x8279d358(uVar5);
      *(undefined4 *)(iVar9 + 0x3e4) = 0;
      func_0x8324bdb4(iVar18);
      return 0;
    }
    iVar20 = param_2;
    if (param_2 < 0x514) {
LAB_82bcf680:
      if (0x53b < param_2) {
LAB_82bcf688:
        if (param_2 < 0x564) goto LAB_82bcf698;
      }
      iVar20 = 0;
    }
    else {
      if (param_2 < 0x564) {
        iVar12 = func_0x8280c9d8(DAT_83444460,param_2);
        if (iVar12 < 1) {
          func_0x82ecf980(0x10002,param_2);
          *(undefined4 *)(iVar9 + 0x9e8) = 1;
          func_0x8279d358(uVar5);
          *(undefined4 *)(iVar9 + 0x3e4) = 0;
          func_0x8324bdb4(iVar18);
          return 0;
        }
        iVar12 = func_0x8280ca98(iVar11,param_2,&local_310,0x100);
        if (iVar12 == 0) {
          func_0x82ecf980(0x10003,param_2);
          *(undefined4 *)(iVar9 + 0x9e8) = 1;
          func_0x8279d358(uVar5);
          *(undefined4 *)(iVar9 + 0x3e4) = 0;
          func_0x8324bdb4(iVar18);
          return 0;
        }
        if (local_310 == '\0') {
          func_0x82ecf980(0x10002,param_2);
          *(undefined4 *)(iVar9 + 0x9e8) = 1;
          func_0x8279d358(uVar5);
          *(undefined4 *)(iVar9 + 0x3e4) = 0;
          func_0x8324bdb4(iVar18);
          return 0;
        }
        *(int *)(iVar9 + 0x9cc) = param_2;
        pcVar19 = &local_310;
        local_6cc = &local_310;
        do {
          cVar14 = *local_6cc;
          local_6cc = local_6cc + 1;
        } while (cVar14 != '\0');
        local_6cc = local_6cc + (-1 - (int)&local_310);
        local_6d0 = param_2;
      }
      if (param_2 < 0x514) goto LAB_82bcf680;
      if (0x53b < param_2) goto LAB_82bcf688;
    }
LAB_82bcf698:
    iVar12 = func_0x8280c9d8(iVar11,iVar20);
    if (iVar12 < 1) {
LAB_82bcf8c0:
      func_0x82ecf980(0x10002,iVar20);
      *(undefined4 *)(iVar9 + 0x9e8) = 1;
      func_0x8279d358(uVar5);
      *(undefined4 *)(iVar9 + 0x3e4) = 0;
      func_0x8324bdb4(iVar18);
      return 0;
    }
    local_6c0 = '\0';
    FUN_82efca20(auStack_6bf,0,0xff);
    iVar11 = func_0x8280ca98(iVar11,iVar20,&local_6c0,0x100);
    if (iVar11 == 0) {
      func_0x82ecf980(0x10003,iVar20);
      *(undefined4 *)(iVar9 + 0x9e8) = 1;
      func_0x8279d358(uVar5);
      *(undefined4 *)(iVar9 + 0x3e4) = 0;
      func_0x8324bdb4(iVar18);
      return 0;
    }
    if (local_6c0 == '\0') goto LAB_82bcf8c0;
    local_6c4 = &local_6c0;
    do {
      cVar14 = *local_6c4;
      local_6c4 = local_6c4 + 1;
    } while (cVar14 != '\0');
    *(int *)(iVar9 + 0x9d0) = iVar20;
    local_420 = (undefined **)&DAT_82003d9c;
    local_6c4 = local_6c4 + (-1 - (int)&local_6c0);
    local_41c = 0;
    local_6c8 = iVar20;
    func_0x827a37a0(&local_420,0xffffffff82135980,&local_6c0,param_2);
    uVar6 = func_0x82220188(0x160);
    if ((uVar6 & 0xffffffff) == 0) {
      piVar13 = (int *)0x0;
    }
    else {
      piVar13 = (int *)func_0x82c94320(uVar6,2,*(undefined4 *)(iVar9 + 0x28));
    }
    *(int **)(iVar9 + 0x9dc) = piVar13;
    iVar11 = *piVar13;
    uVar7 = func_0x82822f48(&local_420);
    (**(code **)(iVar11 + 0xc))(*(undefined4 *)(iVar9 + 0x9dc),uVar7,&local_6c8,9);
    iVar11 = func_0x82ed16f0(param_2,auStack_210);
    if (((iVar11 != 0) && (199 < local_dc >> 0x10)) && (local_dc >> 0x10 < 0xdd)) {
      func_0x827a37a0(&local_420,0xffffffff82135970,&local_6c0);
      uVar6 = func_0x82220188(0x160);
      if ((uVar6 & 0xffffffff) == 0) {
        piVar13 = (int *)0x0;
      }
      else {
        piVar13 = (int *)func_0x82c94320(uVar6,2,9);
      }
      *(int **)(iVar9 + 0x9e0) = piVar13;
      iVar11 = *piVar13;
      uVar7 = func_0x82822f48(&local_420);
      (**(code **)(iVar11 + 0xc))(*(undefined4 *)(iVar9 + 0x9e0),uVar7,&local_6c8,9);
    }
    local_420 = &PTR_FUN_820012a0;
  }
  pcVar15 = *(char **)(iVar9 + 0x1c);
  *(undefined4 *)(iVar9 + 0x30) = 0xffffffff;
  if ((((499 < (int)pcVar15) && ((int)pcVar15 < 0x2b1)) &&
      (((int)pcVar15 < 0x208 || (0x219 < (int)pcVar15)))) &&
     (((int)pcVar15 < 0x245 || (0x24c < (int)pcVar15)))) {
    *(undefined4 *)(iVar9 + 0x30) = 0xf7fff0ff;
  }
  local_530 = (undefined **)&DAT_82003d9c;
  local_52c = 0;
  if ((bVar2 || bVar3) || bVar4) {
    func_0x827a37a0(&local_530,0xffffffff82135960);
  }
  else {
    if ((bVar1) && (pcVar19 != (char *)0x0)) {
      uVar7 = 0xffffffff8213594c;
      pcVar15 = pcVar19;
    }
    else {
      uVar7 = 0xffffffff82135938;
    }
    func_0x827a37a0(&local_530,uVar7,pcVar15);
  }
  if ((param_5 & 1) != 0) {
    uVar10 = *(undefined4 *)(iVar9 + 0x2c);
    uVar7 = func_0x8279c6c8();
    func_0x8279d358(uVar10);
    *(undefined4 *)(iVar9 + 0x3c) = 0;
    if ((bVar1) && (pcVar19 != (char *)0x0)) {
      uVar6 = func_0x82220188(0x160);
      if ((uVar6 & 0xffffffff) == 0) {
        piVar13 = (int *)0x0;
      }
      else {
        piVar13 = (int *)func_0x82c94320(uVar6,2,*(undefined4 *)(iVar9 + 0x2c));
      }
      *(int **)(iVar9 + 0x38) = piVar13;
      iVar11 = *piVar13;
      uVar8 = func_0x82822f48(&local_530);
      (**(code **)(iVar11 + 0xc))(*(undefined4 *)(iVar9 + 0x38),uVar8,&local_6d0,9);
    }
    else {
      uVar6 = func_0x82220188(0x48);
      if ((uVar6 & 0xffffffff) == 0) {
        piVar13 = (int *)0x0;
      }
      else {
        piVar13 = (int *)func_0x827a9428(uVar6,2,*(undefined4 *)(iVar9 + 0x2c));
      }
      *(int **)(iVar9 + 0x38) = piVar13;
      iVar11 = *piVar13;
      uVar8 = func_0x82822f48(&local_530);
      (**(code **)(iVar11 + 0x10))(*(undefined4 *)(iVar9 + 0x38),uVar8,8);
    }
    func_0x8279d358(uVar7);
  }
  if ((bVar2 || bVar3) || bVar4) {
    if ((*(int *)(iVar9 + 0x3f8) == 0) && ((param_5 & 0x2000) != 0)) {
      iVar11 = *(int *)(iVar9 + 0x14) * 0x50;
      if (*(int *)(&DAT_833e0428 + iVar11) == 0) {
        if (bVar3) goto LAB_82bcfaac;
        uVar6 = 0xffffffffffffffff;
      }
      else {
        if (!bVar3) {
          *(int *)(iVar9 + 0x3f8) = *(int *)(&DAT_833e0428 + iVar11);
          *(undefined4 *)(&DAT_833e0428 + iVar11) = 0;
          func_0x827e4228(*(undefined4 *)(iVar9 + 0x3f8));
          goto LAB_82bcfad4;
        }
LAB_82bcfaac:
        uVar6 = (ulonglong)*(uint *)(iVar9 + 0x1c);
      }
      uVar10 = func_0x827e6e90(*(int *)(iVar9 + 0x14),*(undefined4 *)(iVar9 + 0x28),uVar6);
      *(undefined4 *)(iVar9 + 0x3f8) = uVar10;
      func_0x827e4228(uVar10);
    }
  }
  else {
    *(undefined4 *)(iVar9 + 0x3f8) = 0;
  }
LAB_82bcfad4:
  local_530 = &PTR_FUN_820012a0;
  *(undefined4 *)(iVar9 + 0x3ec) = 0;
LAB_82bcfadc:
  func_0x8279d358(uVar5);
  *(undefined4 *)(iVar9 + 0x3e4) = 0;
  func_0x8324bdb4(iVar18);
  return 1;
}

