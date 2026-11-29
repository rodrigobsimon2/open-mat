// rea decompile_all
// name: FUN_827a43c0
// address: 0x827a43c0
// body: available
// range: 0x827a43c0-0x827a4483 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6c44eab37c2dee01acfce773da5ba586597ab25a888effc73941977a22fd4c18
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/yanm_refine_probe/seeds.tsv (sha256 9f111a933462ae1d92d8a7f59b428e9cab6ccd99a7f33b0364a199212393312a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a43c0(int param_1)

{
  float *pfVar1;
  int in_r0;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  
  altv207_13(in_vs32,in_vs41);
  altv207_13(in_vs32,in_vs40);
  altv207_13(in_vs32,in_vs43);
  altv207_13(in_vs32,in_vs42);
  altv207_13(in_vs32,in_vs37);
  pfVar1 = (float *)(in_r0 + param_1 & 0xfffffff0);
  *pfVar1 = in_register_00010390 * in_register_000103f0 +
            in_register_00010394 * in_register_000103d0 +
            in_register_00010398 * in_register_000103e0 + in_vr57 * in_register_000103c0;
  pfVar1[1] = in_register_00010390 * in_register_000103f4 +
              in_register_00010394 * in_register_000103d4 +
              in_register_00010398 * in_register_000103e4 + in_vr57 * in_register_000103c4;
  pfVar1[2] = in_register_00010390 * in_register_000103f8 +
              in_register_00010394 * in_register_000103d8 +
              in_register_00010398 * in_register_000103e8 + in_vr57 * in_register_000103c8;
  pfVar1[3] = in_register_00010390 * in_vr63 + in_register_00010394 * in_vr61 +
              in_register_00010398 * in_vr62 + in_vr57 * in_vr60;
  return;
}

