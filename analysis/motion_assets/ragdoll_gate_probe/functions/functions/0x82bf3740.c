// rea decompile_all
// name: FUN_82bf3740
// address: 0x82bf3740
// body: available
// range: 0x82bf3740-0x82bf37ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bf3740(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  longlong lVar4;
  int iVar5;
  longlong lVar6;
  
  iVar2 = FUN_82efc90c();
  iVar5 = iVar2 + 4;
  lVar4 = 5;
  do {
    lVar6 = 6;
    puVar1 = (undefined4 *)(iVar5 + -4);
    do {
      puVar3 = puVar1;
      puVar3[1] = 0;
      lVar6 = lVar6 + -1;
      puVar1 = puVar3 + 1;
    } while (lVar6 != 0);
    *(undefined2 *)(puVar3 + 2) = 0;
    *(undefined1 *)((int)puVar3 + 10) = 0;
    FUN_82efca20(iVar5 + 0x1c,0xff,0x6c);
    lVar4 = lVar4 + -1;
    iVar5 = iVar5 + 0x88;
  } while (lVar4 != 0);
  FUN_82efca20(iVar2 + 0x2ac,0,0x6c);
  return;
}

