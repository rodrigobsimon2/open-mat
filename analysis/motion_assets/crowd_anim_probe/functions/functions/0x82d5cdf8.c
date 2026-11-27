// rea decompile_all
// name: FUN_82d5cdf8
// address: 0x82d5cdf8
// body: available
// range: 0x82d5cdf8-0x82d5d337 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d5cdf8(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  int iVar8;
  longlong lVar6;
  undefined8 *puVar9;
  longlong lVar7;
  int iVar10;
  int iVar11;
  undefined4 uVar12;
  int iVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  undefined8 uVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  uint uVar19;
  int iVar20;
  longlong lVar21;
  undefined1 auStack_c0 [8];
  undefined1 auStack_b8 [8];
  undefined8 local_b0;
  undefined8 local_a0;
  undefined8 local_98;
  
  iVar8 = FUN_82efc8d8();
  *(int *)(iVar8 + 0x294) = (int)param_2;
  if (*(int *)(iVar8 + 0x140) != 0) {
    func_0x8279dfd0(*(int *)(iVar8 + 0x140),2);
  }
  *(undefined4 *)(iVar8 + 0x140) = 0;
  if (*(int *)(iVar8 + 0x524) != 0) {
    iVar10 = 0;
    if (0 < *(int *)(iVar8 + 0x520)) {
      iVar11 = 0;
      do {
        iVar20 = *(int *)(*(int *)(iVar8 + 0x524) + iVar11);
        if (iVar20 != 0) {
          func_0x8279dfd0(iVar20,2);
        }
        iVar10 = iVar10 + 1;
        *(undefined4 *)(*(int *)(iVar8 + 0x524) + iVar11) = 0;
        iVar11 = iVar11 + 4;
      } while (iVar10 < *(int *)(iVar8 + 0x520));
    }
    *(undefined4 *)(iVar8 + 0x520) = 0;
  }
  if (*(int *)(iVar8 + 0x524) != 0) {
    func_0x8279dfd0(*(int *)(iVar8 + 0x524),2);
  }
  *(undefined4 *)(iVar8 + 0x524) = 0;
  uVar17 = 0;
  lVar6 = func_0x82757e00(param_2);
  lVar21 = 0;
  lVar6 = lVar6 + (ulonglong)*(uint *)((int)param_2 + 8);
  if (0 < lVar6) {
    do {
      puVar9 = (undefined8 *)func_0x82c435d0(param_2,lVar21);
      uVar16 = *puVar9;
      local_98 = puVar9[1];
      local_a0._0_1_ = (char)((ulonglong)uVar16 >> 0x38);
      if (((((('/' < local_a0._0_1_) && (local_a0._0_1_ < ':')) &&
            (local_a0._1_1_ = (char)((ulonglong)uVar16 >> 0x30), '/' < local_a0._1_1_)) &&
           ((local_a0._1_1_ < ':' &&
            (local_a0._2_1_ = (char)((ulonglong)uVar16 >> 0x28), '/' < local_a0._2_1_)))) &&
          (((local_a0._2_1_ < ':' &&
            ((local_a0._3_1_ = (char)((ulonglong)uVar16 >> 0x20), local_a0._3_1_ == '_' &&
             (local_a0._4_1_ = (char)((ulonglong)uVar16 >> 0x18), '/' < local_a0._4_1_)))) &&
           (local_a0._4_1_ < ':')))) &&
         ((local_a0._5_1_ = (char)((ulonglong)uVar16 >> 0x10), '/' < local_a0._5_1_ &&
          (local_a0._5_1_ < ':')))) {
        local_a0 = uVar16;
        lVar7 = FUN_82efe768((int)&local_a0 + 4);
        uVar16 = local_a0;
        if ((int)uVar17 < (int)(lVar7 + 1U)) {
          uVar17 = lVar7 + 1U;
        }
      }
      local_a0 = uVar16;
      lVar21 = lVar21 + 1;
    } while ((int)lVar21 < (int)lVar6);
    if ((int)uVar17 != 0) goto LAB_82d5cf8c;
  }
  uVar17 = 1;
