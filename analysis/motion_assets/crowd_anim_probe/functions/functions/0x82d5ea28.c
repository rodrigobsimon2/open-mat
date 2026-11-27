// rea decompile_all
// name: FUN_82d5ea28
// address: 0x82d5ea28
// body: available
// range: 0x82d5ea28-0x82d5eb1f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d5ea28(uint *param_1,undefined4 *param_2)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  puVar5 = (undefined4 *)param_1[1];
  if ((puVar5 <= param_2) || (bVar3 = true, param_2 < (undefined4 *)*param_1)) {
    bVar3 = false;
  }
  if (bVar3) {
    uVar1 = *param_1;
    if (puVar5 == (undefined4 *)param_1[2]) {
      func_0x82d5e8d8(param_1,1);
    }
    puVar5 = (undefined4 *)param_1[1];
    puVar4 = (undefined4 *)(((int)((int)param_2 - uVar1) >> 3) * 8 + *param_1);
    if (puVar5 == (undefined4 *)0x0) goto LAB_82d5eafc;
    *puVar5 = *puVar4;
    iVar2 = puVar4[1];
  }
  else {
    if (puVar5 == (undefined4 *)param_1[2]) {
      func_0x82d5e8d8(param_1,1);
    }
    puVar5 = (undefined4 *)param_1[1];
    if (puVar5 == (undefined4 *)0x0) goto LAB_82d5eafc;
    *puVar5 = *param_2;
    iVar2 = param_2[1];
  }
  puVar5[1] = iVar2;
  if (iVar2 != 0) {
    func_0x82b44cc0();
  }
LAB_82d5eafc:
  param_1[1] = param_1[1] + 8;
  return;
}

