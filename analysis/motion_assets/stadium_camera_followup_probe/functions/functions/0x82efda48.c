// rea decompile_all
// name: FUN_82efda48
// address: 0x82efda48
// body: available
// range: 0x82efda48-0x82efdb77 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ec69310e6fa54f0c629d939c01c86740299604b78cb81859b63ddde4379abd2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_followup_probe/seeds.tsv (sha256 753140768fe53c22a967a85b49f947dcbe682fad66fa2a87d325e0698b9c44cb: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82efda48(double param_1,double param_2)

{
  uint uVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  
  if (param_2 == (double)fRam83344658) {
    dVar3 = dRam833445b8;
    if (param_1 == (double)fRam83344658) {
      if (((ulonglong)param_2 & 0x8000000000000000) == 0) {
        return param_1;
      }
      if (((ulonglong)param_1 & 0x8000000000000000) == 0) {
        return dRam833445c0;
      }
      return -dRam833445c0;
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
    if (dRam833445c8 < dVar3) {
      uVar1 = uVar1 + 1;
      dVar3 = (dRam833445d8 * dVar3 - (double)fRam83344660) / (dRam833445d8 + dVar3);
    }
    dVar4 = dVar3 * dVar3;
    dVar3 = ((((dRam83344600 * dVar4 + dRam833445f8) * dVar4 + dRam833445f0) * dVar4 + dRam833445e8)
             * dVar4 * dVar3) /
            ((((dRam83344620 + dVar4) * dVar4 + dRam83344618) * dVar4 + dRam83344610) * dVar4 +
            dRam83344608) + dVar3;
    if (1 < uVar1) {
      dVar3 = -dVar3;
    }
    dVar3 = *(double *)(uVar1 * 8 + -0x7ccbb9d0) + dVar3;
  }
  if (param_2 < 0.0) {
    dVar3 = dRam833445c0 - dVar3;
  }
  if (((ulonglong)param_1 & 0x8000000000000000) != 0) {
    return -dVar3;
  }
  return dVar3;
}

