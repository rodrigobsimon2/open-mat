// rea decompile_all
// name: FUN_82235d18
// address: 0x82235d18
// body: available
// range: 0x82235d18-0x82235dff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 64136ff72ce9294df2be8afc4cc10471cf1f12608496eff414810ef7cd3942e1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_cycle_probe/seeds.tsv (sha256 ef5a8c196360b9f4a93b88771c3b186280d9595a24fdad0ea4c2938a3999e9d1: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82235d18(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int *piVar6;
  undefined4 *puVar7;
  int iVar8;
  int iVar9;
  undefined4 *puVar10;
  
  piVar6 = (int *)FUN_82efc904();
  iVar1 = *piVar6;
  if (iVar1 != 0) {
    iVar9 = 1;
    puVar10 = *(undefined4 **)(iVar1 + 8);
    iVar8 = iVar9;
    puVar7 = puVar10;
    if (1 < *(int *)(iVar1 + 4)) {
      do {
        for (; (0 < iVar9 && (*(ushort *)((int)puVar10 + 0x12) < *(ushort *)((int)puVar10 + 2)));
            puVar10 = puVar10 + -4) {
          uVar2 = puVar10[4];
          iVar9 = iVar9 + -1;
          uVar3 = puVar10[1];
          uVar4 = puVar10[2];
          uVar5 = puVar10[3];
          puVar10[4] = *puVar10;
          puVar10[3] = puVar10[7];
          *puVar10 = uVar2;
          puVar10[1] = puVar10[5];
          puVar10[2] = puVar10[6];
          puVar10[5] = uVar3;
          puVar10[6] = uVar4;
          puVar10[7] = uVar5;
        }
        iVar9 = iVar8 + 1;
        puVar10 = puVar7 + 4;
        iVar8 = iVar9;
        puVar7 = puVar10;
      } while (iVar9 < *(int *)(*piVar6 + 4));
    }
  }
  return;
}

