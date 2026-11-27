// rea decompile_all
// name: FUN_82efdc58
// address: 0x82efdc58
// body: available
// range: 0x82efdc58-0x82efdd37 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6041fffc720adb15164f4c06e95040eccbe7c78c30f55815ae2bf586cb3eecee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_apply_probe/seeds.tsv (sha256 b81624424f6bb48997430e272ad954626a445873566fb8a2cca64b7b1b1e5a36: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82efdc58(double param_1)

{
  double dVar1;
  double dVar2;
  double dVar3;
  
  param_1 = ABS(param_1);
  dVar2 = (double)(longlong)(DAT_83344670 * (DAT_83344668 + param_1));
  dVar1 = dVar2 - (double)DAT_8334468c;
  dVar1 = -(DAT_83344698 * dVar1 - -(DAT_83344690 * dVar1 - param_1));
  dVar3 = dVar1 * dVar1;
  dVar1 = ((((((((DAT_833446d8 * dVar3 + DAT_833446d0) * dVar3 + DAT_833446c8) * dVar3 +
               DAT_833446c0) * dVar3 + DAT_833446b8) * dVar3 + DAT_833446b0) * dVar3 + DAT_833446a8)
            * dVar3 + DAT_833446a0) * dVar3 + 1.0) * dVar1;
  if (((longlong)dVar2 & 1U) != 0) {
    dVar1 = -dVar1;
  }
  if (param_1 == (double)DAT_83344680) {
    return (double)DAT_83344684;
  }
  dVar2 = DAT_83344c28;
  if ((DAT_83344668 + param_1) - DAT_83344678 < 0.0) {
    dVar2 = dVar1;
  }
  return dVar2;
}

