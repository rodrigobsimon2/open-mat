// rea decompile_all
// name: FUN_827e3b58
// address: 0x827e3b58
// body: available
// range: 0x827e3b58-0x827e3ccf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827e3b58(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  int *piVar2;
  undefined1 auStack_a0 [4];
  int *piStack_9c;
  undefined1 auStack_80 [4];
  int *piStack_7c;
  undefined1 auStack_60 [4];
  undefined4 uStack_5c;
  
  iVar1 = FUN_82efc908();
  if ((param_2 & 0xffffffff) < (ulonglong)*(uint *)(iRam833c80b4 + 0x18)) {
    piVar2 = *(int **)(*(int *)(iRam833c80b4 + 0x1c) + (int)((param_2 & 0xffffffff) << 2));
  }
  else {
    piVar2 = (int *)0x0;
  }
  (**(code **)(*piVar2 + 4))(piVar2,*(undefined4 *)(iVar1 + 0x114),0);
  (**(code **)(*piVar2 + 0xc))(piVar2,*(undefined4 *)(iVar1 + 0x118),0);
  (**(code **)(*piVar2 + 0x5c))(piVar2,*(undefined4 *)(iVar1 + 0x11c),0);
  (**(code **)(*piVar2 + 0x38))(piVar2,*(undefined4 *)(iVar1 + 0x120),0);
  (**(code **)(*piVar2 + 0x18))(piVar2,*(undefined4 *)(iVar1 + 0x124),0);
  (**(code **)(*piVar2 + 100))(piVar2,*(undefined4 *)(iVar1 + 0x128),0);
  (**(code **)(*piVar2 + 0x78))(piVar2,*(undefined4 *)(iVar1 + 300),0);
  piStack_9c = piVar2;
  func_0x8277f3d8(auStack_a0,0x130,1);
  piStack_7c = piVar2;
  func_0x82761cb0(auStack_80,0);
  if ((param_2 & 0xffffffff) < (ulonglong)*(uint *)(iRam833c80b4 + 0x18)) {
    uStack_5c = *(undefined4 *)(*(int *)(iRam833c80b4 + 0x1c) + (int)((param_2 & 0xffffffff) << 2));
  }
  else {
    uStack_5c = 0;
  }
  func_0x827618b0(0x3ff0000000000000,auStack_60,0,0,0x31,0);
  return;
}

