// rea decompile_all
// name: FUN_822ca6f8
// address: 0x822ca6f8
// body: available
// range: 0x822ca6f8-0x822ca7db inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5b489a343fee508b84f43cc9fefc0b21346b18e9a63425149929e3aa6fec67fd
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_ls_probe/seeds.tsv (sha256 23bba5afdc26a51d9a08bf558a7158f2a0323b0a60f9018ba1cecc50446612bb: 16 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 15 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_822ca6f8(void)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = DAT_8335c890;
  if (DAT_8335c890 != 0) {
    piVar1 = (int *)func_0x822b7180(DAT_8335c890);
    iVar2 = func_0x822b5158(iVar2,0);
    if (((iVar2 != 0) && (piVar1 != (int *)0x0)) &&
       (((iVar2 = *piVar1, iVar2 == 0 || (((iVar2 == 10 || (iVar2 == 0x14)) || (iVar2 == 0x1e)))) ||
        ((((iVar2 == 0x28 || (iVar2 == 0x32)) || (iVar2 == 2000)) ||
         (((iVar2 == 0x7da || (iVar2 == 0x7e4)) ||
          (((iVar2 == 0x7ee || (((iVar2 == 0x7f8 || (iVar2 == 0x802)) || (iVar2 == 0x80c)))) ||
           (iVar2 == 0x7d1)))))))))) {
      return 1;
    }
  }
  return 0;
}

