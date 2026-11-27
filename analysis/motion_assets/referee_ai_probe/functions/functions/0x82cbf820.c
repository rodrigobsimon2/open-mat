// rea decompile_all
// name: FUN_82cbf820
// address: 0x82cbf820
// body: available
// range: 0x82cbf820-0x82cbfc63 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cbf820(void)

{
  bool bVar1;
  undefined4 uVar2;
  uint uVar3;
  int *piVar4;
  float fVar5;
  bool bVar6;
  int iVar8;
  int iVar9;
  longlong lVar7;
  int *piVar10;
  longlong lVar11;
  int iVar12;
  undefined8 *puVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  
  iVar8 = FUN_82efc8f4();
  bVar1 = false;
  if (*(int *)(iVar8 + 0x76e4) == 1) {
    return 0;
  }
  if (*(int *)(iVar8 + 0x7648) < (int)DAT_833c80c0) {
    *(int *)(iVar8 + 0x7648) = *(int *)(iVar8 + 0x7648) + 1;
  }
  uVar3 = *(uint *)(iVar8 + 0x76c8);
  lVar7 = -(ulonglong)uVar3;
  lVar11 = lVar7 + 1;
  if (((int)uVar3 < 0) || (9 < (int)uVar3)) {
    iVar9 = 0;
  }
  else {
    iVar9 = *(int *)((int)(((ulonglong)uVar3 + 0x5f & 0xffffffff) << 2) + DAT_83574a08);
  }
  iVar12 = (int)lVar11;
  if ((iVar12 < 0) || (9 < iVar12)) {
    piVar10 = (int *)0x0;
  }
  else {
    piVar10 = *(int **)((int)((lVar7 + 0x60U & 0xffffffff) << 2) + DAT_83574a08);
  }
  bVar6 = false;
  if ((((*(int *)(iVar8 + 0x764c) != 1) && (iVar9 != 0)) && (*(int *)(iVar9 + 0x6c38) != 0)) &&
     (((iVar9 = func_0x822c2840(), bVar6 = false, iVar9 != 0 &&
       ((*(short *)(iVar9 + 2) == 8 || (*(short *)(iVar9 + 2) == 9)))) &&
      (bVar6 = true, *(short *)(iVar9 + 10) == 600)))) {
    lVar7 = FUN_82cb64d0(iVar8,*(int *)(*(int *)(iVar8 + 0x7518) + 0x6c60) == -1,iVar8 + 0x76f0,
                         iVar8 + 0x7708);
    *(int *)(iVar8 + 0x770c) = (int)lVar7;
    *(undefined4 *)(iVar8 + 0x7644) = 0;
    *(undefined4 *)(iVar8 + 0x7648) = 0;
    *(uint *)(iVar8 + 0x76e0) = (-(uint)(lVar7 != 0) & 7) + 8;
    return 0;
  }
  iVar9 = (((int)*(uint *)(iVar8 + 0x7648) >> 0x1f) - ((int)DAT_833c80c0 >> 0x1f)) +
          (uint)(DAT_833c80c0 <= *(uint *)(iVar8 + 0x7648));
  if ((piVar10[0x3bf] != 0) || (piVar10[0x3c0] != 0)) {
    if (*(int *)(piVar10[0x1bb9] + 0x4f0) != 0) {
      *(undefined4 *)(iVar8 + 0x76c0) = 1;
    }
    iVar9 = *(int *)(iVar8 + 0x76c0);
  }
  dVar18 = -100.0;
  if (iVar9 != 0) {
    puVar13 = (undefined8 *)(iVar8 + 0x76f0);
    iVar9 = FUN_82cb6588(iVar8,lVar11,puVar13,iVar8 + 0x7708);
    bVar1 = iVar9 != 0;
    if (bVar1) {
      FUN_82cbe4d8(iVar8,*puVar13,*(undefined8 *)(iVar8 + 0x76f8));
      *(undefined4 *)(iVar8 + 0x7730) = 1;
      iVar9 = (**(code **)(*piVar10 + 8))(piVar10,piVar10[0x16b]);
      *(undefined8 *)(iVar8 + 0x7740) = *(undefined8 *)(iVar9 + 0x30);
      *(undefined8 *)(iVar8 + 0x7748) = *(undefined8 *)(iVar9 + 0x38);
    }
    local_80 = *(undefined8 *)(iVar8 + 0x50);
    local_70 = *(undefined8 *)(piVar10 + 0x14);
    local_78 = *(undefined8 *)(iVar8 + 0x58);
    local_68 = *(undefined8 *)(piVar10 + 0x16);
    dVar15 = (double)func_0x8279e090(&local_80,puVar13,iVar8 + 0x50);
    dVar14 = (double)DAT_8333ab98;
    dVar16 = (double)func_0x8279e090(&local_80,&local_70);
    dVar17 = (double)func_0x8279e090(&local_70,puVar13);
    if (((0 < *(int *)(iVar8 + 0x7644)) || (dVar16 < dVar17 || dVar15 < dVar14)) || (!bVar1)) {
      *(undefined4 *)(iVar8 + 0x7524) = *(undefined4 *)(iVar8 + 0x7520);
      bVar1 = false;
      *(float *)(iVar8 + 0x7520) = (float)dVar18;
      fVar5 = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar8 + 0x765c);
      *(float *)(iVar8 + 0x765c) = fVar5;
      if (*(float *)(iVar8 + 0x77b8) < fVar5) {
        iVar9 = *(int *)(iVar8 + 0x7644) + 1;
        *(int *)(iVar8 + 0x7644) = iVar9;
        if ((int)(DAT_833c80d4 * 1.3) <= iVar9) {
          uVar3 = *(uint *)(iVar8 + 0x7640);
          *(undefined4 *)(iVar8 + 0x7640) = 1;
          lVar7 = (ulonglong)uVar3 - 1;
          *(uint *)(iVar8 + 0x76bc) = (int)lVar7 - ((uVar3 - 2) + (uint)(lVar7 == 0));
        }
        if (!bVar6) {
          *(undefined4 *)(iVar8 + 0x74dc) = 9;
          if (*(int *)(iVar8 + 0x76e0) == 0xf) {
            *(undefined4 *)(iVar8 + 0x770c) = 0;
          }
          FUN_82cb9f10(iVar8,1);
        }
      }
    }
  }
  if (*(float *)(iVar8 + 0x765c) < *(float *)(iVar8 + 0x77b8)) {
    piVar4 = *(int **)(*(int *)(iVar8 + 0x7728) + 0x1c);
    (**(code **)(*piVar4 + 0xc))(piVar4);
    iVar9 = piVar4[4];
    if (((-1 < iVar9) && (iVar9 < piVar4[3])) && (iVar9 = iVar9 * 0x40 + piVar4[2], iVar9 != 0)) {
      FUN_82cbe4d8(iVar8,*(undefined8 *)(iVar9 + 0x10),*(undefined8 *)(iVar9 + 0x18));
      *(undefined4 *)(iVar8 + 0x7730) = 1;
      iVar9 = (**(code **)(*piVar10 + 8))(piVar10,piVar10[0x16b]);
      *(undefined8 *)(iVar8 + 0x7740) = *(undefined8 *)(iVar9 + 0x30);
      *(undefined8 *)(iVar8 + 0x7748) = *(undefined8 *)(iVar9 + 0x38);
      dVar18 = (double)FUN_82cb7a50(iVar8);
      uVar2 = *(undefined4 *)(iVar8 + 0x7520);
      *(float *)(iVar8 + 0x7520) = (float)dVar18;
      goto LAB_82cbfc4c;
    }
  }
  if (bVar1) {
    dVar18 = (double)FUN_82cb7a50(iVar8);
    uVar2 = *(undefined4 *)(iVar8 + 0x7520);
    *(float *)(iVar8 + 0x7520) = (float)dVar18;
  }
  else {
    uVar2 = *(undefined4 *)(iVar8 + 0x7520);
    *(float *)(iVar8 + 0x7520) = (float)dVar18;
  }
LAB_82cbfc4c:
  *(undefined4 *)(iVar8 + 0x7524) = uVar2;
  return 0;
}

