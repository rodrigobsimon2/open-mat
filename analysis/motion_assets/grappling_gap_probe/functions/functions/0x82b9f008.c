// rea decompile_all
// name: FUN_82b9f008
// address: 0x82b9f008
// body: available
// range: 0x82b9f008-0x82b9f2ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82b9f008(undefined8 param_1,ulonglong param_2,undefined8 param_3,int param_4,int param_5)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  char cVar8;
  uint *puVar5;
  undefined1 *puVar6;
  ulonglong uVar4;
  uint *puVar7;
  int iVar10;
  longlong lVar9;
  int iVar11;
  uint uVar12;
  uint uVar13;
  uint local_e0 [4];
  uint local_d0;
  int local_cc;
  uint local_c8;
  
  lVar3 = FUN_82efc8e0();
  iVar10 = (int)param_2;
  iVar11 = (int)lVar3;
  if (iVar10 == 0x10) {
    uVar1 = *(uint *)(iVar11 + 0x6ee4);
  }
  else {
    uVar1 = *(uint *)((int)((param_2 + 0x1bbb & 0xffffffff) << 2) + iVar11);
  }
  if (iVar10 == 0x10) {
    lVar9 = (ulonglong)uVar1 + 0x330;
  }
  else {
    lVar9 = (param_2 + (param_2 & 0x3fffffff) * 4 & 0xfffffff) * 0x10 + lVar3 + 0x56b4;
  }
  FUN_82efcac0(&stack0x00000000 + -0xd0,lVar9,0x50);
  cVar8 = func_0x82b6f5d8(&stack0x00000000 + -0xd0);
  if (cVar8 != '\0') {
    return 0;
  }
  cVar8 = func_0x82904660(param_3);
  if (cVar8 == '\0') goto LAB_82b9f2ac;
  if ((DAT_8335645c & 1) == 0) {
    DAT_8335645c = DAT_8335645c | 1;
    DAT_83356458 = 0xffffffff;
  }
  uVar13 = DAT_83356458;
  if (local_cc != 1) {
    local_d0 = uVar13;
    if (local_cc == 2) {
      puVar6 = (undefined1 *)func_0x82b994e8(lVar3,&stack0x00000000 + -0xd0);
      if ((puVar6 != (undefined1 *)0x0) && (puVar6[0x1c] == '\0')) {
LAB_82b9f160:
        puVar5 = (uint *)func_0x8223c4f8(puVar6);
        local_d0 = *puVar5;
      }
    }
    else if (local_cc == 3) {
      puVar6 = &stack0x00000000 + -0xe0;
      local_e0[0] = local_e0[0] & 0xffffff;
      lVar9 = 7;
      do {
        puVar6 = puVar6 + 1;
        *puVar6 = 0;
        lVar9 = lVar9 + -1;
      } while (lVar9 != 0);
      uVar4 = FUN_82b9c7e8(lVar3,&stack0x00000000 + -0xd0);
      if ((uVar4 & 0xffffffff) != 0) {
        func_0x8224e298(&stack0x00000000 + -0xe0,uVar4 + 0x10);
        puVar6 = &stack0x00000000 + -0xe0;
        goto LAB_82b9f160;
      }
    }
  }
  if ((DAT_8335645c & 1) == 0) {
    DAT_8335645c = DAT_8335645c | 1;
    DAT_83356458 = 0xffffffff;
  }
  uVar13 = DAT_8335645c;
  if (local_d0 == DAT_83356458) {
    func_0x8223a598(&stack0x00000000 + -0xe0,0xffffffff82135178);
    local_d0 = local_e0[0];
  }
  if ((uVar13 & 1) == 0) {
    uVar13 = uVar13 | 1;
    DAT_83356458 = 0xffffffff;
    DAT_8335645c = uVar13;
  }
  uVar12 = DAT_83356458;
  puVar5 = (uint *)param_3;
  uVar2 = puVar5[1];
  if (uVar2 == 1) {
    uVar12 = *puVar5;
  }
  else if (uVar2 == 2) {
    puVar6 = (undefined1 *)func_0x82b994e8(lVar3,param_3);
    uVar13 = DAT_8335645c;
    if ((puVar6 != (undefined1 *)0x0) && (puVar6[0x1c] == '\0')) {
LAB_82b9f24c:
      puVar7 = (uint *)func_0x8223c4f8(puVar6);
      uVar12 = *puVar7;
      uVar13 = DAT_8335645c;
    }
  }
  else if (uVar2 == 3) {
    puVar6 = &stack0x00000000 + -0xe0;
    local_e0[0] = local_e0[0] & 0xffffff;
    lVar9 = 7;
    do {
      puVar6 = puVar6 + 1;
      *puVar6 = 0;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
    uVar4 = FUN_82b9c7e8(lVar3,param_3);
    uVar13 = DAT_8335645c;
    if ((uVar4 & 0xffffffff) != 0) {
      func_0x8224e298(&stack0x00000000 + -0xe0,uVar4 + 0x10);
      puVar6 = &stack0x00000000 + -0xe0;
      goto LAB_82b9f24c;
    }
  }
  if ((uVar13 & 1) == 0) {
    DAT_8335645c = uVar13 | 1;
    DAT_83356458 = 0xffffffff;
  }
  if (uVar12 == DAT_83356458) {
    func_0x8223a598(&stack0x00000000 + -0xe0,0xffffffff82135178);
    uVar12 = local_e0[0];
  }
  if (local_d0 != uVar12) {
    return 0;
  }
  if ((param_4 != 0) && (local_c8 != puVar5[2])) {
    return 0;
  }
LAB_82b9f2ac:
  if ((0xf < iVar10) || (*(int *)((int)((param_2 + 0x176d & 0xffffffff) << 2) + iVar11) == 0)) {
    iVar11 = *(int *)(uVar1 + 0x88);
    if (param_5 != 0) {
      if (iVar11 != 0) {
        return 0;
      }
      if (*(int *)(uVar1 + 0x580) != 0) {
        return 0;
      }
      iVar11 = *(int *)(uVar1 + 0x57c);
    }
    if (iVar11 == 0) {
      return 1;
    }
  }
  return 0;
}

