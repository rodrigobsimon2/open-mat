// rea decompile_all
// name: FUN_82d844f0
// address: 0x82d844f0
// body: available
// range: 0x82d844f0-0x82d845a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d844f0(int *param_1,int param_2,int param_3,undefined8 param_4,undefined8 param_5)

{
  int *piVar2;
  undefined8 uVar1;
  
  if ((undefined4 *)*param_1 != (undefined4 *)0x0) {
    for (piVar2 = *(int **)*param_1; piVar2 != (int *)0x0; piVar2 = (int *)piVar2[2]) {
      if (*piVar2 == param_2) {
        if ((int *)piVar2[1] == (int *)0x0) {
          return 0;
        }
        piVar2 = *(int **)piVar2[1];
        if (piVar2 == (int *)0x0) {
          return 0;
        }
        do {
          if (*piVar2 == param_3) {
            uVar1 = FUN_82d843f8(piVar2,param_4,param_5);
            return uVar1;
          }
          piVar2 = (int *)piVar2[2];
        } while (piVar2 != (int *)0x0);
        return 0;
      }
    }
  }
  return 0;
}

