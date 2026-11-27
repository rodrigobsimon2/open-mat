// rea decompile_all
// name: FUN_82bdf0c8
// address: 0x82bdf0c8
// body: available
// range: 0x82bdf0c8-0x82bdf193 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82bdf0c8(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  iVar2 = FUN_82efc904();
  iVar1 = DAT_833dfa84;
  if (DAT_833dfa84 != 0) {
    if ((*(undefined4 **)(iVar2 + 0xa4) != *(undefined4 **)(iVar2 + 0xa8)) &&
       (puVar5 = *(undefined4 **)(iVar2 + 0xa4), puVar4 = puVar5,
       puVar5 != *(undefined4 **)(iVar2 + 0xa8))) {
      do {
        puVar4 = puVar4 + 1;
        iVar3 = func_0x827d2aa0(iVar1,*puVar5);
        if (iVar3 == 0) {
          FUN_82efe290(puVar5,puVar4,(*(int *)(iVar2 + 0xa8) - (int)puVar4 >> 2) << 2);
          iVar3 = *(int *)(iVar2 + 0xa8) + -4;
          *(int *)(iVar2 + 0xa8) = iVar3;
          if (*(int *)(iVar2 + 0xa4) == iVar3) {
            return 1;
          }
          if (puVar5 == *(undefined4 **)(iVar2 + 0xa8)) {
            return 0;
          }
        }
        puVar5 = puVar5 + 1;
      } while (puVar5 != *(undefined4 **)(iVar2 + 0xa8));
    }
  }
  return 0;
}

