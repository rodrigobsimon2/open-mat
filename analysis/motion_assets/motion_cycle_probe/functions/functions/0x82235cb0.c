// rea decompile_all
// name: entry
// address: 0x82235cb0
// body: available
// range: 0x82235cb0-0x82235d17 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 64136ff72ce9294df2be8afc4cc10471cf1f12608496eff414810ef7cd3942e1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_cycle_probe/seeds.tsv (sha256 ef5a8c196360b9f4a93b88771c3b186280d9595a24fdad0ea4c2938a3999e9d1: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte * entry(int *param_1,uint param_2,byte *param_3)

{
  int iVar1;
  byte *pbVar2;
  byte *pbVar3;
  
  iVar1 = *param_1;
  if (iVar1 != 0) {
    pbVar2 = *(byte **)(iVar1 + 8);
    pbVar3 = pbVar2 + *(int *)(iVar1 + 4) * 0x10;
    if ((param_3 == (byte *)0x0) ||
       ((pbVar2 <= param_3 && (pbVar3 = param_3, param_3 < pbVar2 + *(int *)(iVar1 + 4) * 0x10)))) {
      while (pbVar3 = pbVar3 + -0x10, pbVar2 <= pbVar3) {
        if (*pbVar3 == param_2) {
          return pbVar3;
        }
      }
    }
  }
  return (byte *)0x0;
}

