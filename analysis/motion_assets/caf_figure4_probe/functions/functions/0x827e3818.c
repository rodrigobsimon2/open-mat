// rea decompile_all
// name: FUN_827e3818
// address: 0x827e3818
// body: available
// range: 0x827e3818-0x827e38d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_827e3818(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = func_0x827ea408(*(undefined4 *)(param_1 + 0xe8));
  if (iVar1 != 0) {
    iVar2 = 0;
    iVar1 = *(int *)(param_1 + 0xe8);
    do {
      if ((*(byte *)(iVar1 + 0x1d0) & 1) != 0) {
        return 1;
      }
      iVar2 = iVar2 + 0x294;
      iVar1 = iVar2 + *(int *)(param_1 + 0xe8);
    } while (iVar2 < 0x19c8);
  }
  iVar1 = func_0x827ea458(*(undefined4 *)(param_1 + 0xe8));
  if (iVar1 != -1) {
    iVar2 = 0;
    iVar1 = *(int *)(param_1 + 0xe8);
    do {
      if ((*(uint *)(iVar1 + 0x3570) & 1) != 0) {
        return 1;
      }
      iVar2 = iVar2 + 0x294;
      iVar1 = iVar2 + *(int *)(param_1 + 0xe8);
    } while (iVar2 < 0x19c8);
  }
  return 0;
}

