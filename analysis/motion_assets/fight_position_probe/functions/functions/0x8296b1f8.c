// rea decompile_all
// name: FUN_8296b1f8
// address: 0x8296b1f8
// body: available
// range: 0x8296b1f8-0x8296b25f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4bbb710228889f5c6cea28279916814737b49cc99b0d03131d8e949d580e339
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/fight_position_probe/seeds.tsv (sha256 3edb0201b9b5e376394c2c0441cf53cc272655285706b35b329bcec189122064: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_8296b1f8(void)

{
  undefined8 uVar1;
  int iVar2;
  char *pcVar3;
  
  uVar1 = FUN_82efc90c();
  pcVar3 = &DAT_8344a2e0;
  while ((*pcVar3 == '\0' || (iVar2 = func_0x827a0308(uVar1,pcVar3,4), iVar2 != 0))) {
    pcVar3 = pcVar3 + 6;
    if (-0x7cbb5cd3 < (int)pcVar3) {
      return 0;
    }
  }
  return 1;
}

