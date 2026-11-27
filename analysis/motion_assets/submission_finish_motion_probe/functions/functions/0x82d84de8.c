// rea decompile_all
// name: FUN_82d84de8
// address: 0x82d84de8
// body: available
// range: 0x82d84de8-0x82d84f5f inclusive
// range: 0x82d84f64-0x82d84f8f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_82d84de8(undefined4 param_1,undefined4 *param_2,undefined1 *param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  int iVar2;
  undefined8 uVar1;
  char cVar3;
  undefined4 uStack00000014;
  undefined4 *puStack0000001c;
  undefined1 *puStack00000024;
  undefined4 uStack0000002c;
  undefined4 uStack00000034;
  undefined4 uStack0000003c;
  undefined4 uStack00000044;
  undefined1 auStack_98 [28];
  undefined4 uStack_7c;
  undefined1 *puStack_70;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined8 uStack_30;
  undefined1 auStack_28 [24];
  undefined1 auStack_10 [16];
  
  uStack00000014 = param_1;
  puStack0000001c = param_2;
  puStack00000024 = param_3;
  uStack0000002c = param_4;
  uStack00000034 = param_5;
  uStack0000003c = param_6;
  uStack00000044 = param_7;
  puStack_70 = param_3;
  func_0x82ef1160(auStack_10);
  iVar2 = FUN_82d84b78(puStack0000001c,auStack_10,uStack0000002c,puStack00000024);
  if (iVar2 != 0) {
    iVar2 = func_0x82ef1220(auStack_10);
    if (iVar2 != 0) {
      func_0x822f9c98(uStack00000014,0xffffffffffffffff);
      return uStack00000014;
    }
    puStack_70 = auStack_10;
  }
  uVar1 = func_0x82903708(*puStack0000001c);
  func_0x82ef2718(&uStack_60,uRam83577768,uStack0000002c,puStack_70,uVar1);
  cVar3 = func_0x82904660(&uStack_60);
  if (cVar3 == '\0') {
    func_0x82dbc760(uStack00000014);
  }
  else {
    uStack_7c = uStack0000003c;
    FUN_82efcac0(auStack_98,auStack_28,0x18);
    iVar2 = func_0x82d83c80(*puStack0000001c,uStack_60,uStack_58,uStack_50,uStack_48,uStack_40,
                            uStack_38,uStack_30);
    if (iVar2 == 0) {
      uVar1 = func_0x82903708(*puStack0000001c);
      uVar1 = func_0x82ef2830(uRam83577768,uStack0000002c,puStack_70,uVar1);
      FUN_82d84368(uStack00000034,uVar1);
      FUN_82d843d0(uStack00000034,puStack_70);
      FUN_82efcac0(uStack00000014,&uStack_60,0x50);
    }
    else {
      func_0x82dbc760(uStack00000014);
    }
  }
  return uStack00000014;
}

