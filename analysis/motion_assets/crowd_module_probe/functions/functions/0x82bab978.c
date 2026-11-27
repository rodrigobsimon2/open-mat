// rea decompile_all
// name: FUN_82bab978
// address: 0x82bab978
// body: available
// range: 0x82bab978-0x82babae3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bab978(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  short *psVar5;
  uint uVar6;
  undefined4 *puVar7;
  longlong lVar8;
  int *piVar9;
  short local_30 [2];
  undefined4 uStack_2c;
  int local_28 [10];
  
  piVar2 = (int *)FUN_82efc90c();
  lVar8 = 0;
  do {
    (**(code **)(*piVar2 + 0x3c))(piVar2,lVar8);
    lVar8 = lVar8 + 1;
  } while ((int)lVar8 < 10);
  local_30[0] = 0x23;
  uVar6 = 0;
  local_30[1] = 0x2a;
  piVar9 = local_28;
  local_28[0] = piVar2[0x5f];
  local_28[1] = piVar2[0x60];
  while (iVar3 = *piVar9, iVar3 != 0) {
    iVar1 = *(int *)(iVar3 + 0x66c) / 100;
    if (iVar1 != 0x40) {
      if (((((((iVar1 < 0x4b0) || (0x4d7 < iVar1)) && ((iVar1 < 0x56e || (0x56f < iVar1)))) &&
            ((iVar1 < 700 || (0x3a1 < iVar1)))) && ((iVar1 < 0x2d7 || (0x38d < iVar1)))) &&
          (((iVar1 < 0x3de || (0x3df < iVar1)) && ((iVar1 < 0x5d8 || (0x5d9 < iVar1)))))) ||
         (((*(int *)(iVar3 + 0x68c) == 0 || (iVar3 = func_0x82bcdec8(), iVar3 == 0)) ||
          (*(int *)(iVar3 + 0xe8) == 0)))) break;
      uVar4 = 0;
      psVar5 = local_30;
      while (*psVar5 != *(short *)(*(int *)(iVar3 + 0xe8) + 0x2c)) {
        uVar4 = uVar4 + 1;
        psVar5 = psVar5 + 1;
        if (1 < uVar4) goto LAB_82babab8;
      }
    }
    uVar6 = uVar6 + 1;
    piVar9 = piVar9 + 1;
    if (1 < uVar6) break;
  }
LAB_82babab8:
  if (uVar6 == 2) {
    lVar8 = 2;
    puVar7 = &uStack_2c;
    do {
      puVar7 = puVar7 + 1;
      func_0x82b565a0(*puVar7);
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
  }
  return;
}

