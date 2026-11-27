// rea decompile_all
// name: FUN_82c639f8
// address: 0x82c639f8
// body: available
// range: 0x82c639f8-0x82c63b0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dacfc6ee1495cbdaf89b904a2f3825f5a7299de0a46c8823bf648ee992a7d757
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_waza_descriptor_probe/seeds.tsv (sha256 4944f4d562097e3e8b0d235d22cba55ac9c84dd473f4688d36f2c33b942c5a0f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c639f8(int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  char cVar4;
  double dVar5;
  
  if ((*(int *)(DAT_83574a08 + 0x34c) == 0) &&
     ((((iVar2 = (**(code **)(*param_1 + 0xbc))(), iVar2 < 0 || (9 < iVar2)) ||
       (iVar2 = *(int *)((iVar2 + 0x5f) * 4 + DAT_83574a08), iVar2 == 0)) ||
      (-1 < *(int *)(iVar2 + 0x674))))) {
    piVar3 = (int *)func_0x8223c4f8(0xffffffff82012250);
    iVar2 = *piVar3;
    if (((((DAT_8344ac98 != 0) && (iVar1 = param_1[0x199], -1 < iVar1)) && (iVar1 < 2)) &&
        ((*(int *)(iVar1 * 0x1b8 + DAT_8344ac98 + 0x4838) != 0 &&
         (cVar4 = FUN_82904660(param_1 + 0x1675), cVar4 != '\0')))) &&
       ((dVar5 = (double)func_0x82b98d58(param_1,10), 0.0 < dVar5 &&
        (*(int *)(param_1[0x1bc5] + 0x294) == iVar2)))) {
      return 1;
    }
  }
  return 0;
}

