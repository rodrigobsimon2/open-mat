// rea decompile_all
// name: entry
// address: 0x827d2ea8
// body: available
// range: 0x827d2ea8-0x827d2f9f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(int param_1)

{
  int iVar2;
  undefined8 uVar1;
  undefined8 uVar3;
  
  func_0x82babc18();
  FUN_82bacf30();
  func_0x82b33760();
  func_0x82b3ebf8();
  if (*(int *)(param_1 + 0x48) == 0) {
    return;
  }
  iVar2 = func_0x822363f8(0xffffffff83576f48);
  if (iVar2 == 0) {
    func_0x827d5d38(*(undefined4 *)(param_1 + 0x48),0x78838900,0xffffffffcd4015a8);
    if ((*(int *)(param_1 + 0x48) != 0) && (*(int *)(param_1 + 0x44) != 0)) {
      func_0x824b2e30();
      *(undefined4 *)(param_1 + 0x44) = 0;
    }
    if ((uRam83574960 & 1) == 0) {
      uVar1 = func_0x8225d470();
      uVar3 = 1;
      goto LAB_827d2f24;
    }
  }
  else {
    func_0x827d5d38(*(undefined4 *)(param_1 + 0x48),0x78838900,0xffffffffbbe20a86);
    if (*(int *)(param_1 + 0x44) != 0) {
      func_0x824b2e30();
      *(undefined4 *)(param_1 + 0x44) = 0;
    }
  }
  uVar1 = func_0x8225d470();
  uVar3 = 0;
LAB_827d2f24:
  func_0x8225d498(uVar1,uVar3);
  func_0x827d5c30(*(undefined4 *)(param_1 + 0x48));
  return;
}