LAB_82d5cf8c:
  iVar10 = (**(code **)(**(int **)(iVar8 + 0x130) + 0x4c))();
  uVar2 = *(uint *)(iVar10 + 0x1c);
  uVar18 = (ulonglong)uVar2;
  lVar6 = (uVar17 & 0x3fffffff) << 2;
  if (0x3fffffff < (uVar17 & 0xffffffff)) {
    lVar6 = -1;
  }
  iVar11 = func_0x8279d3b0();
  if (iVar11 == 0) {
    uVar12 = func_0x8279dd90((lVar6 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar12 = func_0x8279cf88(lVar6);
  }
  *(undefined4 *)(iVar8 + 0x524) = uVar12;
  uVar19 = 0;
  iVar11 = (int)uVar17;
  if (0 < iVar11) {
    iVar20 = 0;
    do {
      lVar6 = ((ulonglong)uVar2 & 0x1fffffff) << 3;
      if (0x1fffffff < uVar18) {
        lVar6 = -1;
      }
      iVar13 = func_0x8279d3b0();
      if (iVar13 == 0) {
        iVar13 = func_0x8279dd90((lVar6 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        iVar13 = func_0x8279cf88(lVar6);
      }
      if (iVar13 == 0) {
        iVar13 = 0;
      }
      else if (-1 < (longlong)(uVar18 - 1)) {
        puVar14 = (undefined4 *)(iVar13 + -4);
        uVar17 = uVar18;
        do {
          puVar14[1] = 0xffff;
          puVar14 = puVar14 + 2;
          *puVar14 = 0;
          uVar17 = uVar17 - 1;
        } while (uVar17 != 0);
      }
      *(int *)(*(int *)(iVar8 + 0x524) + iVar20) = iVar13;
      if (0 < (int)uVar2) {
        iVar13 = 0;
        lVar6 = 0;
        uVar17 = uVar18;
        do {
          local_b0 = 0;
          func_0x827a0568(&local_b0,(ulonglong)*(uint *)(iVar10 + 0x24) + lVar6);
          uVar4 = local_b0;
          if (((((local_b0._0_1_ < '0') || ('9' < local_b0._0_1_)) || (local_b0._1_1_ < '0')) ||
              ((('9' < local_b0._1_1_ || (local_b0._2_1_ < '0')) ||
               (('9' < local_b0._2_1_ || ((local_b0._3_1_ != '_' || (local_b0._4_1_ < '0')))))))) ||
             (('9' < local_b0._4_1_ || ((local_b0._5_1_ < '0' || ('9' < local_b0._5_1_)))))) {
            uVar16 = func_0x82758f78(param_2,&local_b0);
            if ((int)uVar16 == -1) goto LAB_82d5d24c;
            puVar14 = (undefined4 *)func_0x827706e8(auStack_b8,param_2,uVar16);
            iVar3 = *(int *)(*(int *)(iVar8 + 0x524) + iVar20);
            *(undefined4 *)(iVar3 + iVar13) = *puVar14;
            *(undefined4 *)(iVar3 + iVar13 + 4) = puVar14[1];
          }
          else {
            bVar1 = local_b0._6_1_ != '_';
            local_b0 = CONCAT53(CONCAT41(local_b0._0_4_,(char)((ulonglong)uVar19 / 10) + '0'),
                                CONCAT12((char)uVar19 + (char)((ulonglong)uVar19 / 10) * -10 + '0',
                                         local_b0._6_2_));
            uVar5 = local_b0;
            if ((bVar1) ||
               (local_b0._7_1_ = (char)uVar4, bVar1 = (char)local_b0 != 'n', local_b0 = uVar5, bVar1
               )) {
              local_b0 = uVar5 & 0xffffffffffff0000;
            }
            uVar16 = func_0x82758f78(param_2,&local_b0);
            if ((int)uVar16 == -1) {
LAB_82d5d24c:
              *(undefined8 *)(*(int *)(*(int *)(iVar8 + 0x524) + iVar20) + iVar13) = 0xffff00000000;
            }
            else {
              puVar14 = (undefined4 *)func_0x827706e8(auStack_c0,param_2,uVar16);
              iVar3 = *(int *)(*(int *)(iVar8 + 0x524) + iVar20);
              *(undefined4 *)(iVar3 + iVar13) = *puVar14;
              *(undefined4 *)(iVar3 + iVar13 + 4) = puVar14[1];
            }
          }
          uVar17 = uVar17 - 1;
          lVar6 = lVar6 + 0x10;
          iVar13 = iVar13 + 8;
        } while (uVar17 != 0);
      }
      uVar19 = uVar19 + 1;
      iVar20 = iVar20 + 4;
    } while ((int)uVar19 < iVar11);
  }
  *(int *)(iVar8 + 0x520) = iVar11;
  lVar6 = ((ulonglong)uVar2 & 0x1fffffff) << 3;
  if (0x1fffffff < uVar18) {
    lVar6 = -1;
  }
  iVar10 = func_0x8279d3b0();
  if (iVar10 == 0) {
    iVar10 = func_0x8279dd90((lVar6 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar10 = func_0x8279cf88(lVar6);
  }
  if (iVar10 == 0) {
    iVar10 = 0;
  }
  else if (-1 < (longlong)(uVar18 - 1)) {
    puVar14 = (undefined4 *)(iVar10 + -4);
    uVar17 = uVar18;
    do {
      puVar14[1] = 0xffff;
      puVar14 = puVar14 + 2;
      *puVar14 = 0;
      uVar17 = uVar17 - 1;
    } while (uVar17 != 0);
  }
  *(int *)(iVar8 + 0x140) = iVar10;
  if (0 < (int)uVar2) {
    iVar10 = 0;
    do {
      uVar18 = uVar18 - 1;
      puVar15 = (undefined4 *)(*(int *)(iVar8 + 0x140) + iVar10);
      puVar14 = (undefined4 *)(**(int **)(iVar8 + 0x524) + iVar10);
      iVar10 = iVar10 + 8;
      *puVar15 = *puVar14;
      puVar15[1] = puVar14[1];
    } while (uVar18 != 0);
  }
  *(uint *)(iVar8 + 0x13c) = uVar2;
  return;
}

