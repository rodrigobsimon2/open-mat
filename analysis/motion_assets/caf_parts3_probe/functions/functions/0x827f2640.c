// rea decompile_all
// name: entry
// address: 0x827f2640
// body: available
// range: 0x827f2640-0x827f270f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 56914b677d302822d4233f0551b65ce77817b4d045a95995f98e4f4519a7c7f8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_parts3_probe/seeds.tsv (sha256 04c39349c3aad2d3e67c49bf876baa20e060915333a64bed17b8aae2a851a258: 1 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 0 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined2 entry(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_1 == 4) {
    if (param_2 != 1) goto LAB_827f268c;
  }
  else {
    if (param_1 != 0x11) goto LAB_827f268c;
    if (param_2 == 1) {
      param_1 = 4;
    }
    else {
      if (param_2 != 2) goto LAB_827f268c;
      param_1 = 5;
    }
  }
  param_2 = 0;
LAB_827f268c:
  iVar1 = (*(int *)(&UNK_820f2340 + param_1 * 4) * 9 + param_2 + 6) * 4;
  if (*(int *)(iVar1 + iRam83574a24) == 0) {
    return 0;
  }
  iVar3 = iRam83574a24;
  iVar2 = func_0x827f2558();
  return *(undefined2 *)(iVar2 * 0x28 + *(int *)(iVar1 + iVar3) + 6);
}

