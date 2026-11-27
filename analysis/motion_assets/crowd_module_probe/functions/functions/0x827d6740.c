// rea decompile_all
// name: FUN_827d6740
// address: 0x827d6740
// body: available
// range: 0x827d6740-0x827d68df inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827d6740(int param_1,int param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  
  if (param_1 == 1) {
    uVar5 = 0;
    piVar2 = (int *)0x833dfa9c;
    do {
      if (*piVar2 == *(int *)(param_2 + 8)) {
        (&DAT_833dfa98)[uVar5 * 4] = 0;
        *(undefined4 *)(uVar5 * 0x10 + -0x7cc20564) = 0;
        (&DAT_833dfaa0)[uVar5 * 4] = 0;
        return;
      }
      uVar5 = uVar5 + 1;
      piVar2 = piVar2 + 4;
    } while (uVar5 < 0x40);
    return;
  }
  if (param_1 == 4) {
    puVar1 = (undefined4 *)FUN_827d7768();
    if ((puVar1 != (undefined4 *)0x0) && (*(int *)(param_2 + 0x18) != 0)) {
      iVar4 = 0x3f;
      *puVar1 = 1;
      pcVar3 = (char *)(puVar1 + 2);
      puVar1[1] = uRam833dfa94;
      pcVar6 = *(char **)(param_2 + 0x18);
      do {
        iVar4 = iVar4 + -1;
        if (*pcVar6 == '\0') break;
        *pcVar3 = *pcVar6;
        pcVar3 = pcVar3 + 1;
        pcVar6 = pcVar6 + 1;
      } while (0 < iVar4);
      *pcVar3 = '\0';
      return;
    }
  }
  else if (param_1 == 8) {
    uVar5 = 0;
    piVar2 = (int *)0x833dfa9c;
    while ((piVar2[-1] != 1 || (*piVar2 != *(int *)(param_2 + 8)))) {
      uVar5 = uVar5 + 1;
      piVar2 = piVar2 + 4;
      if (0x3f < uVar5) {
        return;
      }
    }
    (&DAT_833dfa98)[uVar5 * 4] = 2;
  }
  return;
}

