// rea decompile_all
// name: FUN_82d5e390
// address: 0x82d5e390
// body: available
// range: 0x82d5e390-0x82d5e4af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82d5e3e4) */

void FUN_82d5e390(undefined8 param_1,ulonglong param_2)

{
  uint uVar1;
  uint *puVar2;
  ulonglong uVar3;
  longlong lVar4;
  undefined4 *puVar5;
  undefined4 local_30;
  
  puVar2 = (uint *)FUN_82efc90c();
  uVar1 = (int)(puVar2[1] - *puVar2) / 0xc;
  if ((param_2 & 0xffffffff) < (ulonglong)uVar1) {
    uVar3 = (param_2 + (param_2 & 0x7fffffff) * 2 & 0x3fffffff) * 4 + (ulonglong)*puVar2;
    if ((uVar3 & 0xffffffff) != (ulonglong)puVar2[1]) {
      puVar2[1] = (uint)uVar3;
    }
  }
  else if ((ulonglong)uVar1 < (param_2 & 0xffffffff)) {
    func_0x82d5e318(puVar2,param_2 - (longlong)(int)uVar1);
    puVar5 = (undefined4 *)puVar2[1];
    for (lVar4 = param_2 - (longlong)((int)((int)puVar5 - *puVar2) / 0xc); lVar4 != 0;
        lVar4 = lVar4 + -1) {
      local_30 = CONCAT22(0xffff,CONCAT11(10,(undefined1)local_30));
      if (puVar5 != (undefined4 *)0x0) {
        puVar5[1] = 1;
        puVar5[2] = 0;
        *puVar5 = local_30;
      }
      puVar5 = puVar5 + 3;
    }
    param_2 = param_2 - (longlong)((int)(puVar2[1] - *puVar2) / 0xc);
    puVar2[1] = (int)((param_2 + (param_2 & 0x7fffffff) * 2 & 0xffffffff) << 2) + puVar2[1];
  }
  return;
}

