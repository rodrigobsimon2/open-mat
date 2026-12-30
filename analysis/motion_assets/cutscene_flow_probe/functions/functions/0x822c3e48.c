// rea decompile_all
// name: FUN_822c3e48
// address: 0x822c3e48
// body: available
// range: 0x822c3e48-0x822c3f83 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_822c3e48(int param_1)

{
  ulonglong uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x15c);
  uVar1 = 0xffffffffffffffff;
  if (iVar2 != 2) {
    if ((-1 < iVar2) && (iVar2 < 2)) {
      if (*(int *)(param_1 + 0x164) != 0) {
        iVar2 = iVar2 * 0x3c + param_1;
        if (*(int *)(param_1 + 0xcc) != 0) {
          return (ulonglong)*(uint *)(iVar2 + 0x20) & 0x3ff;
        }
        return (ulonglong)(*(uint *)(iVar2 + 0x1c) >> 0x16);
      }
      uVar1 = func_0x82ecf7e8(0x16,0);
      uVar1 = (-(ulonglong)(*(int *)(param_1 + 0xcc) != 0) & 100) +
              uVar1 + ((uVar1 & 0xffffffff) / 3) * -3 + 3;
    }
    return uVar1;
  }
  if ((*(int *)(param_1 + 0xf0) != 4) && (*(int *)(param_1 + 0xd0) == 0)) {
    return ((ulonglong)(*(int *)(param_1 + 0xcc) == 0) ^ 1) + 200;
  }
  return 200;
}

