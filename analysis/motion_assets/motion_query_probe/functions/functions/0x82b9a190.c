// rea decompile_all
// name: FUN_82b9a190
// address: 0x82b9a190
// body: available
// range: 0x82b9a190-0x82b9a2ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b9a190(undefined8 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  int aiStack_60 [4];
  undefined4 uStack_50;
  undefined4 uStack_4c;
  
  iVar2 = FUN_82efc904();
  iVar1 = iRam8344ac50;
  if (((iRam8344ac50 != 0) && (param_2 == 2)) && ((*(uint *)(iVar2 + 0x3ce0) & 0xd) != 0)) {
    aiStack_60[1] = *(undefined4 *)(iVar2 + 0x3d84);
    uStack_4c = *(undefined4 *)(iVar2 + 0x3d74);
    aiStack_60[0] = 0xc;
    aiStack_60[2] = 0xd;
    uStack_50 = 1;
    aiStack_60[3] = aiStack_60[1];
    func_0x82d67938();
    dVar7 = (double)func_0x827a47f8();
    iVar5 = 0;
    piVar6 = aiStack_60;
    dVar9 = (double)(fRam8333b5f4 * 0.017453292);
    do {
      iVar4 = (*piVar6 + 0x164) * 4;
      iVar3 = func_0x82c00698(iVar1,iVar2,*(undefined4 *)(iVar4 + iVar2));
      if (iVar3 != -1) {
        dVar8 = (double)func_0x827a47f8((double)*(float *)(iVar3 * 0x30 + *(int *)(iVar1 + 0x3c)));
        dVar8 = (double)func_0x827a47f8((double)(float)(dVar7 - dVar8));
        if (ABS(dVar8) < dVar9) {
          return 0;
        }
      }
      iVar4 = func_0x82c005c0(iVar1,iVar2,*(undefined4 *)(iVar4 + iVar2));
      dVar8 = (double)func_0x827a47f8((double)*(float *)(iVar4 * 0x30 + *(int *)(iVar1 + 0x38)));
      dVar8 = (double)func_0x827a47f8((double)(float)(dVar7 - dVar8));
      if (ABS(dVar8) < dVar9) {
        return 0;
      }
      iVar5 = iVar5 + 1;
      piVar6 = piVar6 + 2;
    } while (iVar5 < 3);
  }
  return 1;
}

