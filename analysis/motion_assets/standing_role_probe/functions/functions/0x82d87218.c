// rea decompile_all
// name: FUN_82d87218
// address: 0x82d87218
// body: available
// range: 0x82d87218-0x82d872af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af72e3baa40aa3153619e598a2eff0e2fcb7ef3b7936a29ce2fdb5c0b5161a59
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_role_probe/seeds.tsv (sha256 af85dcb7cb629f2d22cd25d565646c41e237cb97fae54e7a6c47eaf3230629ac: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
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
  FUN_82d86ed0(uVar1,param_2,param_4,&local_50,param_5,param_6,0,0);
  *(undefined4 *)(param_3 + 0x5158) = local_4c;
  return uVar1;
}

