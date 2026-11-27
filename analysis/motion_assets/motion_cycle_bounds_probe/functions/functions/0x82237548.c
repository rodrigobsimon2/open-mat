// rea decompile_all
// name: FUN_82237548
// address: 0x82237548
// body: available
// range: 0x82237548-0x8223764b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7c39c59cc794f8a0d41ad210fe056ea3a064b8cf1cdb375098497684eec376ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_cycle_bounds_probe/seeds.tsv (sha256 c0c5c5315d6792b136f45e59a901260155861b33287eae03c7f507f747428688: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82237548(int param_1,ushort *param_2)

{
  ushort uVar1;
  undefined1 *puVar2;
  undefined2 *puVar3;
  undefined1 *puVar4;
  undefined2 *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  func_0x82236440();
  uVar1 = *param_2;
  iVar6 = 0;
  *(uint *)(param_1 + 0x2e0) = (uint)uVar1;
  *(uint *)(param_1 + 0x2dc) = (uint)param_2[1];
  *(undefined4 *)(param_1 + 0x2c4) = *(undefined4 *)(param_2 + 4);
  *(undefined4 *)(param_1 + 0x2c8) = *(undefined4 *)(param_2 + 6);
  *(undefined4 *)(param_1 + 0x2d0) = *(undefined4 *)(param_2 + 8);
  if (uVar1 != 0) {
    iVar7 = 0;
    iVar8 = 0;
    do {
      puVar4 = (undefined1 *)(iVar8 + param_1);
      puVar3 = (undefined2 *)(param_1 + 500 + iVar7);
      puVar2 = (undefined1 *)(iVar8 + *(int *)(param_2 + 0xc));
      iVar6 = iVar6 + 1;
      iVar8 = iVar8 + 2;
      *puVar4 = *puVar2;
      puVar4[1] = puVar2[1];
      puVar5 = (undefined2 *)(iVar7 + *(int *)(param_2 + 0xe));
      iVar7 = iVar7 + 4;
      *puVar3 = *puVar5;
      puVar3[1] = puVar5[1];
    } while (iVar6 < *(int *)(param_1 + 0x2e0));
  }
  *(undefined4 *)(param_1 + 700) = *(undefined4 *)(param_2 + 0x10);
  *(undefined4 *)(param_1 + 0x2c0) = *(undefined4 *)(param_2 + 0x12);
  *(undefined4 *)(param_1 + 0x2cc) = *(undefined4 *)(param_2 + 0x14);
  *(undefined4 *)(param_1 + 0x2d8) = *(undefined4 *)(param_2 + 2);
  *(undefined4 *)(param_1 + 0x2e8) = *(undefined4 *)(param_2 + 10);
  *(undefined4 *)(param_1 + 0x2d4) = 1;
  *(undefined4 *)(param_1 + 0x2f8) = 0;
  return;
}

