// rea decompile_all
// name: FUN_82981910
// address: 0x82981910
// body: available
// range: 0x82981910-0x82981b8b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 348a6032771226ab2a14750f881bd65a2957158612cf2cb72544f52cc26b3b5e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/alist_flow_probe/seeds.tsv (sha256 14a7f77e8be22b4f3d89b4314e8f36ef29364f87b4cccd11c545abf96329da17: 15 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 14 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82981910(void)

{
  code *pcVar1;
  int *piVar2;
  int iVar3;
  undefined8 uVar4;
  
  piVar2 = (int *)FUN_82efc90c();
  iVar3 = 0;
  do {
    if (iVar3 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = func_0x823d6c80();
    }
    func_0x82905c48(piVar2 + iVar3 * 0xdb8c + 0x68,uVar4);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 2);
  iVar3 = func_0x82921838(piVar2,0xffffffff82104900);
  piVar2[0x1b780] = iVar3;
  uVar4 = func_0x82921838(piVar2,0xffffffff821048dc);
  if (-1 < (int)uVar4) {
    iVar3 = func_0x829218c0(piVar2,uVar4);
    piVar2[0x1b786] = iVar3;
  }
  uVar4 = func_0x82921838(piVar2,0xffffffff821048e8);
  if (-1 < (int)uVar4) {
    iVar3 = func_0x829218c0(piVar2,uVar4);
    piVar2[0x1b787] = iVar3;
  }
  uVar4 = func_0x82921838(piVar2,0xffffffff8210490c);
  if (-1 < (int)uVar4) {
    iVar3 = func_0x829218c0(piVar2,uVar4);
    piVar2[0x1b782] = iVar3;
  }
  uVar4 = func_0x82921838(piVar2,0xffffffff8210491c);
  if (-1 < (int)uVar4) {
    iVar3 = func_0x829218c0(piVar2,uVar4);
    piVar2[0x1b784] = iVar3;
  }
  uVar4 = func_0x82921838(piVar2,0xffffffff8210492c);
  if (-1 < (int)uVar4) {
    iVar3 = func_0x829218c0(piVar2,uVar4);
    piVar2[0x1b783] = iVar3;
  }
  uVar4 = func_0x82921838(piVar2,0xffffffff8210493c);
  if (-1 < (int)uVar4) {
    iVar3 = func_0x829218c0(piVar2,uVar4);
    piVar2[0x1b785] = iVar3;
  }
  uVar4 = func_0x82921838(piVar2,0xffffffff821048f0);
  if (-1 < (int)uVar4) {
    iVar3 = func_0x829218c0(piVar2,uVar4);
    piVar2[0x1b788] = iVar3;
  }
  uVar4 = func_0x82921838(piVar2,0xffffffff821048f0);
  if (-1 < (int)uVar4) {
    iVar3 = func_0x829218c0(piVar2,uVar4);
    piVar2[0x1b788] = iVar3;
  }
  iVar3 = func_0x82921838(piVar2,0xffffffff82104950);
  piVar2[0x1b781] = iVar3;
  uVar4 = func_0x82921838(piVar2,0xffffffff82104960);
  iVar3 = func_0x829218c0(piVar2,uVar4);
  piVar2[0x1b78e] = iVar3;
  uVar4 = func_0x82921838(piVar2,0xffffffff82104974);
  iVar3 = func_0x829218c0(piVar2,uVar4);
  piVar2[0x1b78f] = iVar3;
  uVar4 = func_0x82921838(piVar2,0xffffffff82104988);
  iVar3 = func_0x829218c0(piVar2,uVar4);
  pcVar1 = *(code **)(*piVar2 + 0xe0);
  piVar2[0x1b790] = iVar3;
  (*pcVar1)(piVar2);
  (**(code **)(*piVar2 + 0xe4))(piVar2);
  return;
}

