// rea decompile_all
// name: FUN_82b69720
// address: 0x82b69720
// body: available
// range: 0x82b69720-0x82b69bfb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82b69720(undefined8 param_1,undefined4 param_2,undefined8 param_3,int param_4)

{
  char cVar1;
  char cVar2;
  undefined4 *puVar4;
  int iVar5;
  undefined8 uVar3;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  char **ppcVar9;
  uint uVar10;
  longlong lVar11;
  undefined **ppuVar12;
  undefined4 *puVar14;
  ulonglong uVar13;
  char *pcVar15;
  undefined4 *puVar16;
  char *pcVar17;
  int iVar18;
  uint *puVar19;
  longlong lVar20;
  char *local_f0 [4];
  char *local_e0;
  char *local_dc;
  char *local_d8;
  char *local_d4;
  char *local_d0;
  char *local_cc;
  char *local_c8;
  char *local_c4;
  char *local_c0;
  char *local_bc;
  char *local_b8;
  char *local_b4;
  char *local_b0;
  char *local_ac;
  char *local_a8;
  char *local_a4;
  char *local_a0;
  char *local_9c;
  char *local_98;
  
  puVar4 = (undefined4 *)FUN_82efc8d8();
  *puVar4 = param_2;
  puVar4[0x1413] = param_4;
  puVar4[1] = 0;
  puVar4[2] = 0;
  puVar4[3] = 0;
  puVar4[4] = 0;
  puVar4[5] = 0;
  puVar4[6] = 0;
  puVar4[0xc] = 0;
  puVar4[0x1410] = 0;
  puVar4[0x1411] = 0;
  puVar4[0x1412] = 1;
  puVar4[0x1414] = 0;
  if (1 < param_4) {
    puVar4[0x1413] = 0;
  }
  puVar16 = puVar4 + 0x11;
  lVar11 = 0x10;
  do {
    puVar16[1] = 0;
    *puVar16 = 0;
    puVar14 = puVar16 + 4;
    puVar16[-1] = 0;
    puVar16[4] = 0;
    puVar16[2] = 0x3f800000;
    puVar16[3] = 0x3f800000;
    lVar20 = 0x1a;
    do {
      puVar14[9] = 0x3f800000;
      *(undefined1 *)(puVar14 + 1) = 0;
      puVar14[10] = 0x3f800000;
      puVar14[0xb] = 0;
      puVar14 = puVar14 + 0xc;
      *puVar14 = 0;
      lVar20 = lVar20 + -1;
    } while (lVar20 != 0);
    lVar11 = lVar11 + -1;
    puVar16 = puVar16 + 0x140;
  } while (lVar11 != 0);
  FUN_82b694d0(puVar4,param_3);
  FUN_82b68748(puVar4,param_3);
  if (puVar4[0x1413] == 1) {
    uVar13 = 0x17;
    ppuVar12 = &PTR_s_l_fat_chest_04_83332ce0;
  }
  else {
    uVar13 = 0xf;
    ppuVar12 = &PTR_s_l_fat_chest_04_833325d8;
  }
  puVar4[2] = (int)uVar13;
  puVar4[0x1414] = ppuVar12;
  lVar20 = -1;
  puVar4[0x1415] = (int)uVar13;
  lVar11 = uVar13 << 2;
  if (0x3fffffff < uVar13) {
    lVar11 = -1;
  }
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    uVar3 = func_0x8279dd90((lVar11 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar3 = func_0x8279cf88(lVar11);
  }
  puVar4[1] = (int)uVar3;
  func_0x827a4850(uVar3,puVar4[2] << 2);
  lVar11 = ((ulonglong)(uint)puVar4[2] & 0x3fffffff) << 2;
  if (0x3fffffff < (uint)puVar4[2]) {
    lVar11 = -1;
  }
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    uVar3 = func_0x8279dd90((lVar11 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar3 = func_0x8279cf88(lVar11);
  }
  puVar4[4] = (int)uVar3;
  func_0x827a4850(uVar3,puVar4[2] << 2);
  if (((ulonglong)(uint)puVar4[2] & 0x7fffffff) << 1 < 0x40000000) {
    lVar20 = ((ulonglong)(uint)puVar4[2] & 0x1fffffff) << 3;
  }
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    uVar3 = func_0x8279dd90((lVar20 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar3 = func_0x8279cf88(lVar20);
  }
  puVar4[0x1410] = (int)uVar3;
  puVar4[0x1411] = puVar4[2] * 4 + (int)uVar3;
  func_0x827a4848(uVar3,1,puVar4[2] << 3);
  lVar11 = 0;
  if ((puVar4[0x1414] != 0) && (uVar10 = 0, puVar4[2] != 0)) {
    iVar5 = 0;
    iVar18 = 0;
    do {
      uVar3 = func_0x82754e18(*(undefined4 *)(iVar18 + puVar4[0x1414]));
      iVar6 = func_0x82754e90(*puVar4,uVar3);
      if (iVar6 == -1) {
        *(undefined4 *)(iVar5 + puVar4[4]) = 0;
      }
      else {
        uVar3 = func_0x82b66570(puVar4,*(undefined4 *)(iVar18 + puVar4[0x1414]));
        iVar7 = func_0x8279d3b0();
        if (iVar7 == 0) {
          uVar13 = func_0x8279dd90(0x27,1);
        }
        else {
          uVar13 = func_0x8279cf88(0x270);
        }
        if ((uVar13 & 0xffffffff) == 0) {
          *(undefined4 *)(iVar5 + puVar4[4]) = 0;
        }
        else {
          uVar8 = func_0x82b672a0(uVar13,*puVar4,iVar18 + puVar4[0x1414],lVar11,uVar3);
          lVar11 = lVar11 + 1;
          *(undefined4 *)(iVar5 + puVar4[4]) = uVar8;
        }
      }
      uVar10 = uVar10 + 1;
      iVar18 = iVar18 + 0x78;
      *(int *)(iVar5 + puVar4[1]) = iVar6;
      iVar5 = iVar5 + 4;
    } while (uVar10 < (uint)puVar4[2]);
  }
  FUN_82b68a88(puVar4,0xffffffff,0x100000000);
  local_f0[0] = "l_fat_chest_04";
  local_f0[1] = "r_fat_chest_04";
  local_f0[2] = "c_c_fat_01";
  local_f0[3] = "l_fat_spine_04";
  local_e0 = "r_fat_spine_04";
  local_dc = "r_fat_calf";
  local_d8 = "l_fat_calf";
  local_d4 = "l_fat_thigh_01";
  local_d0 = "l_fat_thigh_02";
  local_cc = "l_fat_thigh_03";
  local_c8 = "l_fat_thigh_04";
  local_c4 = "r_fat_thigh_01";
  local_c0 = "r_fat_thigh_02";
  local_bc = "r_fat_thigh_03";
  local_b8 = "r_fat_thigh_04";
  local_b4 = "l_fat_arm_01";
  puVar19 = puVar4 + 0x1416;
  local_b0 = "l_fat_arm_02";
  local_ac = "l_fat_arm_03";
  local_a8 = "l_fat_arm_04";
  local_a4 = "r_fat_arm_01";
  local_a0 = "r_fat_arm_02";
  local_9c = "r_fat_arm_03";
  local_98 = "r_fat_arm_04";
  FUN_82efca20(puVar19,0xffffffffffffffff,0x5c);
  if (puVar4[0x1414] != 0) {
    ppcVar9 = local_f0;
    lVar11 = 0x17;
    do {
      uVar10 = 0;
      if (puVar4[2] != 0) {
        iVar5 = 0;
        do {
          pcVar17 = *(char **)(iVar5 + puVar4[0x1414]);
          pcVar15 = *ppcVar9;
          do {
            cVar1 = *pcVar17;
            cVar2 = *pcVar15;
            if (cVar1 == '\0') break;
            pcVar17 = pcVar17 + 1;
            pcVar15 = pcVar15 + 1;
          } while (cVar1 == cVar2);
          if (cVar1 == cVar2) {
            *puVar19 = uVar10;
            break;
          }
          uVar10 = uVar10 + 1;
          iVar5 = iVar5 + 0x78;
        } while (uVar10 < (uint)puVar4[2]);
      }
      ppcVar9 = ppcVar9 + 1;
      puVar19 = puVar19 + 1;
      lVar11 = lVar11 + -1;
    } while (lVar11 != 0);
  }
  return puVar4;
}

