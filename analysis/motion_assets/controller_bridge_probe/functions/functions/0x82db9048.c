// rea decompile_all
// name: FUN_82db9048
// address: 0x82db9048
// body: available
// range: 0x82db9048-0x82db9247 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b9fb3608a10c48993a8d241a3def90780b5104470945d1f005eb3dc2597c15f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/controller_bridge_probe/seeds.tsv (sha256 824074224d8643dd6a05a2c54188e6a497f47b5d8a7f9e2e0b04791076acdf84: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82db9048(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int *piVar1;
  undefined4 *puVar3;
  int iVar4;
  undefined8 uVar2;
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
  undefined1 auStack_70 [112];
  
  puVar3 = (undefined4 *)FUN_82efc90c();
  iVar4 = func_0x82db0730(param_2);
  if ((iVar4 == 0) || (iVar4 = func_0x82db5b50(param_2), iVar4 == 0)) {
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
  else {
    piVar1 = (int *)param_2;
    if ((*(int *)(piVar1[1] + 0x6c38) != 0) && (iVar4 = func_0x82b9a478(piVar1[1],0), iVar4 != 0)) {
      param_3 = func_0x82d70ff8(param_2,param_3);
    }
    uVar2 = func_0x82db0a28(param_2,0);
    func_0x82d87218(&local_c0,*(undefined4 *)(piVar1[1] + 0x552c),piVar1[1],param_3,uVar2,0);
    iVar4 = func_0x82c5d2f8(piVar1[1],&local_c0);
    if (iVar4 != 0) {
      param_3 = 0xfffffffffffffffe;
    }
    local_b8 = 0;
    local_c0 = 0xffffffff;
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
    iVar4 = func_0x82d72028(param_2,param_3);
    if (iVar4 != 0) {
      uVar2 = func_0x82db5800(param_2,2);
      uVar2 = (**(code **)(*piVar1 + 0x118))(auStack_70,param_2,param_3,uVar2,0);
      FUN_82efcac0(&local_c0,uVar2,0x50);
    }
    FUN_82efcac0(puVar3,&local_c0,0x50);
  }
  return puVar3;
}

