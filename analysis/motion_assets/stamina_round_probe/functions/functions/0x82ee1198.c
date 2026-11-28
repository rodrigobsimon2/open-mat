// rea decompile_all
// name: FUN_82ee1198
// address: 0x82ee1198
// body: available
// range: 0x82ee1198-0x82ee13f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ee11d0 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ee13f0 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ee1198(undefined8 param_1,int param_2,int param_3,undefined8 param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  undefined2 uVar7;
  int iVar6;
  undefined8 uVar8;
  longlong lVar9;
  uint uVar10;
  longlong lVar11;
  longlong lVar12;
  undefined8 uVar13;
  
  iVar5 = FUN_82efc8f0();
  if (iRam8333a338 != 0) {
    FUN_82efc940(0);
    return;
  }
  if (iVar5 == 2) {
    lVar9 = 0xda;
    lVar12 = 0xdd;
    lVar11 = 0xde;
    uVar13 = 0x65;
  }
  else {
    lVar9 = 0xd8;
    lVar12 = 0xdb;
    lVar11 = 0xdc;
    uVar13 = 100;
  }
  uVar8 = 0;
  uVar10 = param_3 - param_2;
  uVar7 = func_0x82c5d490(param_4);
  iVar6 = func_0x82eddc18(uRam83576fd8,0xf,uVar13,uVar7,0,param_4,0);
  fVar3 = 0.0;
  if (iVar6 == -1) {
LAB_82ee133c:
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar5 = *(int *)(DAT_83576fd0[1] + (int)(lVar9 << 2));
    }
    else {
      iVar5 = *(int *)((int)(lVar9 << 2) + *DAT_83576fd0);
    }
    if (iVar5 == -1) goto LAB_82ee13e8;
    if (param_3 != 0) {
      fVar3 = (float)(longlong)(int)((uVar10 ^ (int)uVar10 >> 0x1f) - ((int)uVar10 >> 0x1f)) /
              (float)(longlong)param_3;
    }
    if (fVar3 < (float)(longlong)iVar5 * 0.01) goto LAB_82ee13e8;
  }
  else {
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      fVar1 = *(float *)(DAT_83576fd0[1] + (int)(lVar12 << 2));
    }
    else {
      fVar1 = *(float *)((int)(lVar12 << 2) + *DAT_83576fd0);
    }
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      fVar2 = *(float *)(DAT_83576fd0[1] + (int)(lVar11 << 2));
    }
    else {
      fVar2 = *(float *)((int)(lVar11 << 2) + *DAT_83576fd0);
    }
    iVar5 = *(int *)((iVar5 + 0x3c9) * 4 + (int)param_4);
    fVar4 = fVar3;
    if (iVar5 != 0) {
      fVar4 = (((float)(longlong)param_2 / (float)(longlong)iVar5) * fVar2 + fVar1) *
              (float)(longlong)iVar6;
    }
    if ((float)(longlong)(int)uVar10 < fVar4) goto LAB_82ee133c;
  }
  uVar8 = 1;
LAB_82ee13e8:
  FUN_82efc940(uVar8);
  return;
}

