// rea decompile_all
// name: FUN_82ba5c28
// address: 0x82ba5c28
// body: available
// range: 0x82ba5c28-0x82ba5ec7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ba5c28(int param_1)

{
  int iVar1;
  char cVar3;
  int iVar2;
  double dVar4;
  undefined1 auStack_d8 [24];
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined1 auStack_38 [32];
  
  iVar2 = *(int *)(param_1 + 0x6f14);
  local_b8 = 0;
  local_c0 = 0xffffffff;
  dVar4 = 0.0;
  local_b0 = 0;
  local_a4 = 0;
  local_bc = 2;
  local_b4 = 0xffffffff;
  local_ac = 0;
  local_a8 = 0;
  local_a0 = 8;
  local_9c = 1;
  local_98 = 0;
  local_94 = 0xffffffff;
  local_90 = 0;
  local_8c = 0;
  local_88 = 0;
  local_84 = 0xffffffff;
  local_80 = 0xffffffff;
  local_7c = 0xffffffff;
  local_78 = 0;
  local_74 = 0;
  FUN_82efcac0(&local_70,param_1 + 0x59d4,0x50);
  cVar3 = func_0x82b6f5d8(&local_70);
  if (cVar3 == '\0') {
    cVar3 = func_0x82904660(&local_c0);
    if (cVar3 != '\0') {
      FUN_82efcac0(auStack_d8,auStack_38,0x18);
      cVar3 = func_0x82b7be60(&local_c0,local_70,local_68,local_60,local_58,local_50,local_48,
                              local_40);
      if (cVar3 != '\0') goto LAB_82ba5d5c;
    }
    if ((((*(int *)(param_1 + 0x5ddc) == 0) && (*(int *)(iVar2 + 0x88) == 0)) &&
        (*(int *)(iVar2 + 0x580) == 0)) && (*(int *)(iVar2 + 0x57c) == 0)) {
      return 0;
    }
  }
LAB_82ba5d5c:
  iVar2 = func_0x82c8be48(param_1);
  if (*(int *)(iVar2 + 200) != 0) {
    return 0;
  }
  if (*(int *)(param_1 + 0x3ca0) == 3) {
    return 0;
  }
  if (*(int *)(param_1 + 0x3c08) == 1) {
    return 0;
  }
  if (*(int *)(param_1 + 0x3c1c) != 0) {
    return 0;
  }
  iVar2 = *(int *)(param_1 + 0x6f0c);
  FUN_82efcac0(&local_70,param_1 + 0x5934,0x50);
  if (iVar2 == 0) {
    return 1;
  }
  cVar3 = func_0x82b6f5d8(&local_70);
  if (cVar3 != '\0') {
    return 1;
  }
  if (*(int *)(param_1 + 0x5dd4) != 0) {
    return 1;
  }
  if ((double)*(float *)(param_1 + 0x5c94) <= dVar4) {
    return 1;
  }
  if (*(int *)(iVar2 + 0x88) != 0) {
    return 1;
  }
  if (*(int *)(iVar2 + 0x580) != 0) {
    return 1;
  }
  if (*(int *)(iVar2 + 0x57c) != 0) {
    return 1;
  }
  iVar2 = FUN_82b8f880(param_1,8);
  if (iVar2 == 0) {
    return 1;
  }
  if (*(short *)(iVar2 + 10) != 0x25b) {
    return 1;
  }
  if (*(int *)(param_1 + 0x6c60) != -1) {
    if (*(short *)(iVar2 + 4) != 600) goto LAB_82ba5e3c;
    if (*(int *)(param_1 + 0x6c60) != -1) {
      return 1;
    }
  }
  if (*(short *)(iVar2 + 4) != 600) {
    return 1;
  }
  iVar2 = *(int *)(param_1 + 0x3c28);
  iVar1 = iVar2 / 10 + (iVar2 >> 0x1f);
  if (iVar2 + (iVar1 - (iVar1 >> 0x1f)) * -10 != 3) {
    return 0;
  }
LAB_82ba5e3c:
  if ((*(int *)(*(int *)(param_1 + 0x6f0c) + 0x580) == 0) &&
     (*(int *)(*(int *)(param_1 + 0x6f0c) + 0x57c) == 0)) {
    return 0;
  }
  return 1;
}

