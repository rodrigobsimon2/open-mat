// rea decompile_all
// name: FUN_827f8b28
// address: 0x827f8b28
// body: available
// range: 0x827f8b28-0x827f8bef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2021ddcb1ba7334a4c95735a2102f992ea40bd6731985c4c3614df5c415f1971
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_parts_probe/seeds.tsv (sha256 bdf4c5a01afd0f0fc05821bc23537849a0aa81536a01066a1cfdb736fe8d7a76: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827f8b28(uint *param_1,ulonglong param_2)

{
  uint uVar1;
  int iVar2;
  longlong lVar3;
  undefined4 local_50;
  undefined4 local_4c;
  undefined1 auStack_40 [40];
  
  lVar3 = (param_2 + (param_2 & 0x3fffffff) * 4 & 0x1fffffff) * 8 + (ulonglong)*param_1;
  func_0x827a0878(auStack_40,0x20,0xffffffff820f3718,lVar3 + 0x12,lVar3 + 0x16,lVar3 + 0x1c);
  iVar2 = func_0x827e2cf8(param_1[6],auStack_40,&local_50);
  uVar1 = param_1[3];
  if (iVar2 == 0) {
    if (uVar1 != 0) {
      *(undefined4 *)((int)((param_2 & 0xffffffff) << 2) + uVar1) = 0xffffffff;
    }
    if (param_1[4] != 0) {
      *(undefined4 *)((int)((param_2 & 0xffffffff) << 2) + param_1[4]) = 0xffffffff;
    }
  }
  else {
    iVar2 = (int)((param_2 & 0xffffffff) << 2);
    *(undefined4 *)(uVar1 + iVar2) = local_50;
    *(undefined4 *)(param_1[4] + iVar2) = local_4c;
  }
  return;
}

