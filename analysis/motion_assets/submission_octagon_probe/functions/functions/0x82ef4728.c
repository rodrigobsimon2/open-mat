// rea decompile_all
// name: FUN_82ef4728
// address: 0x82ef4728
// body: available
// range: 0x82ef4728-0x82ef47b3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa8a32a9fc50091bd66ac2f4487f92f104820d3b5b1fd9ed4aba0f3b1f18e3b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_octagon_probe/seeds.tsv (sha256 6de7f5b0ea2f9c11c5e4042694f7949d48f2e92d561597adb0313b3501aec78e: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef4728(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined1 auStack_c0 [36];
  undefined4 local_9c;
  undefined4 local_8c;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined1 auStack_50 [80];
  
  uVar1 = FUN_82efc908();
  uVar3 = 0x4024000000000000;
  FUN_82efcac0(&local_80,param_3,0x50);
  uVar2 = func_0x82c8be68(uVar1);
  FUN_82efcac0(auStack_c0,auStack_50,0x20);
  local_9c = 0;
  local_8c = 0;
  func_0x82cf9508(uVar3,uVar2,uVar1,local_80,local_78,local_70,local_68,local_60,local_58);
  return;
}

