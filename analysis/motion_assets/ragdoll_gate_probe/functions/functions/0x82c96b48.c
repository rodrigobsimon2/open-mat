// rea decompile_all
// name: FUN_82c96b48
// address: 0x82c96b48
// body: available
// range: 0x82c96b48-0x82c96d87 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82c96b48(undefined8 param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 *puVar3;
  undefined8 uVar2;
  undefined4 *puVar4;
  undefined1 local_60 [8];
  undefined8 local_58;
  undefined4 local_50;
  undefined4 uStack_4c;
  undefined4 local_48;
  undefined4 uStack_44;
  undefined8 local_40;
  
  puVar3 = (undefined4 *)FUN_82efc900();
  puVar3[1] = param_2;
  puVar3[2] = 0;
  *puVar3 = 0;
  puVar3[3] = 0xffffffff;
  puVar3[4] = 0;
  puVar3[0x2a] = 0xffffffff;
  puVar3[0x2b] = 0;
  puVar3[0x2c] = 0xf;
  puVar3[0x2d] = 0;
  puVar3[0x2e] = 0;
  puVar3[0x2f] = 0;
  puVar3[0x30] = 0;
  puVar3[0x31] = 0;
  puVar3[0x32] = 0;
  puVar3[0x33] = 0;
  puVar3[0x34] = 0;
  puVar3[0x35] = 0;
  puVar3[0x36] = 0xffff;
  puVar3[0x37] = 0;
  puVar3[0x38] = 0xffff;
  puVar3[0x39] = 0;
  puVar3[0x3a] = 0xffffffff;
  puVar3[0x3b] = 0xffffffff;
  puVar3[0x3c] = 0;
  func_0x82ce0d80(puVar3 + 0x3d);
  puVar3[0x46] = 0xffff;
  puVar3[0x47] = 0;
  puVar3[0x48] = 0;
  puVar3[0x49] = 0xffff;
  puVar3[0x4a] = 0;
  puVar3[0x4d] = 0;
  puVar3[0x4e] = 0;
  puVar3[0x4f] = 0;
  puVar3[0x50] = 0;
  puVar3[0x51] = 0xffffffff;
  puVar3[0x52] = 0;
  local_40 = 0;
  puVar3[3] = DAT_8357492c;
  DAT_8357492c = 1;
  uStack_4c = *(undefined4 *)(DAT_833b98b8 + 0xa4);
  local_50 = 0;
  _local_48 = CONCAT44(*(undefined4 *)(DAT_833b98b8 + 0xa8),0x18280186);
  uVar2 = func_0x82757f60(0);
  puVar4 = (undefined4 *)func_0x8225f700(local_60,uVar2);
  puVar3[0x36] = *puVar4;
  piVar1 = (int *)puVar4[1];
  puVar3[0x37] = piVar1;
  (**(code **)(*piVar1 + 0x20))(piVar1,&local_50);
  uStack_4c = 0x280;
  _local_48 = CONCAT44(0x168,uStack_44);
  uVar2 = func_0x82757f60(0);
  puVar4 = (undefined4 *)func_0x8225f700(local_60,uVar2);
  puVar3[0x38] = *puVar4;
  piVar1 = (int *)puVar4[1];
  puVar3[0x39] = piVar1;
  (**(code **)(*piVar1 + 0x20))(piVar1,&local_50);
  _local_50 = CONCAT44(local_50,0x80);
  _local_48 = CONCAT44(0x80,uStack_44);
  uVar2 = func_0x82757f60(0);
  puVar4 = (undefined4 *)func_0x8225f700(local_60,uVar2);
  puVar3[0x46] = *puVar4;
  piVar1 = (int *)puVar4[1];
  puVar3[0x47] = piVar1;
  (**(code **)(*piVar1 + 0x20))(piVar1,&local_50);
  local_58 = 0;
  func_0x82ce1258(puVar3 + 0x3d,*(undefined4 *)(DAT_833b98b8 + 0xa4),
                  *(undefined4 *)(DAT_833b98b8 + 0xa8),0x18280186,local_60);
  FUN_82efca20(puVar3 + 6,0,0x90);
  DAT_8333a0dc = 0;
  return puVar3;
}

