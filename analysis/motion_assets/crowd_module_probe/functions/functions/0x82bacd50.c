// rea decompile_all
// name: FUN_82bacd50
// address: 0x82bacd50
// body: available
// range: 0x82bacd50-0x82bace6f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bacd50(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  undefined8 uVar2;
  int *piVar3;
  short sVar7;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  undefined8 uVar8;
  
  uVar2 = FUN_82efc90c();
  if ((param_2 & 0xffffffff) == 0) {
    return;
  }
  iVar1 = (int)param_2;
  iVar4 = *(int *)(*(int *)(iVar1 + 0x6f14) + 0x294);
  piVar3 = (int *)func_0x8223c4f8(0xffffffff82012250);
  if ((iVar4 == *piVar3) && (*(int *)(iVar1 + 0x5ddc) == 0)) {
    return;
  }
  if (*(int *)(iVar1 + 0x3994) == 0) {
    uVar6 = func_0x82c34d60();
    if (uVar6 < 0x10) goto LAB_82bacdd8;
  }
  else {
    sVar7 = func_0x82c5d490(param_2);
    if ((((sVar7 == 4) || (sVar7 == 0xb)) || (sVar7 == 0xc)) || ((sVar7 == 0xd || (sVar7 == 0xe))))
    {
LAB_82bacdd8:
      uVar8 = 0xfffffffffb813028;
      goto LAB_82bacde0;
    }
  }
  uVar8 = 0x4719ad80;
LAB_82bacde0:
  func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0x65b7d4eb,uVar8);
  if (((DAT_83574a08 != 0) && (DAT_833dfa84 != 0)) &&
     ((iVar4 = func_0x82b48008(), iVar4 != 0 &&
      (puVar5 = (undefined4 *)func_0x82babc28(uVar2), puVar5 != (undefined4 *)0x0)))) {
    puVar5[2] = 0;
    *puVar5 = 4;
    puVar5[1] = 0xe;
    puVar5[3] = 0;
  }
  return;
}

