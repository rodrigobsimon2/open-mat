// rea decompile_all
// name: FUN_82c5ef00
// address: 0x82c5ef00
// body: available
// range: 0x82c5ef00-0x82c5f03f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82c5ef00(undefined8 param_1,undefined8 param_2)

{
  code *pcVar1;
  undefined4 *puVar4;
  int iVar5;
  undefined4 uVar6;
  undefined8 uVar2;
  longlong lVar3;
  undefined8 uVar7;
  undefined8 uVar8;
  uint uVar9;
  undefined1 auStack_70 [112];
  
  puVar4 = (undefined4 *)FUN_82efc90c();
  puVar4[2] = 0;
  puVar4[4] = 0;
  puVar4[7] = 0;
  *puVar4 = 0xffffffff;
  puVar4[1] = 2;
  puVar4[3] = 0xffffffff;
  puVar4[5] = 0;
  puVar4[6] = 0;
  puVar4[8] = 8;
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
  iVar5 = FUN_822c2840(param_2);
  if (((iVar5 != 0) && (*(short *)(iVar5 + 4) == 0xc)) && (*(short *)(iVar5 + 6) == 4)) {
    pcVar1 = *(code **)(*(int *)param_2 + 0x180);
    if (*(short *)(iVar5 + 10) == 2) {
      uVar6 = (*pcVar1)(param_2);
      uVar9 = (uint)LZCOUNT(uVar6) >> 5;
      func_0x82c8be58(param_2);
      uVar2 = func_0x82c888b8();
      uVar7 = 1;
      uVar8 = 1;
    }
    else {
      lVar3 = (*pcVar1)(param_2);
      uVar9 = (uint)(lVar3 != 0);
      func_0x82c8be58(param_2);
      uVar2 = func_0x82c888b8();
      uVar7 = 2;
      uVar8 = 2;
    }
    uVar2 = FUN_82c8ad30(auStack_70,param_2,uVar2,uVar7,uVar8,0);
    FUN_82efcac0(puVar4,uVar2,0x50);
    puVar4[6] = uVar9;
  }
  return puVar4;
}

