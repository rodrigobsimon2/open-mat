// rea decompile_all
// name: FUN_82cf3490
// address: 0x82cf3490
// body: available
// range: 0x82cf3490-0x82cf3517 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 28d819b569e59e221ebed1e04c31c6aa3e86e6dbf22372dfbf91b7c1ef699b0a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_playable_probe/seeds.tsv (sha256 c815bfbbed39760aa602cdb1d3f70214f3b22440a917b39ecfcd0bdb5d701feb: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82cf3490(void)

{
  int iVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar1;
  
  iVar2 = FUN_82efc90c();
  if ((((DAT_83574a08 == 0) || (iVar4 = *(int *)(DAT_83574a08 + 0x17c), iVar4 == 0)) ||
      ((iVar3 = func_0x82c8be68(iVar4), *(int *)(iVar3 + 0x130) == 0 &&
       (iVar4 = *(int *)(DAT_83574a08 + 0x180), iVar4 == 0)))) ||
     (iVar4 = func_0x82c8be68(iVar4), *(int *)(iVar4 + 300) != 1)) {
    uVar1 = 0;
  }
  else {
    uVar1 = (-(ulonglong)*(uint *)(iVar2 + 0x94) & ~(ulonglong)*(uint *)(iVar2 + 0x94) & 0xffffffff)
            >> 0x1f;
  }
  return uVar1;
}

