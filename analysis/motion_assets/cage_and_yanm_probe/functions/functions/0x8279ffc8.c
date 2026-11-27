// rea decompile_all
// name: FUN_8279ffc8
// address: 0x8279ffc8
// body: available
// range: 0x8279ffc8-0x827a009b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e8955c3b604cc04a2a6585b056d4fe12790b60984f0e3690192c9bb1b210905a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/cage_and_yanm_probe/seeds.tsv (sha256 2a37ddcaeb963077828c787af6c8a87ba6114f8a8d56323462b74dd9ab03ebd4: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_8279ffc8(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  char cVar1;
  int iVar2;
  char *pcVar4;
  undefined8 uVar3;
  char *pcVar5;
  int aiStack_40 [16];
  
  pcVar4 = (char *)FUN_82efc904();
  if (pcVar4 != (char *)0x0) {
    if ((param_2 & 0xffffffff) == 0) {
      return 2;
    }
    if (((param_3 & 0xffffffff) != 0) && (pcVar5 = pcVar4, &stack0x00000000 != (undefined1 *)0x40))
    {
      do {
        cVar1 = *pcVar5;
        pcVar5 = pcVar5 + 1;
      } while (cVar1 != '\0');
      pcVar5 = pcVar5 + (-1 - (int)pcVar4);
      if (pcVar5 != (char *)0xffffffff) {
        aiStack_40[0] = 0;
        uVar3 = func_0x8279f9d0(aiStack_40,param_3);
        iVar2 = aiStack_40[0];
        if ((int)uVar3 != 0) {
          return uVar3;
        }
        if ((int)param_2 <= (int)(pcVar5 + aiStack_40[0])) {
          return 2;
        }
        FUN_82efcac0(pcVar4 + (int)pcVar5,param_3,aiStack_40[0] + 1);
        (pcVar4 + (int)pcVar5)[iVar2] = '\0';
        return 0;
      }
    }
  }
  return 1;
}

