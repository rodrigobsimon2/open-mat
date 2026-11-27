// rea decompile_all
// name: FUN_8223f1a8
// address: 0x8223f1a8
// body: available
// range: 0x8223f1a8-0x8223f21b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_8223f1a8(ushort *param_1)

{
  ushort uVar1;
  
  uVar1 = *param_1;
  if ((uVar1 & 0x200) == 0) {
    return 0;
  }
  return (int)param_1 +
         ((uVar1 >> 0xe & 1) + (uVar1 >> 0xd & 1) + (uVar1 >> 0xc & 1) + (uVar1 >> 0xb & 1) +
         (uVar1 >> 10 & 1)) * ((uVar1 >> 2 & 8) + 8) +
         (uint)(uVar1 >> 0xf) * ((uVar1 >> 5 & 1) + 2) * 0xc + 8;
}

