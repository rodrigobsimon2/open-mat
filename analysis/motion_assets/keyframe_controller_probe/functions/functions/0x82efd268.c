// rea decompile_all
// name: FUN_82efd268
// address: 0x82efd268
// body: available
// range: 0x82efd268-0x82efd35f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82efd268(double param_1,undefined8 param_2,int param_3)

{
  int iVar1;
  double dVar2;
  double dVar3;
  
  dVar3 = ABS(param_1);
  if (dVar3 <= (double)fRam8334453c) {
    dVar2 = dVar3 * dVar3;
    iVar1 = param_3;
    if ((param_3 == 0) && (param_1 == (double)fRam83344530)) {
      return param_1;
    }
  }
  else {
    dVar2 = ((double)fRam83344534 - dVar3) * (double)fRam8334453c;
    dVar3 = -(SQRT(dVar2) * (double)fRam83344538);
    iVar1 = 1 - param_3;
  }
  iVar1 = iVar1 * 8;
  dVar3 = (((((dRam83344580 * dVar2 + dRam83344578) * dVar2 + dRam83344570) * dVar2 + dRam83344568)
            * dVar2 + dRam83344560) * dVar2 * dVar3) /
          (((((dRam833445a8 + dVar2) * dVar2 + dRam833445a0) * dVar2 + dRam83344598) * dVar2 +
           dRam83344590) * dVar2 + dRam83344588) + dVar3;
  if (param_3 == 0) {
    dVar3 = *(double *)(iVar1 + -0x7ccbbac0) + dVar3;
    if (param_1 < 0.0) {
      dVar3 = -dVar3;
    }
    return dVar3;
  }
  dVar2 = *(double *)(iVar1 + -0x7ccbbac0) - dVar3;
  if (param_1 < 0.0) {
    dVar2 = *(double *)(iVar1 + -0x7ccbbab0) + dVar3;
  }
  return dVar2;
}

