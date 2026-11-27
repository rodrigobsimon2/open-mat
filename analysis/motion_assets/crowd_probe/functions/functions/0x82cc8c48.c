// rea decompile_all
// name: FUN_82cc8c48
// address: 0x82cc8c48
// body: available
// range: 0x82cc8c48-0x82cc8ddb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 25f4212a433692c2e925c834444658248565b77740b0aeae16c5d519aaab3757
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cc8dd8 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_probe/seeds.tsv (sha256 2e18354b5d3fd5e3a1fb60cff9de87a422e51288c8b10e8a2bfe6da06587e423: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cc8c48(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar3;
  undefined8 uVar1;
  int iVar4;
  ulonglong uVar2;
  int *piVar5;
  undefined1 auStack_50 [80];
  
  iVar3 = FUN_82efc908();
  func_0x82cc89d0();
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(0x15);
  FUN_82efe788(auStack_50,0xffffffff82142e94,param_2);
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar2 = func_0x8279dd90(5,1);
  }
  else {
    uVar2 = func_0x8279cf88(0x48);
  }
  if ((uVar2 & 0xffffffff) == 0) {
    piVar5 = (int *)0x0;
  }
  else {
    piVar5 = (int *)func_0x827a9428(uVar2,*(undefined4 *)(iVar3 + 4),0x15);
  }
  *(int **)(iVar3 + 0x14) = piVar5;
  (**(code **)(*piVar5 + 0x10))(piVar5,auStack_50,8);
  func_0x8279d358(uVar1);
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(0x15);
  FUN_82efe788(auStack_50,0xffffffff82142e7c,param_3);
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar2 = func_0x8279dd90(5,1);
  }
  else {
    uVar2 = func_0x8279cf88(0x48);
  }
  if ((uVar2 & 0xffffffff) == 0) {
    piVar5 = (int *)0x0;
  }
  else {
    piVar5 = (int *)func_0x827a9428(uVar2,*(undefined4 *)(iVar3 + 4),0x15);
  }
  *(int **)(iVar3 + 0x38) = piVar5;
  (**(code **)(*piVar5 + 0x10))(piVar5,auStack_50,8);
  func_0x8279d358(uVar1);
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    iVar4 = func_0x8279dd90(0x1b,1);
  }
  else {
    iVar4 = func_0x8279cf88(0x1a4);
  }
  if (iVar4 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = func_0x8224cf18();
  }
  *(int *)(iVar3 + 0x84) = (int)uVar1;
  func_0x8224cf78(uVar1,0xffffffff82142e60,0,1,0x11,0);
  *(undefined4 *)(iVar3 + 0x5c) = 0;
  FUN_82efc958();
  return;
}

