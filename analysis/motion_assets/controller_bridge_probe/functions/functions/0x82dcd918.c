// rea decompile_all
// name: FUN_82dcd918
// address: 0x82dcd918
// body: available
// range: 0x82dcd918-0x82dcdc23 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b9fb3608a10c48993a8d241a3def90780b5104470945d1f005eb3dc2597c15f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/controller_bridge_probe/seeds.tsv (sha256 824074224d8643dd6a05a2c54188e6a497f47b5d8a7f9e2e0b04791076acdf84: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82dcd918(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int *piVar1;
  undefined4 *puVar3;
  undefined8 uVar2;
  int iVar4;
  char cVar5;
  undefined1 auStack_1b0 [36];
  undefined4 local_18c;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 uStack_17c;
  undefined4 local_178;
  undefined4 uStack_174;
  undefined4 local_170;
  undefined4 uStack_16c;
  undefined4 local_168;
  undefined4 uStack_164;
  undefined4 local_160;
  undefined4 uStack_15c;
  undefined4 local_158;
  undefined4 uStack_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined1 auStack_130 [80];
  undefined1 auStack_e0 [80];
  undefined1 auStack_90 [144];
  
  puVar3 = (undefined4 *)FUN_82efc908();
  piVar1 = (int *)param_2;
  iVar4 = piVar1[1];
  if (*(int *)(*(int *)(iVar4 + 0x6ee4) + 0x334) == 3) {
    uVar2 = func_0x82b9c7e8(iVar4,*(int *)(iVar4 + 0x6ee4) + 0x330);
    iVar4 = func_0x82b97330(iVar4,uVar2);
  }
  else {
    uVar2 = func_0x82b994e8();
    iVar4 = func_0x82b99578(iVar4,uVar2);
  }
  if (((iVar4 == 0) || (*(short *)(iVar4 + 8) != 0x207)) &&
     ((iVar4 = func_0x822c1278(piVar1[1],(ulonglong)*(uint *)(piVar1[1] + 0x6ee4) + 0x330),
      iVar4 == 0 || (*(short *)(iVar4 + 8) != 0x208)))) {
    local_178 = 0;
    local_180 = 0xffffffff;
    local_170 = 0;
    uStack_17c = 2;
    uStack_164 = 0;
    uStack_174 = 0xffffffff;
    uStack_16c = 0;
    local_168 = 0;
    local_160 = 8;
    uStack_15c = 1;
    local_158 = 0;
    uStack_154 = 0xffffffff;
    local_150 = 0;
    local_14c = 0;
    local_148 = 0;
    local_144 = 0xffffffff;
    local_140 = 0xffffffff;
    local_13c = 0xffffffff;
    local_138 = 0;
    local_134 = 0;
    iVar4 = func_0x82d72028(param_2,param_3);
    if ((iVar4 != 0) || (iVar4 = func_0x82d72c00(param_2,param_3), iVar4 != 0)) {
      if ((*(int *)(piVar1[1] + 0x6c38) != 0) && (iVar4 = func_0x82b9a478(piVar1[1],0), iVar4 != 0))
      {
        param_3 = func_0x82d70ff8(param_2,param_3);
      }
      uVar2 = func_0x82dccbd0(auStack_90,param_2,param_3,0);
      uVar2 = func_0x82dc7d20(auStack_e0,param_2,uVar2,0);
      FUN_82efcac0(auStack_130,uVar2,0x50);
      cVar5 = func_0x82904660(auStack_130);
      if (cVar5 != '\0') {
        FUN_82efcac0(&local_180,auStack_130,0x50);
      }
      local_18c = (undefined4)param_3;
      local_184 = 0;
      FUN_82efcac0(auStack_1b0,&local_150,0x20);
      uVar2 = func_0x82dccd88(auStack_90,param_2,CONCAT44(local_180,uStack_17c),
                              CONCAT44(local_178,uStack_174),CONCAT44(local_170,uStack_16c),
                              CONCAT44(local_168,uStack_164),CONCAT44(local_160,uStack_15c),
                              CONCAT44(local_158,uStack_154));
      uVar2 = func_0x82dc7d20(auStack_e0,param_2,uVar2,0);
      FUN_82efcac0(auStack_130,uVar2,0x50);
      cVar5 = func_0x82904660(auStack_130);
      if (cVar5 != '\0') {
        FUN_82efcac0(&local_180,auStack_130,0x50);
      }
    }
    uVar2 = (**(code **)(*piVar1 + 400))(auStack_e0,param_2,&local_180);
    FUN_82efcac0(&local_180,uVar2,0x50);
    local_168 = (**(code **)(*(int *)piVar1[1] + 0x180))();
    FUN_82efcac0(puVar3,&local_180,0x50);
  }
  else {
    puVar3[2] = 0;
    *puVar3 = 0xffffffff;
    puVar3[4] = 0;
    puVar3[1] = 2;
    puVar3[7] = 0;
    puVar3[3] = 0xffffffff;
    puVar3[5] = 0;
    puVar3[6] = 0;
    puVar3[8] = 8;
    puVar3[9] = 1;
    puVar3[10] = 0;
    puVar3[0xb] = 0xffffffff;
    puVar3[0xc] = 0;
    puVar3[0xd] = 0;
    puVar3[0xe] = 0;
    puVar3[0xf] = 0xffffffff;
    puVar3[0x10] = 0xffffffff;
    puVar3[0x11] = 0xffffffff;
    puVar3[0x12] = 0;
    puVar3[0x13] = 0;
  }
  return puVar3;
}

