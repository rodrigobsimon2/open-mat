// rea decompile_all
// name: FUN_82efdb78
// address: 0x82efdb78
// body: available
// range: 0x82efdb78-0x82efdc57 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 08d48c026bed7e9f6ba85b7781969f726cb50a8107b461d82467043fa1912d07
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_result_probe/seeds.tsv (sha256 e2c45094dd6d9c7b1d5f3a0934430af68b2a9569367e86f909b724a81c6a3139: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82efdb78(double param_1)

{
  float fVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  
  dVar2 = ABS(param_1);
  fVar1 = fRam83344684;
  if (param_1 < 0.0) {
    fVar1 = fRam83344688;
  }
  dVar4 = (double)(longlong)(dRam83344670 * dVar2);
  dVar3 = -(dRam83344698 * dVar4 - -(dRam83344690 * dVar4 - dVar2));
  dVar5 = dVar3 * dVar3;
  dVar3 = ((((((((dRam833446d8 * dVar5 + dRam833446d0) * dVar5 + dRam833446c8) * dVar5 +
               dRam833446c0) * dVar5 + dRam833446b8) * dVar5 + dRam833446b0) * dVar5 + dRam833446a8)
            * dVar5 + dRam833446a0) * dVar5 + 1.0) * dVar3;
  if (((longlong)dVar4 & 1U) != 0) {
    dVar3 = -dVar3;
  }
  if ((dVar2 != 0.0) && (param_1 = dRam83344c28, dVar2 - dRam83344678 < 0.0)) {
    param_1 = dVar3 * (double)fVar1;
  }
  return param_1;
}

