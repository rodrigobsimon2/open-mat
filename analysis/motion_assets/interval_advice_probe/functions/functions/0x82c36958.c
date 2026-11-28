// rea decompile_all
// name: FUN_82c36958
// address: 0x82c36958
// body: available
// range: 0x82c36958-0x82c369eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c36958(void)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  int *piVar4;
  int iVar5;
  
  iVar2 = FUN_82efc904();
  iVar1 = DAT_8344ac7c;
  if (DAT_8344ac7c != 0) {
    func_0x82b6dd68(DAT_8344ac7c,10,2);
    lVar3 = 0;
    piVar4 = (int *)(iVar2 + 8);
    do {
      iVar2 = 0;
      if (0 < *piVar4) {
        iVar5 = 0;
        do {
          func_0x82b6dcb0(iVar1,10,*(undefined4 *)(*(int *)(piVar4[6] + iVar5) + 4),lVar3);
          iVar2 = iVar2 + 1;
          iVar5 = iVar5 + 4;
        } while (iVar2 < *piVar4);
      }
      lVar3 = lVar3 + 1;
      piVar4 = piVar4 + 1;
    } while ((int)lVar3 < 2);
  }
  return;
}

