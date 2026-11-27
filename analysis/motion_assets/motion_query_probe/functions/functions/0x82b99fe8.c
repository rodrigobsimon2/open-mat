// rea decompile_all
// name: FUN_82b99fe8
// address: 0x82b99fe8
// body: available
// range: 0x82b99fe8-0x82b9a18f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b99fe8(undefined8 param_1,int param_2,int param_3)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  int aiStack_60 [4];
  undefined4 uStack_50;
  undefined4 uStack_4c;
  
  iVar3 = FUN_82efc904();
  iVar2 = iRam8344ac50;
  if ((iRam8344ac50 != 0) &&
     (((param_2 == 3 || (param_2 == 1)) && ((*(uint *)(iVar3 + 0x3ce0) & 0xd) != 0)))) {
    aiStack_60[1] = *(undefined4 *)(iVar3 + 0x3d84);
    uStack_4c = *(undefined4 *)(iVar3 + 0x3d74);
    aiStack_60[0] = 0xc;
    aiStack_60[2] = 0xd;
    uStack_50 = 1;
    aiStack_60[3] = aiStack_60[1];
    if (param_2 == 3) {
      dVar8 = (double)func_0x82d67938(iVar3);
      dVar8 = dVar8 + 1.5707963705062866;
    }
    else {
      dVar8 = (double)func_0x82d67938(iVar3);
      dVar8 = dVar8 - 1.5707963705062866;
    }
    dVar8 = (double)func_0x827a47f8((double)(float)dVar8);
    fVar1 = fRam8333b5ec;
    if (param_3 != 0) {
      fVar1 = fRam8333b5f0;
    }
    dVar10 = (double)(fVar1 * 0.017453292);
    iVar6 = 0;
    piVar7 = aiStack_60;
    do {
      iVar5 = (*piVar7 + 0x164) * 4;
      iVar4 = func_0x82c00698(iVar2,iVar3,*(undefined4 *)(iVar5 + iVar3));
      if (iVar4 != -1) {
        dVar9 = (double)func_0x827a47f8((double)*(float *)(iVar4 * 0x30 + *(int *)(iVar2 + 0x3c)));
        dVar9 = (double)func_0x827a47f8((double)(float)(dVar8 - dVar9));
        if (ABS(dVar9) < dVar10) {
          return 0;
        }
      }
      iVar5 = func_0x82c005c0(iVar2,iVar3,*(undefined4 *)(iVar5 + iVar3));
      dVar9 = (double)func_0x827a47f8((double)*(float *)(iVar5 * 0x30 + *(int *)(iVar2 + 0x38)));
      dVar9 = (double)func_0x827a47f8((double)(float)(dVar8 - dVar9));
      if (ABS(dVar9) < dVar10) {
        return 0;
      }
      iVar6 = iVar6 + 1;
      piVar7 = piVar7 + 2;
    } while (iVar6 < 3);
  }
  return 1;
}

