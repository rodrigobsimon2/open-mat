// rea decompile_all
// name: FUN_8277f820
// address: 0x8277f820
// body: available
// range: 0x8277f820-0x8277f8d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_8277f820(int param_1,char *param_2,ulonglong param_3)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  bool bVar4;
  longlong lVar5;
  
  if ((param_2 == (char *)0x0) || (pcVar2 = param_2, (param_3 & 0xffffffff) == 0)) {
    bVar4 = false;
  }
  else {
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    pcVar2 = pcVar2 + (-1 - (int)param_2);
    if ((char *)0x1f < pcVar2) {
      pcVar2 = (char *)0x1f;
    }
    puVar3 = (undefined4 *)(param_1 + -4);
    lVar5 = 8;
    do {
      puVar3 = puVar3 + 1;
      *puVar3 = 0;
      lVar5 = lVar5 + -1;
    } while (lVar5 != 0);
    FUN_82efcac0(param_1,param_2,pcVar2);
    lVar5 = FUN_827a4b28(param_3,0,0,0);
    bVar4 = lVar5 != 0;
    *(int *)(param_1 + 0x20) = (int)lVar5;
  }
  return bVar4;
}

