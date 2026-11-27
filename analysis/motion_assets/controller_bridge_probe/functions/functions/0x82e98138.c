// rea decompile_all
// name: FUN_82e98138
// address: 0x82e98138
// body: available
// range: 0x82e98138-0x82e982df inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b9fb3608a10c48993a8d241a3def90780b5104470945d1f005eb3dc2597c15f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/controller_bridge_probe/seeds.tsv (sha256 824074224d8643dd6a05a2c54188e6a497f47b5d8a7f9e2e0b04791076acdf84: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82e98138(undefined8 param_1,longlong param_2)

{
  int iVar4;
  ulonglong uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  uint local_80 [32];
  
  FUN_82efc8f0();
  iVar4 = func_0x82d71a10(param_2,0xd80000);
  if (iVar4 != 0) {
    local_80[0] = 1;
    local_80[1] = 0;
    local_80[2] = 3;
    local_80[3] = 2;
    local_80[4] = 4;
    local_80[5] = 5;
    local_80[6] = 6;
    local_80[7] = 7;
    uVar1 = func_0x82d70fb0(param_2);
    param_2 = (*(uint *)((int)local_80 + (int)((uVar1 & 0xffffffff) << 2)) - uVar1) + param_2;
    uVar2 = func_0x82d71788(param_2);
    uVar3 = func_0x82d72278(param_2);
    if ((int)uVar2 == 1) {
      uVar2 = 3;
    }
    else if ((int)uVar2 == 3) {
      uVar2 = 1;
    }
    param_2 = func_0x82d721d8(uVar3,uVar2);
  }
  iVar4 = func_0x82d726f8(param_2,0xd80000);
  if ((iVar4 != 0) || (iVar4 = func_0x82d72898(param_2,0xd80000), iVar4 != 0)) {
    iVar4 = func_0x82d71c78(param_2,0xd80000);
    if ((iVar4 == 0) && (iVar4 = func_0x82d71d70(param_2,0xd80000), iVar4 == 0)) {
      local_80[0] = 0;
      local_80[1] = 1;
      local_80[2] = 2;
      local_80[3] = 4;
      local_80[4] = 3;
      local_80[5] = 7;
      local_80[6] = 8;
      local_80[7] = 5;
      local_80[8] = 6;
      uVar1 = func_0x82d70fb0(param_2);
      param_2 = (*(uint *)((int)local_80 + (int)((uVar1 & 0xffffffff) << 2)) - uVar1) + param_2;
    }
    else {
      local_80[0] = 0;
      local_80[1] = 7;
      local_80[2] = 6;
      local_80[3] = 5;
      local_80[4] = 4;
      local_80[5] = 3;
      local_80[6] = 2;
      local_80[7] = 1;
      uVar1 = func_0x82d70fb0(param_2);
      param_2 = (*(uint *)((int)local_80 + (int)((uVar1 & 0xffffffff) << 2)) - uVar1) + param_2;
    }
  }
  return param_2;
}

