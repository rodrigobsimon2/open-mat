// rea decompile_all
// name: FUN_82d5ddc0
// address: 0x82d5ddc0
// body: available
// range: 0x82d5ddc0-0x82d5de8f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d5ddc0(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  undefined8 uVar2;
  int iVar3;
  longlong lVar4;
  
  if ((*(int *)(param_1 + 0x130) == 0) || (iVar3 = func_0x8273aed0(DAT_833b98b8,1), iVar3 == 0)) {
    uVar2 = 0;
  }
  else {
    lVar4 = 0;
    if (0 < *(int *)(param_1 + 0x520)) {
      do {
        func_0x82d58f48(param_1,0);
        lVar4 = lVar4 + 1;
      } while ((int)lVar4 < *(int *)(param_1 + 0x520));
    }
    uVar2 = 1;
    if (0 < *(int *)(param_1 + 0x51c)) {
      uVar1 = *(undefined4 *)(param_1 + 0x4e0);
      *(uint *)(param_1 + 0x4e0) = (uint)(*(int *)(param_1 + 0x534) != 0);
      uVar2 = FUN_82d5d638(param_1,param_2,lVar4,1);
      *(undefined4 *)(param_1 + 0x4e0) = uVar1;
    }
    func_0x82d58e60(param_1);
  }
  return uVar2;
}

