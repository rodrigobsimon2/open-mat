// rea decompile_all
// name: FUN_82c87438
// address: 0x82c87438
// body: available
// range: 0x82c87438-0x82c8756b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82c87438(undefined4 *param_1)

{
  int iVar2;
  int *piVar3;
  undefined8 uVar1;
  undefined4 *puVar4;
  undefined4 local_30;
  undefined4 uStack_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  func_0x82e64848();
  param_1[6] = 0;
  *param_1 = &DAT_8213b0f8;
  param_1[7] = 0;
  param_1[8] = 0xffff;
  param_1[9] = 0;
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    iVar2 = func_0x8279dd90(2,1);
  }
  else {
    iVar2 = func_0x8279cf88(0x20);
  }
  if (iVar2 == 0) {
    piVar3 = (int *)0x0;
  }
  else {
    piVar3 = (int *)func_0x82d61968();
  }
  param_1[7] = piVar3;
  local_30 = 0x43800000;
  uStack_2c = 0x43800000;
  (**(code **)(*piVar3 + 4))(piVar3,0x4380000043800000);
  piVar3 = (int *)func_0x82757f60(0);
  param_1[6] = piVar3;
  local_20 = 0;
  local_28 = 0x100;
  local_24 = 0x100;
  iVar2 = *piVar3;
  uVar1 = (**(code **)(*(int *)param_1[7] + 0x14))((int *)param_1[7]);
  (**(code **)(iVar2 + 0x10))(param_1[6],0,uVar1,&local_28);
  puVar4 = (undefined4 *)func_0x8225f700(&local_30,param_1[6]);
  param_1[8] = *puVar4;
  param_1[9] = puVar4[1];
  return param_1;
}

