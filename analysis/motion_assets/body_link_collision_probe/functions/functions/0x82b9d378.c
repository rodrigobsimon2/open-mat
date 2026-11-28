// rea decompile_all
// name: FUN_82b9d378
// address: 0x82b9d378
// body: available
// range: 0x82b9d378-0x82b9d40f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b9d378(int param_1)

{
  int iVar1;
  double dVar2;
  
  if (*(int *)(param_1 + 0x3f04) == 1) {
    iVar1 = *(int *)(param_1 + 0x6ee4);
    dVar2 = 0.0;
    if (iVar1 != 0) {
      *(undefined4 *)(iVar1 + 0x1cc) = 0;
      *(uint *)(iVar1 + 0x1e0) = *(uint *)(iVar1 + 0x1e0) | 1;
    }
    func_0x82d817c8(param_1);
    func_0x82b9a790(param_1 + 0x5654);
    *(float *)(param_1 + 0x6c40) = (float)dVar2;
    func_0x82b5cfe8(param_1,0);
    func_0x82b960e0((ulonglong)*(uint *)(param_1 + 0xbb4) + 0xbbfc);
    *(undefined4 *)(param_1 + 0x3f04) = 2;
  }
  return;
}

