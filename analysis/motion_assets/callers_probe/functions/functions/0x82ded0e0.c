// rea decompile_all
// name: FUN_82ded0e0
// address: 0x82ded0e0
// body: available
// range: 0x82ded0e0-0x82ded28f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ded0e0(int *param_1)

{
  undefined4 *puVar1;
  int iVar3;
  undefined8 uVar2;
  undefined1 auStack_40 [40];
  
  iVar3 = func_0x8279d3b0();
  if (iVar3 == 0) {
    iVar3 = func_0x8279dd90(2,1);
  }
  else {
    iVar3 = func_0x8279cf88(0x20);
  }
  if (iVar3 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = func_0x82943208();
  }
  puVar1 = (undefined4 *)param_1[1];
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  param_1[1] = iVar3;
  iVar3 = func_0x8279d3b0();
  if (iVar3 == 0) {
    iVar3 = func_0x8279dd90(0x16,1);
  }
  else {
    iVar3 = func_0x8279cf88(0x160);
  }
  if (iVar3 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = func_0x82959da8();
  }
  puVar1 = (undefined4 *)*param_1;
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  *param_1 = iVar3;
  func_0x829431a0(param_1[1]);
  uVar2 = (**(code **)(*(int *)param_1[2] + 4))();
  func_0x827a8198(auStack_40,uVar2,0);
  uVar2 = func_0x827a7cd8(auStack_40,0xffffffff821334f8);
  uVar2 = func_0x827a7e90(auStack_40,uVar2);
  uVar2 = FUN_827a4b28(uVar2,0,0,0);
  func_0x82925090(*param_1,uVar2,param_1[1]);
  iVar3 = *param_1;
  uVar2 = (**(code **)(*(int *)param_1[2] + 8))();
  func_0x82921628(iVar3,0,uVar2);
  func_0x829277c8(*param_1);
  func_0x82ded008(param_1);
  func_0x82922690(*param_1,0);
  func_0x829276f8(*param_1);
  func_0x827a8250(auStack_40);
  return;
}

