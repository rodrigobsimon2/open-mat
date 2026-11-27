// rea decompile_all
// name: FUN_82ef2aa8
// address: 0x82ef2aa8
// body: available
// range: 0x82ef2aa8-0x82ef2b3b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 88bac315c0c38eb59aeae53298db4899eb8af8608a74abe198d839d75e48fd82
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/convert_probe/seeds.tsv (sha256 1bead33fccdaa1c87ff52cd8a38690beb886ccd0800cb2cafe7a0556fdcb3a13: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82ef2aa8(int *param_1)

{
  int iVar1;
  ulonglong uVar2;
  int iVar3;
  int iVar4;
  
  uVar2 = func_0x82ef1268();
  iVar3 = func_0x82ef1d48(param_1,(uVar2 & 0xffffffff) >> 8);
  if (iVar3 != 0) {
    iVar1 = *param_1;
    iVar4 = *(int *)(iVar3 + 8) + *(int *)(iVar1 + 4);
    iVar3 = iVar4 + iVar1;
    if ((ulonglong)*(uint *)(iVar4 + iVar1) == (uVar2 & 0xffffffff)) {
      return iVar3;
    }
    iVar3 = *(int *)(iVar3 + 4);
    while (iVar3 != -1) {
      iVar3 = iVar3 + *(int *)(iVar1 + 4);
      iVar4 = iVar3 + iVar1;
      if ((ulonglong)*(uint *)(iVar3 + iVar1) == (uVar2 & 0xffffffff)) {
        return iVar4;
      }
      iVar3 = *(int *)(iVar4 + 4);
    }
  }
  return 0;
}

