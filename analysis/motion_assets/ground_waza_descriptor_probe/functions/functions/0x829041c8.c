// rea decompile_all
// name: FUN_829041c8
// address: 0x829041c8
// body: available
// range: 0x829041c8-0x829044cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dacfc6ee1495cbdaf89b904a2f3825f5a7299de0a46c8823bf648ee992a7d757
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x8290445c to 0x82efc92c FUN_82efc92c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x829044cc to 0x82efc92c FUN_82efc92c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_waza_descriptor_probe/seeds.tsv (sha256 4944f4d562097e3e8b0d235d22cba55ac9c84dd473f4688d36f2c33b942c5a0f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829041c8(undefined8 param_1,longlong param_2,ulonglong param_3,undefined8 param_4,
                 longlong param_5,undefined4 *param_6,int *param_7,undefined8 param_8)

{
  undefined4 uVar1;
  undefined4 uVar2;
  bool bVar3;
  longlong lVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  longlong lVar8;
  undefined8 uVar9;
  undefined4 uVar10;
  
  lVar4 = FUN_82efc8dc();
  iVar7 = iRam8344a8ac;
  if ((iRam83574928 == 8) || (iVar6 = DAT_83574a08, iRam83574928 == 9)) {
    iVar6 = 0;
  }
  if (((int)param_2 < 0) || (9 < (int)param_2)) {
    uVar10 = 0;
  }
  else {
    uVar10 = *(undefined4 *)((int)((param_2 + 0x5fU & 0xffffffff) << 2) + iVar6);
  }
  piVar5 = (int *)lVar4;
  bVar3 = false;
  uVar1 = param_6[4];
  if ((*piVar5 == 2) && (*param_7 != -1)) {
    bVar3 = true;
  }
  uVar2 = *(undefined4 *)(iRam8344a8ac + 0x5dc);
  func_0x82b29b88(iRam8344a8ac,1);
  func_0x82b29c10(iVar7,0x5e77116f);
  if (param_6[7] == 0) {
    iVar6 = func_0x82908aa8(param_6[5]);
    if (iVar6 == 0) {
      uVar9 = func_0x82b29cb0(iVar7,0x4edd0daf,0);
      func_0x82b29d10(iVar7,0x139,uVar9);
      uVar9 = 0x4edd0dae;
    }
    else {
      uVar9 = func_0x82b29cb0(iVar7,0x4edd0dae,0);
      func_0x82b29d10(iVar7,0x139,uVar9);
      uVar9 = 0x4edd0daf;
    }
    uVar9 = func_0x82b29cb0(iVar7,uVar9,0);
  }
  else {
    uVar9 = 0xffffffff82004128;
    func_0x82b29d10(iVar7,0x139,0xffffffff82004128);
  }
  func_0x82b29d10(iVar7,0x13a,uVar9);
  func_0x82b29b88(iVar7,uVar2);
  iVar7 = func_0x82908050(param_2,*param_6);
  lVar4 = param_5 * 0x1a0 + lVar4;
  if (iVar7 == 0) {
    uVar9 = func_0x82ef1dd0(uRam8357776c,uVar1,param_8,0);
  }
  else {
    uVar9 = func_0x82908128(param_2,uVar1,param_8,*param_6,1,0);
  }
  func_0x827a0a78(lVar4 + 0x3542c,0x80,uVar9);
  *(undefined4 *)((int)lVar4 + 0x355ac) = *param_6;
  iVar7 = (int)param_3;
  if (!bVar3) {
    if (((*(int *)(iRam8357498c + 8) == 0) || (*(int *)(iRam8357498c + 4) == 0)) ||
       ((iVar7 < 0 || (*(int *)(iRam8357498c + 4) <= iVar7)))) {
      lVar8 = 0;
    }
    else {
      lVar8 = (param_3 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(iRam8357498c + 8);
    }
    func_0x82909220(param_2,param_6[5],uVar10,lVar8,param_4,lVar4 + 0x3552c,0x40,*piVar5);
    FUN_82efc92c();
    return;
  }
  if ((((*(int *)(iRam8357498c + 8) == 0) || (*(int *)(iRam8357498c + 4) == 0)) || (iVar7 < 0)) ||
     (*(int *)(iRam8357498c + 4) <= iVar7)) {
    lVar8 = 0;
  }
  else {
    lVar8 = (param_3 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(iRam8357498c + 8);
  }
  func_0x82909220(param_2,param_7[5],uVar10,lVar8,param_4,lVar4 + 0x3552c,0x40,*piVar5);
  FUN_82efc92c();
  return;
}

