// rea decompile_all
// name: FUN_827d6f88
// address: 0x827d6f88
// body: available
// range: 0x827d6f88-0x827d700b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_827d6f88(void)

{
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined8 uVar1;
  undefined4 *puVar5;
  ulonglong uVar6;
  
  iVar2 = FUN_82efc908();
  iVar3 = func_0x827da8b0(iVar2 + 4);
  if (iVar3 == -1) {
    uVar1 = 0;
  }
  else {
    if (iVar3 == 0) {
      puVar5 = (undefined4 *)(iVar2 + 0x48);
      uVar6 = 0;
      do {
        puVar4 = (undefined4 *)func_0x827da818(iVar2 + 4,uVar6);
        if (puVar4 == (undefined4 *)0x0) {
          *puVar5 = 0;
        }
        else {
          *puVar5 = *puVar4;
        }
        uVar6 = uVar6 + 1;
        puVar5 = puVar5 + 2;
      } while ((uVar6 & 0xffffffff) < 0xfa);
    }
    uVar1 = 1;
  }
  return uVar1;
}

