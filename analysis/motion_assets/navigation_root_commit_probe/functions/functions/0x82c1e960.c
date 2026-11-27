// rea decompile_all
// name: FUN_82c1e960
// address: 0x82c1e960
// body: available
// range: 0x82c1e960-0x82c1e9bb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1101c03accdbea279499e8c938af76fe620799d631fd288bf2eb1beef717f63f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_commit_probe/seeds.tsv (sha256 eb9e12837f08baa51f333471d76252894714e3832a7f2e64be84881f17d36a8d: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c1e960(void)

{
  int iVar1;
  int *piVar2;
  ulonglong uVar3;
  undefined **ppuVar4;
  int aiStack_30 [12];
  
  piVar2 = (int *)FUN_82efc90c();
  iVar1 = *piVar2;
  uVar3 = 0;
  ppuVar4 = &PTR_s_HS180_83334ea0;
  do {
    func_0x8223a598(aiStack_30,*ppuVar4);
    if (iVar1 == aiStack_30[0]) {
      return 1;
    }
    uVar3 = uVar3 + 4;
    ppuVar4 = ppuVar4 + 1;
  } while ((uVar3 & 0xffffffff) < 0x30);
  return 0;
}

