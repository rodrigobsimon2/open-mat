// rea decompile_all
// name: FUN_82c48198
// address: 0x82c48198
// body: available
// range: 0x82c48198-0x82c4826f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fe2ba02461b74a62f24140ac6efa9dae9546ff3271985f80a529fdc46f11b1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony3_probe/seeds.tsv (sha256 0ffff83ca71440801dcb31c7811f6b9fd7430c270f4df386006e64dec8708524: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82c48198(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  int *piVar1;
  char *pcVar2;
  ulonglong uVar3;
  
  uVar3 = FUN_82efc908();
  piVar1 = (int *)(uVar3 >> 0x20);
  (**(code **)(*piVar1 + 4))();
  piVar1[5] = param_3;
  piVar1[6] = param_4;
  if ((uVar3 & 0x200) != 0) {
    if (DAT_83574910 == 0) {
      if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
        pcVar2 = "object/400.pac";
      }
      else if (DAT_835748f4 == 4) {
        pcVar2 = "object/305.pac";
      }
      else {
        pcVar2 = "object/020.pac";
      }
    }
    else {
      pcVar2 = "object/410.pac";
    }
    FUN_82c47ba8(piVar1,0,pcVar2);
  }
  piVar1[7] = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

