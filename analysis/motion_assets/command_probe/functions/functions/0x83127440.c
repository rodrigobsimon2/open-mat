// rea decompile_all
// name: FUN_83127440
// address: 0x83127440
// body: available
// range: 0x83127440-0x831274eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 21a0dd0f6d7ec10e9c25d85673df10625779410bb862ec5e7dd15ed52678838a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/command_probe/seeds.tsv (sha256 99725935852a0fad2251f924db61ffe89653eea32474037669ad1b602bf17304: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_83127440(undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  ulonglong uVar2;
  uint *puVar3;
  undefined1 auStack_80 [16];
  undefined1 auStack_70 [88];
  
  uVar2 = 0xffffffffffffffff;
  if (((DAT_83574a08 != 0) && (-1 < param_2)) && (param_2 < 10)) {
    iVar1 = *(int *)((param_2 + 0x5f) * 4 + DAT_83574a08);
    if (iVar1 != 0) {
      FUN_82ef11a8(auStack_80,param_3);
      puVar3 = (uint *)func_0x82ef2718(auStack_70,DAT_83577768,param_4,auStack_80,
                                       *(undefined4 *)(iVar1 + 0x7248));
      if (puVar3[1] == 2) {
        uVar2 = (ulonglong)*puVar3;
      }
      else {
        uVar2 = 0xffffffffffffffff;
      }
    }
  }
  return uVar2;
}

