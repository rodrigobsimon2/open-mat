// rea decompile_all
// name: FUN_82d16d68
// address: 0x82d16d68
// body: available
// range: 0x82d16d68-0x82d171d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4bbb710228889f5c6cea28279916814737b49cc99b0d03131d8e949d580e339
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d16df4 to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d16fb8 to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d17010 to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d1713c to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d171d0 to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/fight_position_probe/seeds.tsv (sha256 3edb0201b9b5e376394c2c0441cf53cc272655285706b35b329bcec189122064: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d16d68(void)

{
  int *piVar4;
  longlong lVar1;
  int iVar5;
  undefined8 uVar2;
  undefined4 uVar6;
  ushort uVar11;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined8 uVar3;
  undefined4 local_900;
  undefined4 local_8fc [3];
  undefined *local_8f0;
  undefined4 local_8ec;
  undefined4 local_8e8;
  int local_8e4;
  undefined4 local_8e0;
  undefined4 local_8dc;
  undefined *local_8d0;
  undefined4 local_8cc;
  undefined4 local_8c8;
  int local_8c4;
  undefined4 local_8c0;
  undefined4 local_8bc;
  undefined *local_8b0;
  undefined4 local_8ac;
  undefined4 local_8a8;
  undefined4 local_8a4;
  undefined4 local_8a0;
  undefined4 local_89c;
  undefined *local_890;
  undefined4 local_88c;
  undefined4 local_888;
  undefined4 local_884;
  undefined4 local_880;
  undefined4 local_87c;
  undefined *local_870;
  undefined4 local_86c;
  undefined4 local_868;
  undefined4 local_864;
  undefined4 local_860;
  undefined4 local_85c;
  undefined1 auStack_858 [2136];
  ushort uVar10;
  
  piVar4 = (int *)FUN_82efc8f4();
  func_0x82b4cc60();
  iVar9 = *(int *)(DAT_8335d4a0 + 0x3c);
  if (*(int *)(iVar9 + 0x48c) != 0) {
    if (piVar4[0x495] != 0) {
      piVar4[0x495] = 0;
      local_890 = &DAT_821462e8;
      local_88c = 0;
      local_888 = 0xffffffff;
      local_884 = 0;
      local_880 = 2;
      local_87c = 0x6e772a59;
      (**(code **)(*piVar4 + 0xe8))(piVar4,&local_890);
      FUN_82efc944();
      return;
    }
    goto LAB_82d171cc;
  }
  iVar8 = *(int *)(DAT_83574a08 + 0x17c);
  lVar1 = func_0x82b9a478(iVar8,0);
  iVar7 = -(uint)(lVar1 == 0) + 1;
  if (*(int *)(iVar9 + 8) == 0) {
    iVar5 = func_0x822f9c50(iVar9,iVar7);
    if ((iVar5 == 0) || (iVar5 = func_0x822f9c60(iVar9,iVar7), iVar5 == 0)) {
      iVar5 = func_0x822f9c50(iVar9,iVar7);
      if ((iVar5 == 0) || (iVar5 = func_0x822f9c60(iVar9,iVar7), iVar5 != 0)) {
        iVar5 = func_0x822f9c50(iVar9,iVar7);
        if ((iVar5 == 0) && (iVar5 = func_0x822f9c60(iVar9,iVar7), iVar5 != 0)) goto LAB_82d16f3c;
        iVar5 = 3;
      }
      else {
        iVar5 = 2;
      }
      uVar2 = func_0x8279c6c8();
      func_0x8279d358(0x1b);
      if ((iVar7 < 0) || (9 < iVar7)) {
        uVar6 = 0;
      }
      else {
        uVar6 = *(undefined4 *)((-(uint)(lVar1 == 0) + 0x60) * 4 + DAT_83574a08);
      }
      uVar10 = func_0x82c5d3e8(uVar6);
      uVar11 = FUN_822faa10(iVar9,iVar7);
      iVar7 = func_0x82b9a478(iVar8,0);
      if (iVar7 != 0) {
        uVar10 = uVar10 | 1;
        uVar11 = uVar11 | 1;
      }
      iVar8 = *(int *)(iVar8 + 0x664);
      local_8fc[0] = 0;
      if ((iVar8 < 0) || (1 < iVar8)) {
        uVar6 = 0;
      }
      else {
        uVar6 = *(undefined4 *)((iVar8 + 1) * 4 + DAT_83574a68);
      }
      local_900 = 0;
      iVar8 = func_0x82bb7838(uVar6,uVar10,uVar11,&local_900,local_8fc);
      if (iVar8 != 0) {
        iVar9 = func_0x82b48440(DAT_8333a048);
        uVar3 = func_0x82e0b710(local_900,iVar9 == 2);
        local_870 = &DAT_821462f0;
        FUN_82efca20(auStack_858,0,0x800);
        local_864 = 0;
        local_860 = 2;
        local_868 = 0xffffffff;
        local_86c = 0;
        local_85c = 0x6e772a59;
        func_0x827a0a78(auStack_858,0x400,uVar3);
        func_0x82d1c4f8(piVar4,&local_870);
        piVar4[0x495] = -1;
        local_870 = &DAT_82001168;
        func_0x8279d358(uVar2);
        FUN_82efc944();
        return;
      }
      if (iVar5 != 3) {
        local_8ec = 0;
        local_8e0 = 2;
        local_8f0 = &DAT_821462e8;
        local_8e8 = 0xffffffff;
        local_8e4 = 0x92312d18;
        local_8dc = 0x6e772a59;
        local_8e4 = func_0x822f9c70(iVar9);
        if ((piVar4[0x495] == 0) || (piVar4[0x495] != local_8e4)) {
          piVar4[0x495] = local_8e4;
          (**(code **)(*piVar4 + 0xe8))(piVar4,&local_8f0);
        }
        local_8f0 = &DAT_82001168;
      }
      func_0x8279d358(uVar2);
      goto LAB_82d171cc;
    }
  }
  else if ((*(int *)(iVar9 + 8) != 1) ||
          (((iVar8 = func_0x822f9c50(iVar9,iVar7), iVar8 == 0 ||
            (iVar8 = func_0x822f9c60(iVar9,iVar7), iVar8 == 0)) &&
           ((iVar8 = func_0x822f9c50(iVar9,iVar7), iVar8 != 0 ||
            (iVar8 = func_0x822f9c60(iVar9,iVar7), iVar8 == 0)))))) {
    piVar4[0x495] = 0;
    local_8b0 = &DAT_821462e8;
    local_8ac = 0;
    local_8a8 = 0xffffffff;
    local_8a0 = 2;
    local_89c = 0x6e772a59;
    local_8a4 = 0;
    (**(code **)(*piVar4 + 0xe8))(piVar4,&local_8b0);
    FUN_82efc944();
    return;
  }
LAB_82d16f3c:
  local_8d0 = &DAT_821462e8;
  local_8cc = 0;
  local_8c8 = 0xffffffff;
  local_8c4 = 0x92312d18;
  local_8c0 = 2;
  local_8bc = 0x6e772a59;
  local_8c4 = func_0x822f98e8(iVar9);
  if ((piVar4[0x495] == 0) || (piVar4[0x495] != local_8c4)) {
    piVar4[0x495] = local_8c4;
    (**(code **)(*piVar4 + 0xe8))(piVar4,&local_8d0);
    FUN_82efc944();
    return;
  }
LAB_82d171cc:
  FUN_82efc944();
  return;
}

