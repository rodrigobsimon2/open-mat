// rea decompile_all
// name: FUN_82ef2c48
// address: 0x82ef2c48
// body: available
// range: 0x82ef2c48-0x82ef2d1f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 527afab0618cf6e0d512fd610639f8d5d5c3e144f1ebe7d57a9b9dc94fe6a948
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_probe/seeds.tsv (sha256 e0467f320beb69e602d1f1b734cbbad9d75a168edeb7af3047093c8b151fd3f8: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_82ef2c48(undefined8 param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  longlong lVar6;
  
  piVar1 = (int *)FUN_82efc90c();
  lVar5 = 0;
  lVar6 = 0x100;
  piVar2 = piVar1;
  do {
    piVar2[1] = 0;
    piVar2[2] = 0;
    piVar2[3] = 0;
    piVar2 = piVar2 + 4;
    *piVar2 = 0;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  *piVar1 = (int)param_2;
  if (0 < *param_2) {
    iVar4 = 0;
    do {
      iVar3 = iVar4 + *piVar1;
      FUN_82ef2180(piVar1 + ((((int)*(char *)(iVar3 + 8) >> 2 ^ (int)*(char *)(iVar3 + 6)) >> 1 ^
                             (int)*(char *)(iVar3 + 9) << 4) & 0xffU ^
                             (uint)(*(byte *)(iVar3 + 5) ^ *(byte *)(iVar3 + 4)) ^
                            (*(byte *)(iVar3 + 7) & 0x3f) << 2) * 4 + 1,iVar3 + 4,lVar5);
      lVar5 = lVar5 + 1;
      iVar4 = iVar4 + 0x20;
    } while ((int)lVar5 < *(int *)*piVar1);
  }
  return piVar1;
}

