// rea decompile_all
// name: FUN_82efdc58
// address: 0x82efdc58
// body: available
// range: 0x82efdc58-0x82efdd37 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 35d0345e943acbb3b9493e0e748b4cf85274c01cca8bf3b2558900cf9afddf3a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_controller_probe/seeds.tsv (sha256 4d8b1c699af8e57bfc403bcd016e3647542daa18dec47c7365687e9c0c2b5f1e: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82efdc58(double param_1)

{
  double dVar1;
  double dVar2;
  double dVar3;
  
  param_1 = ABS(param_1);
  dVar2 = (double)(longlong)(dRam83344670 * (dRam83344668 + param_1));
  dVar1 = dVar2 - (double)fRam8334468c;
  dVar1 = -(dRam83344698 * dVar1 - -(dRam83344690 * dVar1 - param_1));
  dVar3 = dVar1 * dVar1;
  dVar1 = ((((((((dRam833446d8 * dVar3 + dRam833446d0) * dVar3 + dRam833446c8) * dVar3 +
               dRam833446c0) * dVar3 + dRam833446b8) * dVar3 + dRam833446b0) * dVar3 + dRam833446a8)
            * dVar3 + dRam833446a0) * dVar3 + 1.0) * dVar1;
  if (((longlong)dVar2 & 1U) != 0) {
    dVar1 = -dVar1;
  }
  if (param_1 == (double)fRam83344680) {
    return (double)fRam83344684;
  }
  dVar2 = dRam83344c28;
  if ((dRam83344668 + param_1) - dRam83344678 < 0.0) {
    dVar2 = dVar1;
  }
  return dVar2;
}

