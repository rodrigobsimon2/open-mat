// rea decompile_all
// name: FUN_829032b8
// address: 0x829032b8
// body: available
// range: 0x829032b8-0x8290332f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4bbb710228889f5c6cea28279916814737b49cc99b0d03131d8e949d580e339
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/fight_position_probe/seeds.tsv (sha256 3edb0201b9b5e376394c2c0441cf53cc272655285706b35b329bcec189122064: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_829032b8(undefined8 param_1,ulonglong param_2,undefined8 param_3)

{
  int iVar1;
  longlong lVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  
  lVar2 = FUN_82efc900();
  lVar5 = 0;
  iVar1 = *(int *)((int)((param_2 + 1 & 0xffffffff) << 2) + (int)lVar2);
  if (0 < iVar1) {
    do {
      lVar4 = ((param_2 & 0x1ffffff) * 0x80 + lVar5) * 0x354 + lVar2;
      iVar3 = func_0x827a0308(lVar4 + 0x10,param_3,4);
      if (iVar3 == 0) {
        return lVar4 + 0xc;
      }
      lVar5 = lVar5 + 1;
    } while ((int)lVar5 < iVar1);
  }
  return 0;
}

