// rea decompile_all
// name: FUN_82eab9c0
// address: 0x82eab9c0
// body: available
// range: 0x82eab9c0-0x82eabb97 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82eab9c0(void)

{
  undefined4 *puVar1;
  int *piVar4;
  int iVar5;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined1 auStack_40 [64];
  
  piVar4 = (int *)FUN_82efc90c();
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    iVar5 = func_0x8279dd90(2,1);
  }
  else {
    iVar5 = func_0x8279cf88(0x20);
  }
  if (iVar5 == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = func_0x82943208();
  }
  puVar1 = (undefined4 *)piVar4[0x23];
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  piVar4[0x23] = iVar5;
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    iVar5 = func_0x8279dd90(0x16,1);
  }
  else {
    iVar5 = func_0x8279cf88(0x160);
  }
  if (iVar5 == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = func_0x82959da8();
  }
  puVar1 = (undefined4 *)piVar4[0x22];
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  piVar4[0x22] = iVar5;
  func_0x829431a0(piVar4[0x23]);
  uVar2 = (**(code **)(*(int *)piVar4[0x24] + 4))();
  func_0x827a8198(auStack_40,uVar2,0);
  uVar2 = func_0x827a7cd8(auStack_40,0xffffffff821334f8);
  uVar2 = func_0x827a7e90(auStack_40,uVar2);
  uVar2 = FUN_827a4b28(uVar2,0,0,0);
  func_0x82925090(piVar4[0x22],uVar2,piVar4[0x23]);
  (**(code **)(*(int *)piVar4[0x24] + 0xc))();
  iVar5 = piVar4[0x22];
  uVar2 = func_0x82822f48((ulonglong)(uint)piVar4[0x24] + 0x1c);
  uVar2 = func_0x829215a0(iVar5,uVar2);
  iVar5 = piVar4[0x22];
  uVar3 = (**(code **)(*(int *)piVar4[0x24] + 8))((int *)piVar4[0x24]);
  func_0x82921628(iVar5,uVar2,uVar3);
  func_0x829277c8(piVar4[0x22]);
  (**(code **)(*piVar4 + 8))(piVar4);
  func_0x82922690(piVar4[0x22],0);
  func_0x829276f8(piVar4[0x22]);
  func_0x827a8250(auStack_40);
  return;
}

