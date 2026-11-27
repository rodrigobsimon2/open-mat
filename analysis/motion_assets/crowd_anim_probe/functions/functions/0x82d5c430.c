// rea decompile_all
// name: FUN_82d5c430
// address: 0x82d5c430
// body: available
// range: 0x82d5c430-0x82d5c55f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_82d5c430(int param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = func_0x8279d3b0();
  if (iVar1 == 0) {
    iVar1 = func_0x8279dd90(0x54,1);
  }
  else {
    iVar1 = func_0x8279cf88(0x540);
  }
  if (iVar1 == 0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)FUN_82d5c2b8();
  }
  func_0x82e8d620(piVar2);
  *(undefined4 *)(param_1 + 0x388) = 1;
  (**(code **)(*piVar2 + 0x38))(piVar2,*(undefined4 *)(param_1 + 0x130),param_1 + 900);
  (**(code **)(*piVar2 + 0x8c))(piVar2,*(undefined4 *)(param_1 + 0x294));
  (**(code **)(*piVar2 + 0x90))(piVar2,0);
  (**(code **)(*piVar2 + 0xb0))(piVar2,*(undefined4 *)(param_1 + 0x4a0));
  (**(code **)(*piVar2 + 0xb4))
            (piVar2,*(undefined8 *)(param_1 + 0x4b0),*(undefined8 *)(param_1 + 0x4b8));
  (**(code **)(*piVar2 + 0xb8))(piVar2,*(undefined4 *)(param_1 + 0x4c0));
  (**(code **)(*piVar2 + 0xbc))(piVar2,*(undefined4 *)(param_1 + 0x4c4));
  return piVar2;
}

