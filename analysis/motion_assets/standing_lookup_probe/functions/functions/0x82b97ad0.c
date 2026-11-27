// rea decompile_all
// name: FUN_82b97ad0
// address: 0x82b97ad0
// body: available
// range: 0x82b97ad0-0x82b97ba3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b97ad0(uint *param_1,char *param_2)

{
  uint uVar1;
  char cVar2;
  
  if (param_2 != (char *)0x0) {
    uVar1 = *param_1 & 0x3f;
    if (uVar1 == 0x24) {
      cVar2 = '0';
    }
    else if (uVar1 < 10) {
      cVar2 = (char)uVar1 + '0';
    }
    else {
      cVar2 = (char)uVar1 + '7';
    }
    *param_2 = cVar2;
    uVar1 = *param_1 >> 6 & 0x3f;
    cVar2 = (char)uVar1;
    if (uVar1 < 10) {
      cVar2 = cVar2 + '0';
    }
    else {
      cVar2 = cVar2 + '7';
    }
    param_2[1] = cVar2;
    param_2[2] = ((byte)(*param_1 >> 0xc) & 0xf) + 0x30;
    param_2[3] = ((byte)(*param_1 >> 0x10) & 0xf) + 0x30;
    uVar1 = *param_1;
    param_2[5] = '\0';
    param_2[4] = ((byte)(uVar1 >> 0x14) & 0xf) + 0x30;
    return 1;
  }
  return 0;
}

