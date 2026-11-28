// rea decompile_all
// name: FUN_82cea650
// address: 0x82cea650
// body: available
// range: 0x82cea650-0x82cead2b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cea650(undefined8 param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  int *piVar7;
  longlong lVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  
  piVar2 = (int *)FUN_82efc900();
  iVar1 = DAT_8344ac48;
  uVar5 = 0x70;
  uVar10 = 0x6c;
  uVar9 = 0x6f;
  if (param_2 == 0x6e) {
    uVar5 = 0x70;
    uVar10 = 0x6c;
    uVar9 = 0x6f;
LAB_82cea6d8:
    iVar3 = *piVar2;
    lVar8 = 0;
    if ((*(uint *)(iVar3 + 0x3d70) & 0x80000000) != 0) {
      piVar2[7] = 0;
      piVar2[8] = 0;
      piVar2[9] = 0;
      piVar2[6] = -1;
      piVar7 = piVar2 + 9;
      lVar8 = 10;
      do {
        piVar7 = piVar7 + 1;
        *piVar7 = -1;
        lVar8 = lVar8 + -1;
      } while (lVar8 != 0);
      iVar1 = *piVar2;
      *(undefined4 *)(iVar1 + 0x3d10) = uVar5;
      *(undefined4 *)(iVar1 + 0x3d14) = 0;
      return 0;
    }
    if ((*(uint *)(iVar3 + 0x3d70) & 0x10000000) != 0) {
      piVar2[7] = 0;
      piVar2[8] = 0;
      piVar2[9] = 0;
      piVar2[6] = -1;
      piVar7 = piVar2 + 9;
      lVar8 = 10;
      do {
        piVar7 = piVar7 + 1;
        *piVar7 = -1;
        lVar8 = lVar8 + -1;
      } while (lVar8 != 0);
      iVar1 = *piVar2;
      *(undefined4 *)(iVar1 + 0x3d10) = uVar5;
      *(undefined4 *)(iVar1 + 0x3d14) = 0;
      return 0;
    }
    uVar6 = 0;
    do {
      if ((((-1 < (int)lVar8) && ((int)lVar8 < 10)) &&
          (iVar4 = *(int *)((int)((lVar8 + 0x5fU & 0xffffffff) << 2) + iVar3), iVar4 != 0)) &&
         (((((((iVar4 = *(int *)(iVar4 + 0x66c) / 100, 0 < iVar4 && (iVar4 < 499)) ||
              ((0x4af < iVar4 && (iVar4 < 0x4d8)))) || ((0x56d < iVar4 && (iVar4 < 0x570)))) ||
            ((699 < iVar4 && (iVar4 < 0x3a2)))) ||
           ((((0x2d6 < iVar4 && (iVar4 < 0x38e)) || ((0x3dd < iVar4 && (iVar4 < 0x3e0)))) ||
            ((0x5d7 < iVar4 && (iVar4 < 0x5da)))))) ||
          (((0x513 < iVar4 && (iVar4 < 0x564)) || ((0x5db < iVar4 && (iVar4 < 2000)))))))) {
        uVar6 = uVar6 + 1;
      }
      if ((((-1 < lVar8 + 1) && ((int)(lVar8 + 1) < 10)) &&
          (iVar4 = *(int *)((int)((lVar8 + 0x60U & 0xffffffff) << 2) + iVar3), iVar4 != 0)) &&
         ((((((iVar4 = *(int *)(iVar4 + 0x66c) / 100, 0 < iVar4 && (iVar4 < 499)) ||
             ((0x4af < iVar4 && (iVar4 < 0x4d8)))) ||
            ((((0x56d < iVar4 && (iVar4 < 0x570)) || ((699 < iVar4 && (iVar4 < 0x3a2)))) ||
             ((((0x2d6 < iVar4 && (iVar4 < 0x38e)) || ((0x3dd < iVar4 && (iVar4 < 0x3e0)))) ||
              ((0x5d7 < iVar4 && (iVar4 < 0x5da)))))))) || ((0x513 < iVar4 && (iVar4 < 0x564)))) ||
          ((0x5db < iVar4 && (iVar4 < 2000)))))) {
        uVar6 = uVar6 + 1;
      }
      if ((((-1 < lVar8 + 2) && ((int)(lVar8 + 2) < 10)) &&
          (iVar4 = *(int *)((int)((lVar8 + 0x61U & 0xffffffff) << 2) + iVar3), iVar4 != 0)) &&
         ((((((iVar4 = *(int *)(iVar4 + 0x66c) / 100, 0 < iVar4 && (iVar4 < 499)) ||
             ((0x4af < iVar4 && (iVar4 < 0x4d8)))) ||
            (((0x56d < iVar4 && (iVar4 < 0x570)) || ((699 < iVar4 && (iVar4 < 0x3a2)))))) ||
           (((((0x2d6 < iVar4 && (iVar4 < 0x38e)) || ((0x3dd < iVar4 && (iVar4 < 0x3e0)))) ||
             ((0x5d7 < iVar4 && (iVar4 < 0x5da)))) || ((0x513 < iVar4 && (iVar4 < 0x564)))))) ||
          ((0x5db < iVar4 && (iVar4 < 2000)))))) {
        uVar6 = uVar6 + 1;
      }
      if ((((-1 < lVar8 + 3) && ((int)(lVar8 + 3) < 10)) &&
          (iVar4 = *(int *)((int)((lVar8 + 0x62U & 0xffffffff) << 2) + iVar3), iVar4 != 0)) &&
         (((((((iVar4 = *(int *)(iVar4 + 0x66c) / 100, 0 < iVar4 && (iVar4 < 499)) ||
              ((0x4af < iVar4 && (iVar4 < 0x4d8)))) || ((0x56d < iVar4 && (iVar4 < 0x570)))) ||
            ((699 < iVar4 && (iVar4 < 0x3a2)))) ||
           ((((0x2d6 < iVar4 && (iVar4 < 0x38e)) || ((0x3dd < iVar4 && (iVar4 < 0x3e0)))) ||
            (((0x5d7 < iVar4 && (iVar4 < 0x5da)) || ((0x513 < iVar4 && (iVar4 < 0x564)))))))) ||
          ((0x5db < iVar4 && (iVar4 < 2000)))))) {
        uVar6 = uVar6 + 1;
      }
      if ((((-1 < lVar8 + 4) && ((int)(lVar8 + 4) < 10)) &&
          (iVar4 = *(int *)((int)((lVar8 + 99U & 0xffffffff) << 2) + iVar3), iVar4 != 0)) &&
         ((((iVar4 = *(int *)(iVar4 + 0x66c) / 100, 0 < iVar4 && (iVar4 < 499)) ||
           ((0x4af < iVar4 && (iVar4 < 0x4d8)))) ||
          (((((0x56d < iVar4 && (iVar4 < 0x570)) || ((699 < iVar4 && (iVar4 < 0x3a2)))) ||
            (((((0x2d6 < iVar4 && (iVar4 < 0x38e)) || ((0x3dd < iVar4 && (iVar4 < 0x3e0)))) ||
              ((0x5d7 < iVar4 && (iVar4 < 0x5da)))) || ((0x513 < iVar4 && (iVar4 < 0x564)))))) ||
           ((0x5db < iVar4 && (iVar4 < 2000)))))))) {
        uVar6 = uVar6 + 1;
      }
      lVar8 = lVar8 + 5;
    } while ((int)lVar8 < 10);
    if ((uVar6 < 2) || (iVar4 = piVar2[6], iVar4 < 0)) {
      *(undefined4 *)(iVar3 + 0x3d10) = uVar10;
      *(undefined4 *)(iVar3 + 0x3d14) = 0;
      return 1;
    }
    if (DAT_8344ac48 != 0) {
      iVar3 = func_0x82b40ca8(DAT_8344ac48,iVar4);
      iVar4 = func_0x82b40ce8(iVar1,iVar4);
      if ((iVar3 < 0) || (iVar4 < 0)) goto LAB_82cea6ac;
    }
    iVar4 = func_0x82ed07a8();
    iVar3 = *piVar2;
    if (iVar4 != 0) {
      func_0x82746b40(*(undefined4 *)(iVar3 + 0x3dbc),0);
      if (*(int *)(*piVar2 + 0x3e28) != 0) {
        *(undefined4 *)(*(int *)(*piVar2 + 0x3e28) + 4) = 0xfffffffe;
      }
      *(uint *)(*piVar2 + 0x3d70) = *(uint *)(*piVar2 + 0x3d70) & 0x7fffffff;
      *(uint *)(*piVar2 + 0x3d70) = *(uint *)(*piVar2 + 0x3d70) & 0xefffffff;
      if (iVar1 != 0) {
        iVar3 = func_0x82b3edf8(iVar1,piVar2[6]);
        *(undefined4 *)(*piVar2 + 0x3d2c) = *(undefined4 *)(iVar3 + 4);
        iVar3 = func_0x82b3edf8(iVar1,piVar2[6]);
        *(uint *)(*piVar2 + 0x3d70) =
             (uint)(*(int *)(iVar3 + 0x24) == 0) << 0x17 | *(uint *)(*piVar2 + 0x3d70) & 0xff7fffff;
        lVar8 = func_0x82b40de8(iVar1,piVar2[6]);
        *(uint *)(*piVar2 + 0x3d70) =
             (uint)(lVar8 != 0) << 0x15 | *(uint *)(*piVar2 + 0x3d70) & 0xffdfffff;
        lVar8 = func_0x82b40e48(iVar1,piVar2[6]);
        *(uint *)(*piVar2 + 0x3d70) =
             (uint)(lVar8 != 0) << 0x16 | *(uint *)(*piVar2 + 0x3d70) & 0xffbfffff;
      }
      piVar7 = *(int **)(*piVar2 + 0x3e28);
      if (piVar7 != (int *)0x0) {
        (**(code **)(*piVar7 + 0x54))(piVar7,*piVar2 + 0x3d50,0);
        piVar7 = *(int **)(*piVar2 + 0x3e28);
        (**(code **)(*piVar7 + 0x54))(piVar7,*piVar2 + 0x3d60,1);
      }
      iVar1 = *piVar2;
      *(undefined4 *)(iVar1 + 0x3d10) = uVar9;
      *(undefined4 *)(iVar1 + 0x3d14) = 0;
      return 0;
    }
  }
  else {
    if (param_2 != 0xd2) {
      if (param_2 == 0x136) {
        uVar5 = 0x138;
        uVar10 = 0x134;
        uVar9 = 0x137;
      }
      goto LAB_82cea6d8;
    }
    uVar10 = 0xd0;
    uVar5 = 0xd4;
    uVar9 = 0xd3;
    if (piVar2[8] != 1) goto LAB_82cea6d8;
LAB_82cea6ac:
    iVar3 = *piVar2;
  }
  *(undefined4 *)(iVar3 + 0x3d14) = 0;
  *(undefined4 *)(iVar3 + 0x3d10) = uVar10;
  return 1;
}

