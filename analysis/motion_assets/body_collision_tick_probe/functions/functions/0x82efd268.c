// rea decompile_all
// name: FUN_82efd268
// address: 0x82efd268
// body: available
// range: 0x82efd268-0x82efd35f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82efd268(double param_1,undefined8 param_2,int param_3)

{
  int iVar1;
  double dVar2;
  double dVar3;
  
  dVar3 = ABS(param_1);
  if (dVar3 <= (double)DAT_8334453c) {
    dVar2 = dVar3 * dVar3;
    iVar1 = param_3;
    if ((param_3 == 0) && (param_1 == (double)DAT_83344530)) {
      return param_1;
    }
  }
  else {
    dVar2 = ((double)DAT_83344534 - dVar3) * (double)DAT_8334453c;
    dVar3 = -(SQRT(dVar2) * (double)DAT_83344538);
    iVar1 = 1 - param_3;
  }
  iVar1 = iVar1 * 8;
  dVar3 = (((((DAT_83344580 * dVar2 + DAT_83344578) * dVar2 + DAT_83344570) * dVar2 + DAT_83344568)
            * dVar2 + DAT_83344560) * dVar2 * dVar3) /
          (((((DAT_833445a8 + dVar2) * dVar2 + DAT_833445a0) * dVar2 + DAT_83344598) * dVar2 +
           DAT_83344590) * dVar2 + DAT_83344588) + dVar3;
  if (param_3 == 0) {
    dVar2 = *(double *)(&DAT_83344540 + iVar1) + dVar3;
    if (param_1 < 0.0) {
      dVar2 = -(*(double *)(&DAT_83344540 + iVar1) + dVar3);
    }
    return dVar2;
  }
  dVar2 = *(double *)(&DAT_83344540 + iVar1) - dVar3;
  if (param_1 < 0.0) {
    dVar2 = *(double *)(&DAT_83344550 + iVar1) + dVar3;
  }
  return dVar2;
}

