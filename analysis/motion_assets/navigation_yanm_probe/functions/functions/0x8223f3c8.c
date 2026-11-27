// rea decompile_all
// name: FUN_8223f3c8
// address: 0x8223f3c8
// body: available
// range: 0x8223f3c8-0x8223f463 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 77fa4e92cdb1c2e9e33cff14d99b878fe5a35717cfa72bf5a8e25cc8518516e2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_yanm_probe/seeds.tsv (sha256 086f1654ff798ccf01f417884ca15830f9df7b034d4cfb566641a87bbe79c1a9: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_8223f3c8(ushort *param_1)

{
  ushort uVar1;
  uint uVar2;
  
  uVar1 = *param_1;
  if ((uVar1 & 4) == 0) {
    return 0;
  }
  uVar2 = uVar1 >> 2 & 8;
  return (int)param_1 +
         ((uVar1 >> 0xe & 1) + (uVar1 >> 0xd & 1) + (uVar1 >> 0xc & 1) + (uVar1 >> 0xb & 1) +
          (uVar1 >> 10 & 1) + (uVar1 >> 9 & 1) + (uVar1 >> 4 & 1) + (uVar1 >> 3 & 1)) * (uVar2 + 8)
         + (uVar1 >> 8 & 1) * (uVar2 + 0x18) + (uint)(uVar1 >> 0xf) * ((uVar1 >> 5 & 1) + 2) * 0xc +
         8;
}

