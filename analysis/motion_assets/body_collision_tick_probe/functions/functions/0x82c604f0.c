// rea decompile_all
// name: FUN_82c604f0
// address: 0x82c604f0
// body: available
// range: 0x82c604f0-0x82c605bb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c604f0(int param_1)

{
  int iVar2;
  ulonglong uVar1;
  
  iVar2 = func_0x822c2840();
  if ((((iVar2 == 0) || (*(short *)(iVar2 + 10) != 0x26a)) &&
      (((*(int *)(param_1 + 0x6c38) == 0 ||
        ((((iVar2 = *(int *)(param_1 + 0x6c74), iVar2 < 0 || (9 < iVar2)) ||
          (*(int *)((iVar2 + 0x5f) * 4 + DAT_83574a08) == 0)) ||
         ((uVar1 = func_0x82ba4bd8(), (uVar1 & 0xffffffff) == 0 ||
          (iVar2 = func_0x82b9c870(param_1,uVar1 + 0x330), iVar2 == 0)))))) ||
       ((*(byte *)(iVar2 + 0x24) & 0x1f) != 0x1a)))) &&
     ((*(int *)(param_1 + 0x737c) == 0 && (*(int *)(param_1 + 0x73dc) != 0)))) {
    return 1;
  }
  return 0;
}

