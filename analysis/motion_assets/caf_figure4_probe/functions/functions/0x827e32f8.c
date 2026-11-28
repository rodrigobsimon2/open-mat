// rea decompile_all
// name: FUN_827e32f8
// address: 0x827e32f8
// body: available
// range: 0x827e32f8-0x827e3327 inclusive
// range: 0x827e34dc-0x827e34ef inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_827e32f8(int param_1,undefined4 param_2)

{
  undefined8 uVar1;
  
  switch(param_2) {
  case 2:
    if (*(int *)(param_1 + 0x138) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
    break;
  case 3:
    if (*(int *)(param_1 + 0x168) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
    break;
  case 4:
    if (*(int *)(param_1 + 0x13c) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
    break;
  case 5:
    if (*(int *)(param_1 + 0x140) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
    break;
  case 6:
    if (*(int *)(param_1 + 0x144) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
    break;
  case 7:
    if (*(int *)(param_1 + 0x148) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
    break;
  case 8:
    if (*(int *)(param_1 + 0x150) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
    break;
  case 9:
    if (*(int *)(param_1 + 0x154) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
    break;
  case 10:
    if (*(int *)(param_1 + 0x15c) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
    break;
  case 0xb:
    if (*(int *)(param_1 + 0x160) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
    break;
  case 0xc:
    if (*(int *)(param_1 + 0x164) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
    break;
  case 0xd:
    if (*(int *)(param_1 + 0x158) != 0) {
      uVar1 = func_0x827fa6a0();
      return uVar1;
    }
  }
  return 0;
}

