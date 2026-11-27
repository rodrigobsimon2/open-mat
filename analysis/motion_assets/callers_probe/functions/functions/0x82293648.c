// rea decompile_all
// name: FUN_82293648
// address: 0x82293648
// body: available
// range: 0x82293648-0x82293bc7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82293648(int param_1,int param_2,int param_3,int param_4,undefined4 param_5)

{
  int iVar1;
  undefined8 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iStack00000014;
  int iStack0000001c;
  int iStack00000024;
  int iStack0000002c;
  undefined4 uStack00000034;
  int local_474;
  undefined4 auStack_470 [256];
  int local_70;
  undefined4 local_6c;
  int local_68;
  int local_64;
  undefined4 local_60;
  uint local_5c;
  int local_58;
  undefined4 local_54;
  int local_50;
  int local_4c;
  int local_48;
  undefined4 local_44;
  uint local_40;
  int local_3c;
  undefined4 local_38;
  int local_34;
  int local_30;
  int local_2c;
  uint local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  if (((param_2 == 0) || (param_3 == 0)) || (param_4 == 0)) {
    uVar2 = 0;
  }
  else {
    iStack00000014 = param_1;
    iStack0000001c = param_2;
    iStack00000024 = param_3;
    iStack0000002c = param_4;
    uStack00000034 = param_5;
    uVar3 = func_0x829f93f8(param_2);
    *(undefined4 *)(iStack00000014 + 0x548) = uStack00000034;
    local_6c = func_0x822a3db0(uVar3,5,*(undefined4 *)(iStack0000002c + 0x14));
    uVar3 = (**(code **)(**(int **)(param_2 + 8) + 0x48))(*(undefined4 *)(param_2 + 8),local_6c);
    *(undefined4 *)(iStack00000014 + 0x540) = uVar3;
    if (*(int *)(iStack00000014 + 0x540) == 0) {
      uVar2 = 0;
    }
    else {
      local_70 = 0;
      local_474 = 0;
      iVar1 = **(int **)(iStack0000002c + 0x20);
      local_28 = (uint)*(byte *)(iStack0000002c + 3);
      if (local_28 == 0x30) {
        *(undefined4 *)(iStack00000014 + 0x54c) = 0;
        local_68 = FUN_827a4b28(iVar1,0,0,0);
        local_5c = (uint)*(ushort *)(local_68 + 2);
        local_60 = func_0x82d619d8(*(undefined4 *)(iStack00000014 + 0x540));
        if (*(int *)(iStack00000014 + 0x548) < 4) {
          local_70 = func_0x8228ae38(local_60,*(undefined4 *)(iStack00000014 + 0x548));
        }
        else if (*(int *)(iStack00000014 + 0x548) < 0xc) {
          local_70 = func_0x8228ae48(local_60,(ulonglong)*(uint *)(iStack00000014 + 0x548) - 4);
        }
        else if (*(int *)(iStack00000014 + 0x548) < 0x14) {
          local_70 = func_0x8228ae58(local_60,(ulonglong)*(uint *)(iStack00000014 + 0x548) - 0xc);
        }
        else if (*(int *)(iStack00000014 + 0x548) < 0x1c) {
          local_70 = func_0x8228ae68(local_60,(ulonglong)*(uint *)(iStack00000014 + 0x548) - 0x14);
        }
        else if (*(int *)(iStack00000014 + 0x548) < 0x1e) {
          local_70 = func_0x8228ae78(local_60,(ulonglong)*(uint *)(iStack00000014 + 0x548) - 0x1c);
        }
        if (local_70 == 0) {
          return 0;
        }
        local_64 = *(int *)(local_68 + 4);
        for (local_58 = 0; local_58 < (int)local_5c; local_58 = local_58 + 1) {
          local_50 = func_0x82754e90(local_70,*(undefined4 *)(local_64 + 4));
          if (local_50 != -1) {
            local_54 = func_0x822363c0(local_70,local_50);
            uVar3 = func_0x828d5820(local_54);
            auStack_470[local_474] = uVar3;
            local_474 = local_474 + 1;
          }
          local_64 = local_64 + (uint)*(ushort *)(local_64 + 2);
        }
      }
      else {
        if (local_28 != 0x31) {
          return 0;
        }
        *(undefined4 *)(iStack00000014 + 0x54c) = 1;
        local_44 = func_0x830f3ab0(*(undefined4 *)(iStack00000014 + 0x540));
        local_70 = func_0x8228ae28(local_44,*(undefined4 *)(iStack00000014 + 0x548));
        if (local_70 == 0) {
          return 0;
        }
        local_4c = FUN_827a4b28(iVar1,0,0,0);
        local_40 = (uint)*(ushort *)(local_4c + 2);
        local_48 = *(int *)(local_4c + 4);
        for (local_3c = 0; local_3c < (int)local_40; local_3c = local_3c + 1) {
          uVar3 = *(undefined4 *)(local_48 + 4);
          uVar2 = func_0x8228ae28(local_44,*(undefined4 *)(iStack00000014 + 0x548));
          iVar4 = func_0x82754e90(uVar2,uVar3);
          local_34 = iVar4;
          if (iVar4 != -1) {
            uVar2 = func_0x8228ae28(local_44,*(undefined4 *)(iStack00000014 + 0x548));
            local_38 = func_0x822363c0(uVar2,iVar4);
            uVar3 = func_0x828d5820(local_38);
            auStack_470[local_474] = uVar3;
            local_474 = local_474 + 1;
          }
          local_48 = local_48 + (uint)*(ushort *)(local_48 + 2);
        }
      }
      local_30 = func_0x82220188(0x150);
      if (local_30 == 0) {
        local_24 = 0;
      }
      else {
        local_24 = func_0x82248818(local_30);
      }
      *(undefined4 *)(iStack00000014 + 0x544) = local_24;
      (**(code **)(**(int **)(iStack00000014 + 0x544) + 0x28))
                (0x3ff0000000000000,*(undefined4 *)(iStack00000014 + 0x544),local_70,auStack_470,
                 local_474);
      if (iVar1 != 0) {
        local_2c = func_0x82220188(0x2f0);
        if (local_2c == 0) {
          local_20 = 0;
        }
        else {
          local_20 = func_0x822884f8(local_2c);
        }
        *(undefined4 *)(iStack00000014 + 0x3b0) = local_20;
        func_0x829741a8(*(undefined4 *)(iStack00000014 + 0x3b0),1);
        (**(code **)(**(int **)(iStack00000014 + 0x3b0) + 0xc))
                  (*(undefined4 *)(iStack00000014 + 0x3b0),*(undefined4 *)(iStack00000014 + 0x544),0
                   ,0);
        func_0x8228ab48(*(undefined4 *)(iStack00000014 + 0x3b0),iStack00000014);
        func_0x8293b6d0(*(undefined4 *)(iStack00000014 + 0x3b0),1);
      }
      func_0x829741a8(iStack00000014 + 0xc0,1);
      func_0x8293b6d0(iStack00000014 + 0xc0,1);
      func_0x8228e8c8(iStack00000014,iStack0000001c,iStack00000024,iStack0000002c);
      uVar2 = 1;
    }
  }
  return uVar2;
}

