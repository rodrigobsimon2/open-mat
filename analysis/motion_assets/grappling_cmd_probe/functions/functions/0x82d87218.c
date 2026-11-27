// rea decompile_all
// name: FUN_82d87218
// address: 0x82d87218
// body: available
// range: 0x82d87218-0x82d872af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 350d335f7103ffbedf14e6f3a6cfde9f96c65a21e992c809163c95f5696500be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/grappling_cmd_probe/seeds.tsv (sha256 346865396e7ea6990ca2cfa40ae1ccf75a129a84f63a3c389f5bf9892a8c36c0: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82d87218(undefined8 param_1,undefined8 param_2,int param_3,undefined8 param_4,undefined8 param_5
            ,undefined8 param_6)

{
  undefined8 uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  longlong lVar5;
  undefined1 auStack_60 [16];
  undefined4 local_50;
  undefined4 local_4c;
  undefined1 local_48 [72];
  
  uVar1 = FUN_82efc900();
  func_0x82ef1160(local_48);
  local_50 = 0;
  local_4c = 0xffffffff;
  iVar2 = func_0x82ef1160(auStack_60);
  puVar3 = (undefined1 *)((int)&local_4c + 3);
  puVar4 = (undefined1 *)(iVar2 + -1);
  lVar5 = 6;
  do {
    puVar4 = puVar4 + 1;
    puVar3 = puVar3 + 1;
    *puVar3 = *puVar4;
    lVar5 = lVar5 + -1;
  } while (lVar5 != 0);
  func_0x82d86ed0(uVar1,param_2,param_4,&local_50,param_5,param_6,0,0);
  *(undefined4 *)(param_3 + 0x5158) = local_4c;
  return uVar1;
}

