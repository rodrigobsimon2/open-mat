// rea decompile_all
// name: FUN_822bcd70
// address: 0x822bcd70
// body: available
// range: 0x822bcd70-0x822bce93 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bcd70(undefined8 param_1,undefined8 param_2,ulonglong param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  longlong lVar1;
  undefined8 uVar2;
  int iVar4;
  undefined4 *puVar5;
  undefined8 uVar3;
  longlong lVar6;
  
  lVar1 = FUN_82efc8ec();
  uVar2 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    puVar5 = (undefined4 *)func_0x8279dd90(3,1);
  }
  else {
    puVar5 = (undefined4 *)func_0x8279cf88(0x28);
  }
  if (puVar5 == (undefined4 *)0x0) {
    puVar5 = (undefined4 *)0x0;
  }
  else {
    puVar5[3] = 0;
    *puVar5 = &DAT_8200ef0c;
    puVar5[4] = 0;
    puVar5[5] = 0;
    puVar5[6] = 0;
    puVar5[7] = 0;
    puVar5[8] = 0;
    puVar5[9] = 0;
  }
  lVar6 = (param_3 & 0x3fffffff) << 2;
  if (0x3fffffff < (param_3 & 0xffffffff)) {
    lVar6 = -1;
  }
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar3 = func_0x8279dd90((lVar6 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar3 = func_0x8279cf88(lVar6);
  }
  puVar5[3] = (int)uVar3;
  FUN_82efcac0(uVar3,param_2,(param_3 & 0x3fffffff) << 2);
  puVar5[4] = (int)param_3;
  puVar5[5] = param_4;
  puVar5[6] = param_5;
  puVar5[7] = param_6;
  puVar5[8] = param_7;
  puVar5[9] = param_8;
  func_0x822c90a0(lVar1 + 0x220,puVar5);
  func_0x8279d358(uVar2);
  return;
}

