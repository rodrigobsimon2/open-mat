// rea decompile_all
// name: FUN_82e17370
// address: 0x82e17370
// body: available
// range: 0x82e17370-0x82e1741b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_82e17370(void)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  longlong lVar5;
  int *piVar6;
  
  piVar1 = (int *)FUN_82efc8fc();
  piVar4 = piVar1 + 0x14;
  lVar5 = 5;
  piVar6 = piVar1;
  do {
    iVar2 = func_0x8279d3b0();
    if (iVar2 == 0) {
      puVar3 = (undefined4 *)func_0x8279dd90(1,2);
    }
    else {
      puVar3 = (undefined4 *)func_0x8279cf88(0xc);
    }
    *piVar6 = (int)puVar3;
    lVar5 = lVar5 + -1;
    *puVar3 = 0;
    *(undefined4 *)(*piVar6 + 4) = 0;
    *(undefined4 *)(*piVar6 + 8) = 0;
    piVar6[5] = 1;
    piVar6[0x11] = 0;
    piVar6 = piVar6 + 1;
    piVar4[3] = -1;
    piVar4 = piVar4 + 2;
    *piVar4 = -1;
  } while (lVar5 != 0);
  piVar1[0xd] = 0;
  piVar1[0xe] = 0;
  piVar1[0xf] = 0;
  piVar1[0x10] = 0;
  piVar1[10] = 0;
  piVar1[0xb] = 0;
  piVar1[0xc] = 0;
  return piVar1;
}

