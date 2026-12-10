// rea decompile_all
// name: FUN_82c47ae0
// address: 0x82c47ae0
// body: available
// range: 0x82c47ae0-0x82c47ba7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fe2ba02461b74a62f24140ac6efa9dae9546ff3271985f80a529fdc46f11b1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony3_probe/seeds.tsv (sha256 0ffff83ca71440801dcb31c7811f6b9fd7430c270f4df386006e64dec8708524: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82c47ae0(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  
  iVar2 = FUN_82efc8fc();
  bVar1 = true;
  iVar4 = 0;
  piVar5 = (int *)(iVar2 + 0x20);
  do {
    if (!bVar1) {
      halt_baddata();
    }
    if (piVar5[3] == 0) {
      bVar1 = false;
      if (*piVar5 != -1) {
        iVar3 = func_0x827a1f30();
        if (iVar3 == 0) goto LAB_82c47b84;
        func_0x827a1f50(*piVar5,0);
        *piVar5 = -1;
      }
      iVar3 = func_0x82c47278(iVar2,iVar4);
      if (iVar3 != 0) {
        if (piVar5[1] != 0) {
          func_0x8279dfd0(piVar5[1],0);
        }
        piVar5[1] = 0;
        bVar1 = true;
        piVar5[2] = 0;
        *piVar5 = -1;
        piVar5[3] = 1;
      }
    }
LAB_82c47b84:
    iVar4 = iVar4 + 1;
    piVar5 = piVar5 + 4;
    if (0 < iVar4) {
      if (bVar1) {
        *(undefined4 *)(iVar2 + 0x1c) = 1;
      }
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  } while( true );
}

