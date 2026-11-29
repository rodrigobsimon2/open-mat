// rea decompile_all
// name: FUN_82c63b10
// address: 0x82c63b10
// body: available
// range: 0x82c63b10-0x82c63f5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b21e41d04f94749a2750c6046079a9464ca59d49eef6139c651980aa92508a9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c63ba0 to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c63f5c to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/post_bout_probe/seeds.tsv (sha256 8c90072c7c0ecbdd42a4fff443ff845f1e91a2013ad99238a23c64350a42844c: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c63b10(undefined8 param_1,longlong param_2,ulonglong param_3)

{
  uint uVar1;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  undefined8 uVar2;
  int iVar7;
  uint uVar8;
  undefined8 uVar3;
  char cVar9;
  int *piVar10;
  uint uVar11;
  uint local_140 [4];
  int local_130;
  int local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  uint local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  int local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined1 auStack_e0 [80];
  undefined1 auStack_90 [144];
  
  puVar4 = (undefined4 *)FUN_82efc8fc();
  if ((param_3 & 0xffffffff) == 0) {
    puVar4[2] = 0;
    *puVar4 = 0xffffffff;
    puVar4[3] = 0xffffffff;
    puVar4[1] = 2;
    puVar4[5] = 0;
    puVar4[6] = 0;
    puVar4[4] = 0;
    puVar4[8] = 8;
    puVar4[7] = 0;
    puVar4[9] = 1;
    puVar4[10] = 0;
    puVar4[0xb] = 0xffffffff;
    puVar4[0xc] = 0;
    puVar4[0xd] = 0;
    puVar4[0xe] = 0;
    puVar4[0xf] = 0xffffffff;
    puVar4[0x10] = 0xffffffff;
    puVar4[0x11] = 0xffffffff;
    puVar4[0x12] = 0;
    puVar4[0x13] = 0;
    FUN_82efc94c();
    return;
  }
  iVar6 = (int)param_3;
  local_128 = 0;
  local_130 = -1;
  local_12c = 2;
  uVar8 = 0;
  local_124 = 0xffffffff;
  local_120 = 0;
  local_11c = 0;
  local_114 = 0;
  local_118 = 0;
  local_110 = 8;
  local_10c = 1;
  local_108 = 0;
  local_104 = 0xffffffff;
  local_100 = 0;
  local_fc = 0;
  local_f8 = 0;
  local_f4 = 0xffffffff;
  local_f0 = 0xffffffff;
  local_ec = -1;
  local_e8 = 0;
  local_e4 = 0;
  piVar10 = (int *)param_2;
  if (*(int *)(iVar6 + 4) == 0) {
    FUN_82efcac0(&local_130,param_2 + 0x6130,0x50);
    local_118 = (**(code **)(*piVar10 + 0x17c))(param_2);
    uVar8 = 0;
    goto LAB_82c63e98;
  }
  uVar1 = (uint)LZCOUNT(*(undefined4 *)(iVar6 + 8)) >> 5;
  iVar5 = (**(code **)(*piVar10 + 0x17c))(param_2);
  if (iVar5 == 0) {
    uVar11 = 0;
  }
  else {
    uVar11 = (uint)(uVar1 == 0);
  }
  uVar3 = func_0x82c1e4f8(*(undefined4 *)((uVar11 + 1) * 4 + iVar6));
  iVar6 = (int)uVar3;
  if (iVar6 < 0xd4) {
    if ((0xd1 < iVar6) || ((199 < iVar6 && (iVar6 < 0xca)))) {
      if ((piVar10[0x1b24] == 0) ||
         ((piVar10[0x1b0e] != 0 || ((piVar10[0xb25] == 0 && (piVar10[0xb26] == 0)))))) {
        uVar2 = func_0x82ba3240(auStack_90,param_2,0xffffffffffffffff);
        FUN_82efcac0(&local_130,uVar2,0x50);
        uVar8 = (uint)(piVar10[0x3dc] == 1);
      }
      else {
        func_0x82b7fe00(auStack_90,&local_130,0x198b);
        uVar8 = (uint)(piVar10[0x3dc] == 1);
      }
    }
  }
  else if ((2999 < iVar6) && (iVar6 < 0xbba)) {
    iVar5 = (**(code **)(*piVar10 + 0xbc))(param_2);
    if ((iVar5 < 0) || (9 < iVar5)) {
      iVar5 = 0;
    }
    else {
      iVar5 = *(int *)((iVar5 + 0x5f) * 4 + DAT_83574a08);
    }
    iVar7 = func_0x82b96218(param_2);
    if ((iVar7 == 0) && ((iVar5 == 0 || (iVar7 = func_0x82b96218(iVar5), iVar7 == 0)))) {
      if ((piVar10[0xe7b] == 0) && ((iVar5 == 0 || (*(int *)(iVar5 + 0x39ec) == 0))))
      goto LAB_82c63e24;
      uVar2 = func_0x82d68000(param_2);
      uVar2 = func_0x82b9e800(param_2,uVar2);
    }
    else {
      uVar2 = func_0x82d68000(param_2);
      uVar2 = FUN_82b96d70(param_2,uVar2);
    }
    func_0x82b7fe00(auStack_e0,&local_130,uVar2);
    uVar8 = (**(code **)(*piVar10 + 0x180))(param_2);
  }
LAB_82c63e24:
  cVar9 = func_0x82b6f5d8(&local_130);
  if (((cVar9 != '\0') && (0 < iVar6)) && (DAT_83577bd8 != 0)) {
    local_140[0] = 0;
    uVar3 = func_0x82efae98(DAT_83577bd8,uVar3,local_140);
    func_0x82b7fe00(auStack_e0,&local_130,uVar3);
    uVar8 = local_140[0];
    if (uVar1 != 0) {
      uVar8 = (**(code **)(*piVar10 + 0x17c))(param_2);
    }
  }
LAB_82c63e98:
  if ((*(int *)(piVar10[0x1bb9] + 0x4dc) != 2) &&
     (((local_12c == 2 &&
       (((((0 < local_130 && (local_130 < 9)) ||
          ((local_130 == 0x2b || ((local_130 == 0x2c || (local_130 == 0x2d)))))) ||
         (local_130 == 0x30)) || (local_130 == 0x2f)))) ||
      (((local_ec == 1 || (local_ec == 0x14)) || (local_ec == 0x1c)))))) {
    uVar3 = func_0x82ba9f78(auStack_e0,param_2,&local_130);
    FUN_82efcac0(&local_130,uVar3,0x50);
  }
  cVar9 = func_0x82904660(&local_130);
  if (cVar9 != '\0') {
    local_118 = uVar8;
  }
  FUN_82efcac0(puVar4,&local_130,0x50);
  FUN_82efc94c(puVar4);
  return;
}

