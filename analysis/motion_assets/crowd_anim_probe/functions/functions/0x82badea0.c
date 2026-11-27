// rea decompile_all
// name: FUN_82badea0
// address: 0x82badea0
// body: available
// range: 0x82badea0-0x82badfc3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82badea0(int param_1)

{
  uint uVar1;
  float fVar2;
  ulonglong uVar3;
  int iVar4;
  double dVar5;
  
  dVar5 = 0.0;
  if ((*(int *)(param_1 + 0x7c4) == 0) ||
     (uVar3 = func_0x82da9d18(0x48,*(int *)(param_1 + 0x7c4),0), (int)uVar3 != -1)) {
    if (*(int *)(DAT_83574a68 + 0x44) != 0) {
      uVar1 = *(uint *)(param_1 + 0x3c00);
      if (uVar1 == 0) {
        uVar1 = *(uint *)(param_1 + 0x3bf8);
      }
      iVar4 = func_0x82d9abb0(*(int *)(DAT_83574a68 + 0x44),(ulonglong)uVar1 + 10);
      dVar5 = (double)((*(float *)(param_1 + 0x31e0) - (float)(longlong)*(int *)(param_1 + 0x327c))
                       * (float)(longlong)*(short *)(iVar4 + 2) * 0.01);
    }
    fVar2 = *(float *)(param_1 + 0x31e0) - (float)(longlong)*(int *)(param_1 + 0x327c);
    if ((double)(fVar2 * 0.8) < dVar5) {
      dVar5 = (double)(fVar2 * 0.8);
    }
    uVar3 = (ulonglong)(uint)(int)dVar5;
    iVar4 = 0;
  }
  else {
    iVar4 = *(int *)(param_1 + 0x327c) + 1;
  }
  *(int *)(param_1 + 0x327c) = iVar4;
  return uVar3;
}

