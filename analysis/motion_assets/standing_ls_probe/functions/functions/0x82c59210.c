// rea decompile_all
// name: FUN_82c59210
// address: 0x82c59210
// body: available
// range: 0x82c59210-0x82c592df inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5b489a343fee508b84f43cc9fefc0b21346b18e9a63425149929e3aa6fec67fd
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_ls_probe/seeds.tsv (sha256 23bba5afdc26a51d9a08bf558a7158f2a0323b0a60f9018ba1cecc50446612bb: 16 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 15 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c59210(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  char cVar3;
  int iVar1;
  int iVar2;
  int local_40 [16];
  
  FUN_82efc90c();
  cVar3 = func_0x82ee8980(DAT_83574a00);
  if (((cVar3 == '\x06') && (DAT_8335d5b0 != 0)) && (*(int *)(DAT_8335d5b0 + 4) == 0)) {
    iVar1 = func_0x82c54808(DAT_834501cc,param_2,param_3);
    iVar2 = func_0x82319520(DAT_8335d5b0);
    iVar1 = *(int *)(iVar1 + 0x54);
    if ((2000 < iVar1) && (iVar1 < 0x7d6)) {
      local_40[0] = 1;
      local_40[1] = 2;
      local_40[2] = 3;
      local_40[3] = 4;
      local_40[4] = 5;
      if (local_40[iVar1 + -0x7d1] <= iVar2) {
        return 1;
      }
    }
  }
  return 0;
}

