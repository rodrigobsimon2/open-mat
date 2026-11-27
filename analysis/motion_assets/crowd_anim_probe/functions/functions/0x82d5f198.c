// rea decompile_all
// name: FUN_82d5f198
// address: 0x82d5f198
// body: available
// range: 0x82d5f198-0x82d5f26b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d5f198(uint *param_1,ulonglong param_2)

{
  uint uVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  undefined1 local_20;
  
  uVar3 = (ulonglong)param_1[1];
  uVar1 = (int)(param_1[1] - *param_1) >> 4;
  if ((param_2 & 0xffffffff) < (ulonglong)uVar1) {
    uVar4 = (param_2 & 0xfffffff) * 0x10 + (ulonglong)*param_1;
    if ((uVar4 & 0xffffffff) != uVar3) {
      uVar2 = FUN_82d5eb20(uVar3,uVar3,uVar4,local_20);
      FUN_82d5ebb8(uVar2,param_1[1],param_1 + 3,local_20);
      param_1[1] = (uint)uVar2;
    }
  }
  else if ((ulonglong)uVar1 < (param_2 & 0xffffffff)) {
    func_0x82d5ed40(param_1,param_2 - (longlong)(int)uVar1);
    func_0x82d5ec10(param_1[1],param_2 - (longlong)((int)(param_1[1] - *param_1) >> 4),0,param_1 + 3
                   );
    param_1[1] = (int)((param_2 - (longlong)((int)(param_1[1] - *param_1) >> 4) & 0xffffffff) << 4)
                 + param_1[1];
  }
  return;
}

