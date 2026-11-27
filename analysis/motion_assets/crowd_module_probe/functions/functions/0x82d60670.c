// rea decompile_all
// name: FUN_82d60670
// address: 0x82d60670
// body: available
// range: 0x82d60670-0x82d60d57 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d60d54 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d60670(undefined8 param_1,longlong param_2)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar7;
  int iVar8;
  undefined8 uVar6;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  undefined4 *puVar12;
  char *pcVar13;
  uint *puVar14;
  longlong lVar15;
  ulonglong uVar16;
  longlong lVar17;
  ulonglong uVar18;
  longlong lVar19;
  double dVar20;
  char local_c0 [4];
  char local_bc;
  char local_bb;
  char local_ba;
  char local_b8;
  char local_b7;
  
  iVar7 = FUN_82efc8d0();
  FUN_82d605f8();
  puVar14 = (uint *)param_2;
  *(uint **)(iVar7 + 8) = puVar14;
  uVar2 = *puVar14;
  uVar3 = *(uint *)((int)((ulonglong)uVar2 + param_2) + 4);
  uVar18 = (ulonglong)uVar3;
  *(uint *)(iVar7 + 0xc) = uVar3;
  uVar4 = puVar14[1];
  uVar5 = *(uint *)(uVar4 + (int)puVar14);
  *(uint *)(iVar7 + 0x10) = uVar5;
  lVar15 = ((ulonglong)uVar5 & 0x3fffffff) << 2;
  if (0x3fffffff < (ulonglong)uVar5) {
    lVar15 = -1;
  }
  iVar8 = func_0x8279d3b0();
  if (iVar8 == 0) {
    uVar6 = func_0x8279dd90((lVar15 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar6 = func_0x8279cf88(lVar15);
  }
  *(int *)(iVar7 + 0x14) = (int)uVar6;
  lVar15 = ((ulonglong)uVar5 & 0x3fffffff) << 2;
  FUN_82efcac0(uVar6,(ulonglong)uVar4 + param_2 + 4,lVar15);
  lVar17 = ((ulonglong)uVar3 & 0x3fffffff) << 2;
  if (0x3fffffff < uVar3) {
    lVar17 = -1;
  }
  iVar8 = func_0x8279d3b0();
  if (iVar8 == 0) {
    uVar9 = func_0x8279dd90((lVar17 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar9 = func_0x8279cf88(lVar17);
  }
  *(undefined4 *)(iVar7 + 0x18) = uVar9;
  lVar17 = (ulonglong)uVar2 + param_2 + 8;
  if (0 < (int)uVar3) {
    iVar8 = 0;
    do {
      *(undefined4 *)(*(int *)(iVar7 + 0x18) + iVar8) = 0;
      lVar19 = lVar15;
      if (0x3fffffff < uVar5) {
        lVar19 = -1;
      }
      iVar10 = func_0x8279d3b0();
      if (iVar10 == 0) {
        uVar9 = func_0x8279dd90((lVar19 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        uVar9 = func_0x8279cf88(lVar19);
      }
      *(undefined4 *)(*(int *)(iVar7 + 0x18) + iVar8) = uVar9;
      if (0 < (int)uVar5) {
        iVar10 = 0;
        uVar16 = (ulonglong)uVar5;
        do {
          uVar2 = *(uint *)(iVar10 + *(int *)(iVar7 + 0x14));
          lVar19 = ((ulonglong)uVar2 & 0x1fffffff) << 3;
          if (0x1fffffff < uVar2) {
            lVar19 = -1;
          }
          iVar11 = func_0x8279d3b0();
          if (iVar11 == 0) {
            uVar9 = func_0x8279dd90((lVar19 + 0xfU & 0xffffffff) >> 4,2);
          }
          else {
            uVar9 = func_0x8279cf88(lVar19);
          }
          lVar19 = ((ulonglong)uVar2 & 0x1fffffff) * 8;
          *(undefined4 *)(*(int *)(*(int *)(iVar7 + 0x18) + iVar8) + iVar10) = uVar9;
          FUN_82efcac0(*(undefined4 *)(*(int *)(*(int *)(iVar7 + 0x18) + iVar8) + iVar10),lVar17,
                       lVar19);
          uVar16 = uVar16 - 1;
          lVar17 = lVar19 + lVar17;
          iVar10 = iVar10 + 4;
        } while (uVar16 != 0);
      }
      uVar18 = uVar18 - 1;
      iVar8 = iVar8 + 4;
    } while (uVar18 != 0);
  }
  uVar2 = *(uint *)(*(int *)(iVar7 + 8) + 8);
  lVar15 = (ulonglong)uVar2 + param_2;
  uVar3 = *(uint *)(uVar2 + (int)puVar14);
  uVar2 = *(uint *)((int)lVar15 + 4);
  uVar18 = (ulonglong)uVar2;
  *(uint *)(iVar7 + 0x20) = uVar3;
  *(uint *)(iVar7 + 0x1c) = uVar2;
  if (uVar18 < 0xccccccd) {
    lVar17 = (uVar18 + ((ulonglong)uVar2 & 0x3fffffff) * 4 & 0x3fffffff) << 2;
  }
  else {
    lVar17 = -1;
  }
  iVar8 = func_0x8279d3b0();
  if (iVar8 == 0) {
    uVar9 = func_0x8279dd90((lVar17 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar9 = func_0x8279cf88(lVar17);
  }
  *(undefined4 *)(iVar7 + 0x24) = uVar9;
  if (0 < (int)uVar2) {
    iVar8 = 0;
    uVar16 = uVar18;
    do {
      lVar17 = ((ulonglong)uVar3 & 0x3fffffff) << 2;
      puVar12 = (undefined4 *)(*(int *)(iVar7 + 0x24) + iVar8);
      *puVar12 = 4;
      puVar12[1] = 0xffffffff;
      puVar12[2] = 0xffffffff;
      puVar12[3] = 0;
      puVar12[4] = 0;
      if (0x3fffffff < uVar3) {
        lVar17 = -1;
      }
      iVar10 = func_0x8279d3b0();
      if (iVar10 == 0) {
        uVar9 = func_0x8279dd90((lVar17 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        uVar9 = func_0x8279cf88(lVar17);
      }
      uVar16 = uVar16 - 1;
      iVar10 = *(int *)(iVar7 + 0x24) + iVar8;
      iVar8 = iVar8 + 0x14;
      *(undefined4 *)(iVar10 + 0x10) = uVar9;
    } while (uVar16 != 0);
  }
  lVar15 = lVar15 + 8;
  if (0 < (int)uVar2) {
    iVar8 = 0;
    do {
      puVar12 = (undefined4 *)(*(int *)(iVar7 + 0x24) + iVar8);
      FUN_82efcac0(local_c0,lVar15,0x20);
      iVar10 = func_0x827a0308(local_c0,0xffffffff8215002c,3);
      if (iVar10 == 0) {
        *puVar12 = 0;
      }
      else {
        iVar10 = func_0x827a0308(local_c0,0xffffffff82150030,3);
        if (iVar10 == 0) {
          *puVar12 = 1;
        }
        else {
          iVar10 = func_0x827a0308(local_c0,0xffffffff8206df7c,3);
          if (iVar10 == 0) {
            *puVar12 = 2;
          }
          else {
            iVar10 = func_0x827a0308(local_c0,0xffffffff82150034,3);
            if (iVar10 == 0) {
              *puVar12 = 3;
            }
          }
        }
      }
      pcVar13 = local_c0;
      do {
        cVar1 = *pcVar13;
        pcVar13 = pcVar13 + 1;
      } while (cVar1 != '\0');
      if ((char *)0x6 < pcVar13 + (-1 - (int)local_c0)) {
        puVar12[1] = local_ba + -0x30;
        iVar10 = (local_bb + -0x30) * 10 + local_ba + -0x30;
        puVar12[1] = iVar10;
        puVar12[1] = (local_bc + -0x30) * 100 + iVar10;
      }
      pcVar13 = local_c0;
      do {
        cVar1 = *pcVar13;
        pcVar13 = pcVar13 + 1;
      } while (cVar1 != '\0');
      if ((char *)0x9 < pcVar13 + (-1 - (int)local_c0)) {
        puVar12[2] = local_b7 + -0x30;
        puVar12[2] = (local_b8 + -0x30) * 10 + local_b7 + -0x30;
      }
      lVar15 = lVar15 + 0x20;
      if (0 < (int)uVar3) {
        iVar10 = puVar12[4];
        iVar11 = 0;
        uVar16 = (ulonglong)uVar3;
        do {
          *(undefined4 *)(iVar10 + iVar11) = *(undefined4 *)lVar15;
          iVar10 = puVar12[4];
          if (-1 < *(int *)(iVar10 + iVar11)) {
            puVar12[3] = puVar12[3] + 1;
          }
          lVar15 = lVar15 + 4;
          iVar11 = iVar11 + 4;
          uVar16 = uVar16 - 1;
        } while (uVar16 != 0);
      }
      uVar18 = uVar18 - 1;
      iVar8 = iVar8 + 0x14;
    } while (uVar18 != 0);
  }
  uVar2 = *(uint *)(*(int *)(iVar7 + 8) + 0xc);
  param_2 = (ulonglong)uVar2 + param_2;
  uVar2 = *(uint *)(uVar2 + (int)puVar14);
  uVar18 = (ulonglong)uVar2;
  lVar15 = uVar18 * 0x1c;
  *(uint *)(iVar7 + 0x28) = uVar2;
  if (0x9249249 < uVar18) {
    lVar15 = -1;
  }
  iVar8 = func_0x8279d3b0();
  if (iVar8 == 0) {
    uVar9 = func_0x8279dd90((lVar15 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar9 = func_0x8279cf88(lVar15);
  }
  *(undefined4 *)(iVar7 + 0x2c) = uVar9;
  if (0 < (int)uVar2) {
    iVar8 = 0;
    dVar20 = 0.0;
    do {
      puVar12 = (undefined4 *)(iVar8 + *(int *)(iVar7 + 0x2c));
      *(undefined4 *)(iVar8 + *(int *)(iVar7 + 0x2c)) = 4;
      puVar12[3] = (float)dVar20;
      puVar12[1] = 0xffffffff;
      puVar12[2] = 0xffffffff;
      puVar12[4] = 0;
      puVar12[5] = 0;
      puVar12[6] = 0;
      FUN_82efcac0(local_c0,param_2 + 4,0x20);
      iVar10 = func_0x827a0308(local_c0,0xffffffff8215002c,3);
      if (iVar10 == 0) {
        *puVar12 = 0;
      }
      else {
        iVar10 = func_0x827a0308(local_c0,0xffffffff82150030,3);
        if (iVar10 == 0) {
          *puVar12 = 1;
        }
        else {
          iVar10 = func_0x827a0308(local_c0,0xffffffff8206df7c,3);
          if (iVar10 == 0) {
            *puVar12 = 2;
          }
          else {
            iVar10 = func_0x827a0308(local_c0,0xffffffff82150034,3);
            if (iVar10 == 0) {
              *puVar12 = 3;
            }
          }
        }
      }
      pcVar13 = local_c0;
      do {
        cVar1 = *pcVar13;
        pcVar13 = pcVar13 + 1;
      } while (cVar1 != '\0');
      if ((char *)0x6 < pcVar13 + (-1 - (int)local_c0)) {
        puVar12[1] = local_ba + -0x30;
        iVar10 = (local_bb + -0x30) * 10 + local_ba + -0x30;
        puVar12[1] = iVar10;
        puVar12[1] = (local_bc + -0x30) * 100 + iVar10;
      }
      pcVar13 = local_c0;
      do {
        cVar1 = *pcVar13;
        pcVar13 = pcVar13 + 1;
      } while (cVar1 != '\0');
      if ((char *)0x9 < pcVar13 + (-1 - (int)local_c0)) {
        puVar12[2] = local_b7 + -0x30;
        puVar12[2] = (local_b8 + -0x30) * 10 + local_b7 + -0x30;
      }
      iVar10 = (int)param_2;
      uVar18 = uVar18 - 1;
      puVar12[3] = *(undefined4 *)(iVar10 + 0x24);
      iVar8 = iVar8 + 0x1c;
      puVar12[4] = *(undefined4 *)(iVar10 + 0x28);
      puVar12[5] = *(undefined4 *)(iVar10 + 0x2c);
      param_2 = param_2 + 0x30;
      puVar12[6] = *(undefined4 *)param_2;
    } while (uVar18 != 0);
  }
  *(undefined4 *)(iVar7 + 4) = 1;
  FUN_82efc920();
  return;
}

