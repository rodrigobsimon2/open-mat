// rea decompile_all
// name: FUN_82908050
// address: 0x82908050
// body: available
// range: 0x82908050-0x82908127 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_82908050(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  if ((DAT_83577bb4 != 0) && (-1 < param_2)) {
    if ((DAT_83574928 == 8) || (iVar2 = DAT_83574a08, DAT_83574928 == 9)) {
      iVar2 = 0;
    }
    if ((param_1 < 0) || (9 < param_1)) {
      iVar2 = 0;
    }
    else {
      iVar2 = *(int *)((param_1 + 0x5f) * 4 + iVar2);
    }
    iVar2 = *(int *)((param_2 + 1) * 0x20 + *(int *)(iVar2 + 0x7248));
    if (iVar2 != 0) {
      if (*(int *)(iVar2 + 8) == 1) {
        uVar1 = *(uint *)(iVar2 + 0x30);
      }
      else {
        if (*(int *)(iVar2 + 8) != 2) {
          return false;
        }
        uVar1 = *(uint *)(iVar2 + 0x28) >> 6;
      }
      if ((uVar1 & 7) == 1) {
        return 2;
      }
      return (uVar1 & 7) == 2;
    }
  }
  return false;
}

