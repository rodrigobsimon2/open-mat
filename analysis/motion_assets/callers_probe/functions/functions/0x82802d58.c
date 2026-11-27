// rea decompile_all
// name: FUN_82802d58
// address: 0x82802d58
// body: available
// range: 0x82802d58-0x82802e2b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82802d58(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined4 uVar1;
  int iVar4;
  ulonglong uVar2;
  undefined8 uVar3;
  ulonglong uVar5;
  uint local_30 [2];
  undefined1 auStack_28 [40];
  
  iVar4 = FUN_82efc90c();
  uVar2 = func_0x8224ac40(param_4,param_3,0);
  if ((uVar2 & 0xffffffff) == 0) {
    uVar3 = 0;
  }
  else {
    uVar1 = *(undefined4 *)(*(int *)(**(int **)(iVar4 + 4) + 4) + 0x58);
    local_30[0] = 0;
    iVar4 = FUN_827a4988();
    if (iVar4 != 0) {
      iVar4 = FUN_827a4b28(uVar2,0,0,local_30);
      func_0x82801e48(param_2,*(undefined4 *)(iVar4 + 8),uVar1);
    }
    uVar5 = (ulonglong)local_30[0];
    func_0x82778ae8(auStack_28);
    func_0x82778ff8(auStack_28,uVar5 + uVar2);
    uVar3 = func_0x82778db0(auStack_28);
    func_0x82802ba0(param_2,uVar5 + uVar2,uVar3,uVar1);
    func_0x82778d60(auStack_28);
    uVar3 = 1;
  }
  return uVar3;
}

