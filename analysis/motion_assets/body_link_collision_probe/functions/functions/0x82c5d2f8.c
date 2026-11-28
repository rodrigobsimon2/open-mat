// rea decompile_all
// name: FUN_82c5d2f8
// address: 0x82c5d2f8
// body: available
// range: 0x82c5d2f8-0x82c5d3e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c5d2f8(undefined8 param_1,undefined8 param_2)

{
  undefined8 uVar1;
  ulonglong uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  uVar1 = FUN_82efc908();
  uVar2 = func_0x82ba4bd8();
  if ((((uVar2 & 0xffffffff) != 0) && (iVar3 = func_0x82b9c870(uVar1,uVar2 + 0x330), iVar3 != 0)) &&
     ((*(uint *)(iVar3 + 0x1c) & 8) != 0)) {
    iVar4 = func_0x822c1278(uVar1,param_2);
    iVar5 = func_0x82b6dfa8();
    if (iVar5 == 0) {
      if ((iVar4 == 0) ||
         (((*(short *)(iVar4 + 8) != 0x1f5 && (*(short *)(iVar4 + 10) != 0x259)) &&
          ((*(short *)(iVar4 + 8) != 500 && (*(short *)(iVar4 + 10) != 600)))))) {
        return 1;
      }
    }
    else {
      iVar4 = func_0x82b9c870(uVar1,param_2);
      if ((iVar4 != 0) && (((*(uint *)(iVar4 + 0x18) ^ *(uint *)(iVar3 + 0x18)) & 0xe0) != 0)) {
        return 1;
      }
    }
  }
  return 0;
}

