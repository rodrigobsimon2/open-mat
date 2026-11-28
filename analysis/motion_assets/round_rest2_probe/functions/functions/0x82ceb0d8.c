// rea decompile_all
// name: FUN_82ceb0d8
// address: 0x82ceb0d8
// body: available
// range: 0x82ceb0d8-0x82ceb1ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ceb0d8(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = (int *)FUN_82efc908();
  piVar1 = piVar2 + 6;
  if (piVar2[8] < piVar2[7]) {
    iVar3 = piVar1[piVar2[8] + 4];
  }
  else {
    iVar3 = -1;
  }
  *piVar1 = iVar3;
  if ((0 < piVar2[7]) && (iVar3 != -1)) {
    if (*(int *)(*piVar2 + 0x3e28) != 0) {
      *(undefined4 *)(*(int *)(*piVar2 + 0x3e28) + 0x14) = 0x42480000;
      *(undefined4 *)(*(int *)(*piVar2 + 0x3e28) + 0xc) = 0;
      iVar3 = DAT_8344ac48;
      if (DAT_8344ac48 != 0) {
        func_0x829f93f0(*(undefined4 *)(*piVar2 + 0x3e28),
                        *(undefined4 *)((*piVar1 + 6) * 4 + DAT_8344ac48));
        func_0x82ce05b0(iVar3 + 0x1cc,*piVar1);
        *(undefined4 *)(*(int *)(*piVar2 + 0x3e28) + 0x4c) = 0;
        (**(code **)(**(int **)(*piVar2 + 0x3e28) + 0x28))();
        piVar2[9] = 0;
      }
      if (DAT_8344ac84 != 0) {
        func_0x82b74a08(DAT_8344ac84,1);
      }
    }
  }
  iVar3 = *piVar2;
  *(undefined4 *)(iVar3 + 0x3d10) = 0x192;
  *(undefined4 *)(iVar3 + 0x3d14) = 0;
  return 0;
}

