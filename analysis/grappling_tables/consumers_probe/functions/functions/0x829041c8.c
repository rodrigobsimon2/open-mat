// rea decompile_all
// name: FUN_829041c8
// address: 0x829041c8
// body: available
// range: 0x829041c8-0x829044cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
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
  iVar7 = DAT_8344a8ac;
  if ((DAT_83574928 == 8) || (iVar6 = DAT_83574a08, DAT_83574928 == 9)) {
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
  uVar2 = *(undefined4 *)(DAT_8344a8ac + 0x5dc);
  func_0x82b29b88(DAT_8344a8ac,1);
  func_0x82b29c10(iVar7,0x5e77116f);
  if (param_6[7] == 0) {
    iVar6 = FUN_82908aa8(param_6[5]);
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
  iVar7 = FUN_82908050(param_2,*param_6);
  lVar4 = param_5 * 0x1a0 + lVar4;
  if (iVar7 == 0) {
    uVar9 = func_0x82ef1dd0(DAT_8357776c,uVar1,param_8,0);
  }
  else {
    uVar9 = FUN_82908128(param_2,uVar1,param_8,*param_6,1,0);
  }
  func_0x827a0a78(lVar4 + 0x3542c,0x80,uVar9);
  *(undefined4 *)((int)lVar4 + 0x355ac) = *param_6;
  iVar7 = (int)param_3;
  if (bVar3) {
    if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
       ((iVar7 < 0 || (*(int *)(DAT_8357498c + 4) <= iVar7)))) {
      lVar8 = 0;
    }
    else {
      lVar8 = (param_3 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
    }
    FUN_82909220(param_2,param_7[5],uVar10,lVar8,param_4,lVar4 + 0x3552c,0x40,*piVar5);
  }
  else {
    if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) || (iVar7 < 0)) ||
       (*(int *)(DAT_8357498c + 4) <= iVar7)) {
      lVar8 = 0;
    }
    else {
      lVar8 = (param_3 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
    }
    FUN_82909220(param_2,param_6[5],uVar10,lVar8,param_4,lVar4 + 0x3552c,0x40,*piVar5);
  }
  return;
}

