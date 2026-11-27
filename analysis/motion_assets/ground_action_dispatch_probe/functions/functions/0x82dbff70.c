// rea decompile_all
// name: FUN_82dbff70
// address: 0x82dbff70
// body: available
// range: 0x82dbff70-0x82dc002f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 664c325d7d5728f5b5a884a7f867376f37603bc6075abf63684c8455aaf139b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_action_dispatch_probe/seeds.tsv (sha256 b3ec1602aa97b661d71d62ed2ebfdee315c9fcc6b7aa8a768681afb6a413310d: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82dbff70(undefined8 param_1,int param_2,undefined4 param_3)

{
  int iVar2;
  ulonglong uVar1;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  local_68 = 0;
  local_64 = 0xffffffff;
  local_60 = 0;
  local_6c = 2;
  local_54 = 0;
  local_5c = 0;
  local_58 = 0;
  local_50 = 8;
  local_4c = 1;
  local_48 = 0;
  local_44 = 0xffffffff;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0xffffffff;
  local_30 = 0xffffffff;
  local_2c = 0xffffffff;
  local_28 = 0;
  local_24 = 0;
  local_70 = param_3;
  iVar2 = func_0x82b994e8(param_1,&local_70);
  if (iVar2 == 0) {
    uVar1 = 0xffffffffffffffff;
  }
  else {
    uVar1 = (ulonglong)*(uint *)((param_2 + 2) * 4 + iVar2);
  }
  return uVar1;
}

