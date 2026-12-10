// rea decompile_all
// name: FUN_822c4800
// address: 0x822c4800
// body: available
// range: 0x822c4800-0x822c49a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 20ef01729c8cbbc0a14e64cb0ec53f800fffafbb88150e01c0ce2f9ce5313c9c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony5_probe/seeds.tsv (sha256 83ebfa96be2c29bc104f32ff3b844468f7cb08dee8703c37d99532b03614f58a: 17 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 16 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_822c4800(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  ushort extraout_r4;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = FUN_82efc90c();
  if ((1 < extraout_r4) && (extraout_r4 == 2)) {
    if (*(int *)(iVar1 + 0x15c) == 0) {
      iVar6 = 1;
    }
    else {
      if (*(int *)(iVar1 + 0x15c) != 1) {
        halt_baddata();
      }
      iVar6 = 0;
    }
    uVar2 = func_0x82ecf7e8(0,10);
    if (0x31 < uVar2 % 100) {
      if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
        if ((*(int *)(iVar1 + 0x160) == 3) && (*(int *)(iVar1 + 0x17c) == 0)) {
          *(undefined4 *)(iVar1 + 0x1b8) = 0;
        }
      }
      else {
        iVar5 = 0;
        if (DAT_8344ac98 != 0) {
          iVar5 = *(int *)(*(int *)(iVar1 + 0x15c) * 0x1b8 + DAT_8344ac98 + 0x4840);
        }
        iVar4 = *(int *)(iVar1 + 0x160);
        if (((iVar4 != 4) ||
            (((iVar5 != 0x10 && (*(int *)(iVar1 + 0x184) == 0)) &&
             ((*(float *)((iVar6 + 0x49) * 4 + iVar1) <= 0.8 ||
              ((*(uint *)(iVar6 * 0x3c + iVar1 + 0x18) & 1) != 0)))))) &&
           (((iVar4 == 3 || (iVar4 == 4)) && (*(int *)(iVar1 + 0x1b8) < 0)))) {
          uVar3 = FUN_822c3b40(iVar1,1);
          *(undefined4 *)(iVar1 + 0x1b8) = uVar3;
        }
      }
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

