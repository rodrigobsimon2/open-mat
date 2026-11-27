// rea decompile_all
// name: FUN_82bace70
// address: 0x82bace70
// body: available
// range: 0x82bace70-0x82bacf2f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bace70(undefined8 param_1,ulonglong param_2,int param_3,int param_4)

{
  longlong lVar1;
  undefined8 uVar2;
  
  FUN_82efc90c();
  if (((int)param_2 != 1) && ((int)param_2 != 0)) {
    return;
  }
  if (param_3 != 0) {
    lVar1 = func_0x82b33760();
    func_0x82cce168(lVar1 + 0x80,4,(char)param_2);
  }
  if ((param_2 & 0xffffffff) == 0) {
    uVar2 = 0x3a72d292;
  }
  else {
    if ((param_2 & 0xffffffff) != 1) goto LAB_82baceec;
    uVar2 = 0x4f068569;
  }
  func_0x827d5cd8(*(undefined4 *)(DAT_833dfa84 + 0x48),0x2734c29c,uVar2,3);
LAB_82baceec:
  func_0x82bac508(param_2);
  if (param_4 == 0) {
    func_0x827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xfffffffff10fc489,3);
  }
  else {
    func_0x827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff90b3b0b0,3);
  }
  return;
}

