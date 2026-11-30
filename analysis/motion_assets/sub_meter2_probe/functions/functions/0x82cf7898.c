// rea decompile_all
// name: FUN_82cf7898
// address: 0x82cf7898
// body: available
// range: 0x82cf7898-0x82cf79f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 175a53b2fc4bfe54f477f67159b847f3707254aa823333f5507da532d5dc1e84
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter2_probe/seeds.tsv (sha256 321791dcb4a2dcab2007bad8a87a577d41f50b11468be88d9289d17b5262aa66: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf7898(undefined8 param_1,undefined8 param_2)

{
  byte bVar1;
  float fVar2;
  undefined4 uVar3;
  int iVar6;
  int iVar7;
  undefined2 uVar8;
  undefined8 uVar4;
  longlong lVar5;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  
  FUN_82efc904();
  iVar6 = FUN_82efd1b8();
  iVar7 = func_0x82c8be68(param_2);
  dVar9 = (double)func_0x82cf5d50(iVar7 + 0xa8);
  uVar3 = DAT_83576fd8;
  if (0.0 < dVar9) {
    dVar13 = (double)(float)((double)(float)((double)*(float *)(iVar7 + 0xbc) -
                                            (double)*(float *)(iVar7 + 0xb8)) * dVar9 +
                            (double)*(float *)(iVar7 + 0xb8));
    uVar8 = func_0x82c5d490(param_2);
    uVar4 = func_0x82b9a478(param_2,0);
    dVar9 = (double)func_0x82eddc80(uVar3,4,0x1f,uVar8,uVar4,param_2,0);
    lVar5 = func_0x82b9a478(param_2,0);
    dVar10 = (double)func_0x82eddc80(uVar3,4,0x1f,uVar8,lVar5 + 2,param_2,0);
    dVar11 = (double)func_0x82edbfd8(DAT_83576fd0,0x293);
    dVar12 = (double)func_0x82edbfd8(DAT_83576fd0,0x295);
    bVar1 = *(byte *)((int)param_2 + 0xdc4);
    fVar2 = *(float *)(iVar7 + 0x118) * DAT_8333b7b0;
    *(float *)(iVar6 + 0x68) = (float)((double)*(float *)(iVar6 + 0x68) + dVar13);
    *(float *)(iVar6 + 0x38) =
         (float)((double)(float)(dVar11 + dVar9) * dVar13 + (double)fVar2) +
         *(float *)(iVar6 + 0x38);
    *(float *)(iVar6 + 0x3c) =
         *(float *)(iVar6 + 0x3c) +
         (float)((double)(((float)bVar1 + *(float *)(iVar6 + 0x60)) * (float)(dVar12 + dVar10)) *
                dVar13);
  }
  FUN_82efd204();
  return;
}

