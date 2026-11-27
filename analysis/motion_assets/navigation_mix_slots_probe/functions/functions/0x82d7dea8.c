// rea decompile_all
// name: FUN_82d7dea8
// address: 0x82d7dea8
// body: available
// range: 0x82d7dea8-0x82d7e083 inclusive
// range: 0x82d7e0b4-0x82d7e23b inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d7dea8(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  longlong lVar2;
  char cVar6;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  int iVar8;
  undefined8 uVar7;
  ulonglong uVar9;
  longlong lVar10;
  ulonglong uVar11;
  int *piVar12;
  longlong lVar13;
  longlong lVar14;
  undefined4 uVar15;
  double dVar16;
  double dVar17;
  
  lVar2 = FUN_82efc8fc();
  iVar1 = (int)lVar2;
  if (*(int *)(iVar1 + 0xbc4) == 0) {
    return;
  }
  iVar8 = (int)param_2;
  if (iVar8 < 0) {
    return;
  }
  if (4 < iVar8) {
    return;
  }
  uVar11 = 0;
  if (((ulonglong)*(uint *)(iVar1 + 0x6ee4) != 0) &&
     (uVar9 = param_2 * 0xb0 + (ulonglong)*(uint *)(iVar1 + 0x6ee4) + 0xd30, *(int *)uVar9 != 0)) {
    uVar11 = uVar9;
  }
  lVar13 = 0;
  lVar14 = lVar2 + 0x6eec;
  lVar10 = lVar2 + 0x56b4;
  do {
    if (((((iVar8 == 0) || (iVar8 == 1)) &&
         ((iVar3 = *(int *)((0x1d5 - (uint)(param_2 == 0)) * 0xc + *(uint *)lVar14), iVar3 == 1 ||
          (iVar3 == 4)))) ||
        ((cVar6 = func_0x82904660(lVar10), cVar6 != '\0' &&
         (iVar3 = func_0x82b9ed88(lVar2,lVar13,0,1), iVar3 != 0)))) &&
       (uVar9 = param_2 * 0xb0 + (ulonglong)*(uint *)lVar14 + 0xd30, *(int *)uVar9 != 0)) {
      uVar11 = uVar9;
    }
    lVar13 = lVar13 + 1;
    lVar14 = lVar14 + 4;
    lVar10 = lVar10 + 0x50;
  } while ((int)lVar13 < 0x10);
  if (((uVar11 & 0xffffffff) == 0) || (piVar12 = (int *)uVar11, *piVar12 != 1)) {
    iVar3 = func_0x82e177f8(*(undefined4 *)(iVar1 + 0xbc4),param_2);
    if (iVar3 == 0) {
      return;
    }
    func_0x82d4f478(lVar2,param_2,0,0,0);
    iVar1 = iVar8 * 0x28 + iVar1;
    *(undefined4 *)(iVar1 + 0x6764) = 0;
    *(undefined4 *)(iVar1 + 0x6784) = 0;
    *(undefined4 *)(iVar1 + 0x6768) = 0xbf800000;
    *(undefined4 *)(iVar1 + 0x6788) = 0;
    *(undefined4 *)(iVar1 + 0x676c) = 0;
    *(undefined4 *)(iVar1 + 0x6770) = 0;
    *(undefined4 *)(iVar1 + 0x6774) = 0;
    *(undefined4 *)(iVar1 + 0x6778) = 0xbf800000;
    *(undefined4 *)(iVar1 + 0x677c) = 0;
    *(undefined4 *)(iVar1 + 0x6780) = 0;
    return;
  }
  iVar3 = piVar12[1];
  if ((iVar3 < 0) || (9 < iVar3)) {
    uVar15 = 0;
  }
  else {
    uVar15 = *(undefined4 *)((iVar3 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar3 = func_0x82e177f8(*(undefined4 *)(iVar1 + 0xbc4),param_2);
  if ((iVar3 != 0) &&
     (iVar3 = func_0x82e16f48(*(undefined4 *)(iVar1 + 0xbc4),param_2,piVar12[5],piVar12[6],uVar15,
                              piVar12[4]), iVar3 != 0)) goto LAB_82d7e15c;
  if ((*(int *)(iVar1 + 0xbc4) != 0) &&
     (puVar4 = (undefined4 *)func_0x82e18120(*(int *)(iVar1 + 0xbc4),0,piVar12[6],uVar15),
     puVar4 != (undefined4 *)0x0)) {
    switch(*puVar4) {
    case 0xf:
    case 0x11:
    case 0x13:
    case 0x15:
    case 0x19:
      uVar7 = 1;
      break;
    case 0x10:
    case 0x12:
    case 0x14:
    case 0x16:
    case 0x1a:
      uVar7 = 0;
      break;
    default:
      goto switchD_82d7e080_caseD_17;
    }
    uVar5 = func_0x82d77d00(lVar2,uVar7,uVar15);
    if ((uint)LZCOUNT(uVar5) >> 5 == 0) goto LAB_82d7e15c;
  }
switchD_82d7e080_caseD_17:
  func_0x82d4f478(lVar2,param_2,1,uVar11 + 0x10,uVar15);
  lVar2 = (param_2 + (param_2 & 0x3fffffff) * 4 & 0x1fffffff) * 8 + lVar2;
  iVar3 = (int)lVar2;
  *(undefined4 *)(iVar3 + 0x6764) = 0;
  *(undefined4 *)(iVar3 + 0x6784) = 0;
  *(undefined4 *)(iVar3 + 0x6768) = 0xbf800000;
  *(undefined4 *)(iVar3 + 0x6788) = 0;
  *(undefined4 *)(iVar3 + 0x676c) = 0;
  *(undefined4 *)(iVar3 + 0x6770) = 0;
  *(undefined4 *)(iVar3 + 0x6774) = 0;
  *(undefined4 *)(iVar3 + 0x6778) = 0xbf800000;
  *(undefined4 *)(iVar3 + 0x677c) = 0;
  *(undefined4 *)(iVar3 + 0x6780) = 0;
  *(int *)(iVar3 + 0x6778) = piVar12[0x28];
  *(int *)(iVar3 + 0x677c) = piVar12[0x29];
  *(int *)(iVar3 + 0x6780) = piVar12[0x2a];
  func_0x82d76600(lVar2 + 0x6764);
LAB_82d7e15c:
  iVar3 = func_0x82e177f8(*(undefined4 *)(iVar1 + 0xbc4),param_2);
  if (iVar3 != 0) {
    iVar8 = iVar8 * 0x28 + iVar1;
    dVar17 = (double)((*(float *)(iVar8 + 0x6780) - *(float *)(iVar8 + 0x677c)) *
                      *(float *)(iVar8 + 0x6774) + *(float *)(iVar8 + 0x677c));
    dVar16 = (double)func_0x82e16fb8(*(undefined4 *)(iVar1 + 0xbc4),param_2);
    func_0x82e17850((double)(float)(dVar16 * dVar17),*(undefined4 *)(iVar1 + 0xbc4),param_2);
  }
  return;
}

