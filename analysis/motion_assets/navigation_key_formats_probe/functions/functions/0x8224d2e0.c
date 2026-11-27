// rea decompile_all
// name: FUN_8224d2e0
// address: 0x8224d2e0
// body: available
// range: 0x8224d2e0-0x8224d387 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8224d2e0(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  
  iVar1 = FUN_82efc908();
  iVar2 = *(int *)(iVar1 + 0xc);
  lVar4 = 0;
  if (0 < iVar2) {
    iVar3 = 0;
    do {
      if ((((*(int *)(iVar1 + 4) != 0) && (-1 < (int)lVar4)) && ((int)lVar4 < iVar2)) &&
         (iVar2 = *(int *)(iVar3 + *(int *)(iVar1 + 4)), iVar2 != 0)) {
        if ((*(int *)(iVar2 + 0x30) != -1) && (*(int *)(iVar2 + 0x60) != 0)) {
          func_0x8224abb8(iVar2);
        }
        func_0x8224bf90(iVar2);
        func_0x8224cb68(iVar1,lVar4);
      }
      iVar2 = *(int *)(iVar1 + 0xc);
      lVar4 = lVar4 + 1;
      iVar3 = iVar3 + 4;
    } while ((int)lVar4 < iVar2);
  }
  func_0x8224caa8(iVar1);
  return;
}

