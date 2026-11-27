// rea decompile_all
// name: FUN_82efda48
// address: 0x82efda48
// body: available
// range: 0x82efda48-0x82efdb77 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 51c90e607454e6e1c2aa41673657ca07efe5c92eeb320b030becc2fc75ceb184
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_weights_probe/seeds.tsv (sha256 0d29c2fc7e4289891e26c675512f04299e241d195f247e1a57e9ab2560a363fa: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82efda48(double param_1,double param_2)

{
  uint uVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  
  if (param_2 == (double)DAT_83344658) {
    dVar3 = DAT_833445b8;
    if (param_1 == (double)DAT_83344658) {
      if (((ulonglong)param_2 & 0x8000000000000000) == 0) {
        return param_1;
      }
      if (((ulonglong)param_1 & 0x8000000000000000) == 0) {
        return DAT_833445c0;
      }
      return -DAT_833445c0;
    }
  }
  else {
    dVar4 = ABS(param_2);
    uVar1 = 0;
    dVar2 = ABS(param_1);
    dVar3 = dVar2;
    if (dVar4 < dVar2) {
      uVar1 = 2;
      dVar3 = dVar4;
      dVar4 = dVar2;
    }
    dVar3 = dVar3 / dVar4;
    if (DAT_833445c8 < dVar3) {
      uVar1 = uVar1 + 1;
      dVar3 = (DAT_833445d8 * dVar3 - (double)DAT_83344660) / (DAT_833445d8 + dVar3);
    }
    dVar4 = dVar3 * dVar3;
    dVar3 = ((((DAT_83344600 * dVar4 + DAT_833445f8) * dVar4 + DAT_833445f0) * dVar4 + DAT_833445e8)
             * dVar4 * dVar3) /
            ((((DAT_83344620 + dVar4) * dVar4 + DAT_83344618) * dVar4 + DAT_83344610) * dVar4 +
            DAT_83344608) + dVar3;
    if (1 < uVar1) {
      dVar3 = -dVar3;
    }
    dVar3 = *(double *)(uVar1 * 8 + -0x7ccbb9d0) + dVar3;
  }
  if (param_2 < 0.0) {
    dVar3 = DAT_833445c0 - dVar3;
  }
  if (((ulonglong)param_1 & 0x8000000000000000) != 0) {
    return -dVar3;
  }
  return dVar3;
}

