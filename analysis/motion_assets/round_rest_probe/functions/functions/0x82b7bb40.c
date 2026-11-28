// rea decompile_all
// name: FUN_82b7bb40
// address: 0x82b7bb40
// body: available
// range: 0x82b7bb40-0x82b7bbe7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b7bb40(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  
  iVar1 = FUN_82efc908();
  piVar2 = (int *)func_0x82b7baa8(iVar1,0);
  if (piVar2 != (int *)0x0) {
    while( true ) {
      func_0x82cb7bf8(piVar2);
      if (piVar2 == (int *)0x0) {
        iVar3 = -1;
      }
      else {
        iVar3 = piVar2[0x199];
      }
      uVar5 = iVar3 + 1;
      if (9 < uVar5) break;
      piVar4 = (int *)((iVar3 + 0x60) * 4 + iVar1);
      while (((((int)uVar5 < 0 || (9 < (int)uVar5)) ||
              (piVar2 = (int *)*piVar4, piVar2 == (int *)0x0)) ||
             (iVar3 = (**(code **)(*piVar2 + 0xb8))(piVar2), iVar3 == 0))) {
        uVar5 = uVar5 + 1;
        piVar4 = piVar4 + 1;
        if (9 < uVar5) {
          return;
        }
      }
    }
  }
  return;
}

