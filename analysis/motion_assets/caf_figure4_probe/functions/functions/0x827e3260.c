// rea decompile_all
// name: FUN_827e3260
// address: 0x827e3260
// body: available
// range: 0x827e3260-0x827e32f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827e3260(int param_1,ulonglong param_2,undefined8 param_3)

{
  undefined *apuStack_50 [4];
  undefined1 auStack_40 [40];
  
  apuStack_50[0] = &UNK_820f2718;
  apuStack_50[2] = &UNK_820f2714;
  apuStack_50[1] = &UNK_820f2710;
  apuStack_50[3] = &UNK_820f2710;
  func_0x827a0878(auStack_40,0x20,0xffffffff820f2700,
                  *(undefined4 *)((int)apuStack_50 + (int)((param_2 & 0xffffffff) << 2)),param_3);
  func_0x827ee6e8(*(undefined4 *)(param_1 + 0x108),auStack_40,
                  *(undefined4 *)((int)((param_2 + 0x83 & 0xffffffff) << 2) + param_1));
  return;
}

