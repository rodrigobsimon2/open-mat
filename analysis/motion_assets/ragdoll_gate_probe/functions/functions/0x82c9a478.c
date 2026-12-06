// rea decompile_all
// name: FUN_82c9a478
// address: 0x82c9a478
// body: available
// range: 0x82c9a478-0x82c9a55b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c9a478(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  int iVar2;
  double dVar3;
  double dVar4;
  
  iVar1 = FUN_82efc90c();
  *(undefined4 *)(iVar1 + 0x2ed8) = 0;
  if (((*(int *)(iVar1 + 0x2dd0) != 0) && (*(int *)(iVar1 + 0x5530) == 0)) &&
     (iVar2 = func_0x82ecfa48(), iVar2 != 0)) {
    iVar2 = FUN_82b98db0(iVar1);
    dVar4 = 0.0;
    if (iVar2 == 0) {
      func_0x82b56648(iVar1);
      dVar3 = dVar4;
      if (dVar4 < (double)DAT_8333a044) {
        dVar3 = (double)(float)((double)DAT_8333a044 / (double)DAT_833c80d4);
      }
      func_0x82b5b960(dVar3,iVar1,param_2,0,0xffffffffffffffff);
    }
    if (*(int *)(iVar1 + 0xbb4) != 0) {
      iVar2 = func_0x82ecfa28();
      if (dVar4 < (double)DAT_8333a044) {
        dVar4 = (double)(float)((double)DAT_8333a044 / (double)DAT_833c80d4);
      }
      func_0x82be69a0(dVar4,*(undefined4 *)(iVar1 + 0xbb4),param_2,*(int *)(iVar2 + 0x24) == 0);
    }
  }
  return;
}

