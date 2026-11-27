// rea decompile_all
// name: FUN_82bacf30
// address: 0x82bacf30
// body: available
// range: 0x82bacf30-0x82bad04b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bacf30(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 uVar1;
  int iVar3;
  longlong lVar2;
  double dVar4;
  
  uVar1 = FUN_82efc90c();
  if (DAT_83574a08 != 0) {
    func_0x82bac130();
    func_0x82babdf8(uVar1);
    func_0x82babfa0(uVar1);
    func_0x82bac5d8(uVar1);
    iVar3 = func_0x82b7b860(DAT_83574a08);
    if ((iVar3 != 0) && ((*(uint *)(DAT_83574a08 + 0x3d70) & 0x2000) == 0)) {
      func_0x8234ba28();
    }
    if (DAT_8344add0 != 0) {
      dVar4 = (double)(longlong)*(int *)(DAT_8344add0 + 0x40);
      func_0x827d5c88(dVar4,*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffca3f3619,param_3,
                      0xffffffffffffffff);
      if ((double)DAT_8344aca8 != dVar4) {
        func_0x827d7d50(dVar4,(ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x81c,0xffffffffca3f3619,
                        param_3,0xffffffffffffffff);
        DAT_8344aca8 = (float)dVar4;
        uVar1 = func_0x82b33760();
        func_0x82c3a5f0(uVar1,(int)dVar4);
        lVar2 = func_0x82b33760();
        func_0x82cce368(lVar2 + 0x80,(int)dVar4);
      }
    }
  }
  return;
}

