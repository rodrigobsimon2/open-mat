// rea decompile_all
// name: FUN_82dd00c8
// address: 0x82dd00c8
// body: available
// range: 0x82dd00c8-0x82dd011b inclusive
// range: 0x82dd0154-0x82dd042b inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dd00c8(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  uint uVar1;
  int *piVar2;
  ulonglong uVar3;
  int iVar5;
  int iVar6;
  ulonglong uVar4;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined8 uVar10;
  longlong lVar11;
  uint uVar12;
  uint *puVar13;
  undefined8 *puVar14;
  uint uVar15;
  longlong lVar16;
  uint uVar17;
  double dVar18;
  undefined8 local_70;
  undefined8 local_68;
  undefined4 local_60;
  
  iVar5 = FUN_82efc8f0();
  iVar6 = func_0x82b9c8a8(param_2,param_3);
  lVar16 = 0;
  switch(*(uint *)(iVar6 + 0x44) >> 0x1b) {
  case 0:
    uVar10 = 0x259;
    break;
  case 1:
    uVar10 = 0x25a;
    break;
  case 2:
    uVar10 = 0x25b;
    break;
  case 3:
    uVar10 = 0x25c;
    break;
  case 4:
    uVar10 = 0x25d;
    break;
  case 5:
    uVar10 = 0x25e;
    break;
  case 6:
    uVar10 = 0x25f;
    break;
  case 7:
    uVar10 = 0x260;
    break;
  case 8:
    uVar10 = 0x261;
    break;
  case 9:
    uVar10 = 0x262;
    break;
  case 10:
    uVar10 = 0x263;
    break;
  case 0xb:
    uVar10 = 0x264;
    break;
  case 0xc:
    uVar10 = 0x265;
    break;
  case 0xd:
    uVar10 = 0x266;
    break;
  default:
    goto switchD_82dd0118_default;
  }
  lVar16 = func_0x82edbf90(DAT_83576fd0,uVar10);
switchD_82dd0118_default:
  iVar6 = func_0x82edbf90(DAT_83576fd0,0x267);
  piVar2 = (int *)param_2;
  uVar1 = (uint)(((float)piVar2[0x3c8] / (float)piVar2[0x3c7]) * (float)(longlong)iVar6);
  local_68 = (ulonglong)(int)uVar1;
  uVar4 = func_0x82edbf90(DAT_83576fd0,0x268);
  iVar7 = func_0x82edbf90(DAT_83576fd0,0x269);
  iVar6 = (int)uVar4;
  uVar15 = iVar7 - iVar6;
  iVar7 = (**(code **)(*piVar2 + 0xbc))(param_2);
  if ((iVar7 < 0) || (9 < iVar7)) {
    iVar7 = 0;
  }
  else {
    iVar7 = *(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar8 = func_0x82c8be48(param_2);
  if (((((uint)LZCOUNT(*(int *)(iVar8 + 0x14c) + -1) >> 5 != 0) && (*(int *)(iVar5 + 0x60) != 0)) &&
      (0.0 <= *(float *)(iVar5 + 0x1c))) &&
     (lVar11 = (ulonglong)*(uint *)(iVar7 + 0x3084) + 1,
     (int)lVar11 != *(uint *)(iVar7 + 0x3084) + (uint)(lVar11 == 0))) {
    iVar8 = *(int *)(iVar7 + 0x6ee4);
    local_60 = *(undefined4 *)(iVar8 + 0x2c);
    iVar9 = *(int *)(iVar8 + 0x24);
    local_68 = CONCAT44(local_68._0_4_,*(undefined4 *)(iVar8 + 0x28));
    uVar4 = 0;
    if (iVar9 != 0) {
      iVar8 = func_0x8223a468(iVar9,0,0xec,1);
      iVar9 = func_0x8223a468(iVar9,0,0xec,2);
      if (iVar8 == 0) {
        uVar17 = 0;
      }
      else {
        uVar17 = (uint)*(ushort *)(iVar8 + 2);
      }
      if (iVar9 == 0) {
        dVar18 = (double)func_0x822427c0(*(undefined4 *)(iVar7 + 0x6ee4));
        uVar12 = (uint)dVar18;
      }
      else {
        uVar12 = (uint)*(ushort *)(iVar9 + 2);
      }
      uVar17 = (uint)((1.0 / (float)(longlong)(int)(uVar12 - uVar17)) *
                      (float)(longlong)(int)*(float *)(iVar5 + 0x1c) * (float)(longlong)(int)uVar15
                     + (float)(longlong)iVar6);
      local_68 = (ulonglong)(int)uVar17;
      uVar4 = (ulonglong)uVar17;
      local_70._4_4_ = uVar15;
    }
  }
  uVar3 = local_68;
  uVar15 = local_70._4_4_;
  local_70 = (ulonglong)local_70._4_4_;
  lVar16 = uVar4 + uVar1 + lVar16;
  local_68 = CONCAT44((int)lVar16,local_68._4_4_);
  puVar13 = (uint *)&local_70;
  if (-1 < lVar16) {
    puVar13 = (uint *)&local_68;
  }
  local_68 = uVar3 & 0xffffffff;
  lVar11 = (ulonglong)*(uint *)(iVar5 + 8) + (ulonglong)*puVar13;
  lVar16 = lVar11 - (ulonglong)*puVar13;
  *(int *)(iVar5 + 8) = (int)lVar11;
  puVar14 = &local_68;
  local_70 = CONCAT44((int)lVar16,uVar15);
  if (-1 < lVar16) {
    puVar14 = &local_70;
  }
  *(undefined4 *)(iVar5 + 0x48) = *(undefined4 *)puVar14;
  return;
}

