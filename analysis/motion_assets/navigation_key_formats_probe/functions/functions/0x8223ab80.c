// rea decompile_all
// name: FUN_8223ab80
// address: 0x8223ab80
// body: available
// range: 0x8223ab80-0x8223ac97 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8223ab80(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = FUN_82efc908();
  if (*(int *)(iVar3 + 8) != 0) {
    iVar4 = 0;
    if (0 < *(int *)(iVar3 + 0x10)) {
      iVar5 = 0;
      do {
        iVar2 = *(int *)(iVar5 + *(int *)(iVar3 + 8));
        if (iVar2 != 0) {
          if (*(int *)(iVar2 + 8) != 0) {
            func_0x8224bc88();
          }
          *(undefined4 *)(iVar5 + *(int *)(iVar3 + 8)) = 0;
        }
        iVar4 = iVar4 + 1;
        iVar5 = iVar5 + 4;
      } while (iVar4 < *(int *)(iVar3 + 0x10));
    }
  }
  FUN_82efca20(*(undefined4 *)(iVar3 + 4),0,0x7c);
  *(undefined4 *)(iVar3 + 0x14) = 0;
  *(undefined4 *)(iVar3 + 0x18) = 0;
  iVar4 = 0;
  piVar1 = *(int **)(iVar3 + 0xc);
  do {
    if (*(int *)(*piVar1 + iVar4) != 0) {
      iVar3 = 0;
      do {
        iVar5 = *(int *)(*(int *)(*piVar1 + iVar4) + iVar3);
        if (iVar5 != 0) {
          func_0x8279dfd0(iVar5,2);
        }
        *(undefined4 *)(*(int *)(*piVar1 + iVar4) + iVar3) = 0;
        iVar3 = iVar3 + 4;
      } while (iVar3 < 0x5a0);
      if (*(int *)(*piVar1 + iVar4) != 0) {
        func_0x8279dfd0(*(int *)(*piVar1 + iVar4),2);
      }
      *(undefined4 *)(*piVar1 + iVar4) = 0;
    }
    iVar4 = iVar4 + 4;
  } while (iVar4 < 0x94);
  return;
}

