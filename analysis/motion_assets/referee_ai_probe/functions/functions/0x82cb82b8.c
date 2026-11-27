// rea decompile_all
// name: FUN_82cb82b8
// address: 0x82cb82b8
// body: available
// range: 0x82cb82b8-0x82cb839f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82cb82b8(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  int local_40 [16];
  
  iVar3 = FUN_82efc900();
  iVar2 = *(int *)(iVar3 + 0x7668);
  if (iVar2 != 0) {
    uVar6 = 0;
    local_40[1] = 1;
    local_40[0] = 0;
    piVar7 = local_40;
    do {
      iVar5 = *(int *)((*piVar7 + 0x1d46) * 4 + iVar3);
      if ((((iVar5 != 0) && (iVar4 = func_0x82d68000(iVar5), iVar4 != 0)) &&
          (iVar5 = func_0x822c2840(iVar5), iVar5 != 0)) &&
         (((sVar1 = *(short *)(iVar5 + 2), sVar1 == 6 || (sVar1 == 7)) ||
          ((((sVar1 != 8 && ((sVar1 != 9 && (sVar1 != 5)))) && (sVar1 != 0xe)) &&
           ((sVar1 != 0xf && (*(int *)(DAT_83574a08 + 0x2e8) == 0)))))))) {
        return 0;
      }
      uVar6 = uVar6 + 1;
      piVar7 = piVar7 + 1;
    } while (uVar6 < 2);
  }
  return iVar2;
}

