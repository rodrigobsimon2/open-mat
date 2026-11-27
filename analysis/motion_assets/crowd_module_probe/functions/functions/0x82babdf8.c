// rea decompile_all
// name: FUN_82babdf8
// address: 0x82babdf8
// body: available
// range: 0x82babdf8-0x82babf9b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82babdf8(void)

{
  int iVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  longlong lVar6;
  
  piVar3 = (int *)FUN_82efc904();
  iVar5 = DAT_833dfa84;
  if (DAT_833dfa84 != 0) {
    iVar4 = *piVar3;
    if ((iVar4 == 0) || (iVar4 == 3)) {
      piVar3 = piVar3 + 6;
      lVar6 = 6;
      do {
        if (piVar3[-2] == 4) {
          iVar5 = FUN_82babae8(piVar3[-1]);
          *piVar3 = iVar5;
          if (iVar5 == 0) {
            piVar3[-2] = 0;
            piVar3[-1] = 0xf;
            *piVar3 = 0;
            piVar3[1] = 0;
          }
          else {
            piVar3[-2] = 5;
          }
        }
        lVar6 = lVar6 + -1;
        piVar3 = piVar3 + 4;
      } while (lVar6 != 0);
    }
    else {
      if (iVar4 == 1) {
        func_0x827d26f8(DAT_833dfa84,0xffffffffe5503d4a,3);
      }
      else {
        if (iVar4 != 2) {
          return;
        }
        if (DAT_83574a08 != 0) {
          iVar4 = *(int *)(DAT_83574a08 + 0x17c);
          bVar2 = false;
          iVar1 = *(int *)(DAT_83574a08 + 0x180);
          if (((iVar4 != 0) && (iVar1 != 0)) &&
             ((*(int *)(iVar4 + 0xef0) != 0 ||
              (((*(int *)(iVar4 + 0xef8) != 0 || (*(int *)(iVar1 + 0xef0) != 0)) ||
               (*(int *)(iVar1 + 0xef8) != 0)))))) {
            bVar2 = true;
          }
          iVar4 = func_0x82b7e0e0();
          if (((*(int *)(DAT_83574a08 + 0x3a48) == 0) && (iVar4 == 0)) && (!bVar2)) {
            iVar5 = func_0x827d26f8(iVar5,0x6fa00578,3);
            piVar3[2] = iVar5;
            *piVar3 = 3;
            return;
          }
          *piVar3 = 0;
          piVar3[2] = 0;
          piVar3[1] = 0xf;
          piVar3[3] = 0;
          return;
        }
      }
      *piVar3 = 0;
      piVar3[2] = 0;
      piVar3[1] = 0xf;
      piVar3[3] = 0;
    }
  }
  return;
}

