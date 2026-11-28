// rea decompile_all
// name: FUN_82ba4970
// address: 0x82ba4970
// body: available
// range: 0x82ba4970-0x82ba4a93 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba4970(int param_1,undefined8 *param_2)

{
  char cVar2;
  int iVar1;
  undefined1 auStack_38 [32];
  
  if (DAT_83574a08 != 0) {
    if (*(int *)(DAT_83574a08 + 0x3780) == *(int *)(param_1 + 0x664)) {
      if (*(int *)(param_1 + 0x51b8) != 0) {
        return;
      }
      FUN_82efcac0(auStack_38,param_2 + 7,0x18);
      cVar2 = func_0x82b97cc0(param_1 + 0x51c4,*param_2,param_2[1],param_2[2],param_2[3],param_2[4],
                              param_2[5],param_2[6]);
    }
    else {
      if (*(int *)(DAT_83574a08 + 0x3884) != *(int *)(param_1 + 0x664)) {
        return;
      }
      if (*(int *)(param_1 + 0x51b8) != 0) {
        return;
      }
      FUN_82efcac0(auStack_38,param_2 + 7,0x18);
      cVar2 = func_0x82b97cc0(param_1 + 0x51c4,*param_2,param_2[1],param_2[2],param_2[3],param_2[4],
                              param_2[5],param_2[6]);
    }
    if (cVar2 != '\0') {
      func_0x822c1278(param_1,param_2);
      iVar1 = func_0x82b95e08();
      func_0x82b96fa8(param_1,iVar1 == 0,param_1 + 0x51bc);
      *(undefined4 *)(param_1 + 0x51b8) = 1;
    }
  }
  return;
}

