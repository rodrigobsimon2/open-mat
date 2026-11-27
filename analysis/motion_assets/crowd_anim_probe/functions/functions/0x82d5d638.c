// rea decompile_all
// name: FUN_82d5d638
// address: 0x82d5d638
// body: available
// range: 0x82d5d638-0x82d5dd83 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d5dd80 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d5d638(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  longlong *plVar8;
  undefined4 *puVar9;
  uint *puVar10;
  undefined4 uVar11;
  int iVar12;
  longlong lVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  uint uVar19;
  undefined1 in_vs32 [16];
  undefined1 in_vs39 [16];
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  undefined4 *local_150;
  int local_14c;
  int local_148;
  undefined8 local_140;
  int local_138;
  uint local_134;
  int local_130;
  int local_12c;
  undefined *local_128;
  int local_124;
  int local_120;
  int local_11c;
  undefined8 local_110;
  undefined4 local_108;
  undefined4 local_104;
  int local_100;
  int local_fc;
  longlong local_f0;
  longlong local_e8;
  undefined1 auStack_e0 [4];
  int *local_dc;
  undefined1 auStack_c0 [4];
  int *local_bc;
  
  iVar5 = FUN_82efc8d0();
  local_11c = func_0x8275d860(0xffffffffffffffff);
  iVar6 = (**(code **)(**(int **)(iVar5 + 0x130) + 0x4c))(*(int **)(iVar5 + 0x130));
  *(undefined4 *)(iVar5 + 0x49c) = 0;
  iVar16 = -1;
  piVar3 = (int *)param_2;
  local_fc = piVar3[0x23];
  bVar4 = true;
  local_130 = 0;
  uVar15 = 0xffff;
  local_124 = -1;
  local_12c = 1;
  local_140 = 0xffff00000000;
  iVar12 = 0;
  local_138 = -1;
  local_134 = 0xffffffff;
  func_0x827a0568(&local_f0,0xffffffff8215000c);
  iVar7 = func_0x82d59208(iVar5);
  *(int *)(iVar5 + 0x494) = iVar7;
  iVar18 = piVar3[*(int *)(DAT_833c80b4 + 0x28) + 0x7b] + piVar3[0x7a] * 0x10;
  puVar9 = (undefined4 *)(iVar18 + 0x20);
  *(undefined4 *)(piVar3[*(int *)(DAT_833c80b4 + 0x28) + 0x7b] + piVar3[0x7a] * 0x10) = 0x61;
  *(undefined4 *)(iVar18 + 8) = 0;
  *(undefined4 **)(iVar18 + 0x1c) = puVar9;
  *(int **)(iVar18 + 0x10) = piVar3;
  if (piVar3[0x73] == 0) {
    *puVar9 = 0x20002;
    *(undefined4 **)(iVar18 + 0x18) = puVar9;
    uVar19 = *(uint *)(iVar5 + 0x16c);
    *(undefined4 *)(iVar18 + 0x30) = 0xd5;
    local_110 = (ulonglong)uVar19 << 0x20;
    *(undefined4 *)(iVar18 + 0x34) = 1;
    local_108 = 0;
    local_104 = 0;
    altv207_13(in_vs32,in_vs39);
    puVar9 = (undefined4 *)(iVar18 + 0x40U & 0xfffffff0);
    *puVar9 = in_register_000103f0;
    puVar9[1] = in_register_000103f4;
    puVar9[2] = in_register_000103f8;
    puVar9[3] = in_vr63;
    puVar9 = (undefined4 *)(iVar18 + 0x50);
    *(int *)(*(int *)(iVar18 + 0x18) + 4) = (int)puVar9 + (-0x10 - *(int *)(iVar18 + 0x18)) >> 4;
  }
  local_150 = puVar9 + 4;
  *puVar9 = 0x20004;
  *(undefined4 **)(iVar18 + 0x18) = puVar9;
  if (*(int *)(iVar5 + 0x52c) != 0) {
    puVar9[5] = *(int *)(iVar5 + 0x52c);
    puVar9[7] = 1;
    *local_150 = 3;
    puVar9[6] = 2;
    local_150 = puVar9 + 8;
  }
  if (*(int *)(iVar5 + 0x530) != 0) {
    local_150[1] = *(int *)(iVar5 + 0x530);
    local_150[2] = 2;
    *local_150 = 5;
    local_150[3] = 1;
    local_150 = local_150 + 4;
  }
  if ((*(int *)(iVar5 + 0x534) != 0) &&
     (iVar1 = *(int *)(*(int *)(iVar5 + 0x534) + 0x20), iVar1 != 0)) {
    local_150[1] = iVar1;
    local_150[2] = 2;
    *local_150 = 4;
    local_150[3] = 1;
    local_150 = local_150 + 4;
  }
  local_120 = 0;
  iVar14 = -1;
  local_128 = &DAT_833d0000;
  lVar13 = 0;
  *(int *)(*(int *)(iVar18 + 0x18) + 4) = (int)local_150 + (-0x10 - *(int *)(iVar18 + 0x18)) >> 4;
  iVar1 = piVar3[0x23];
  puVar9 = local_150;
  local_14c = iVar18;
  if (0 < *(int *)(iVar5 + 0x490)) {
    local_100 = *(int *)(iVar6 + 0x14);
    local_148 = 0;
    do {
      iVar17 = local_100 + local_148;
      uVar11 = *(undefined4 *)(iVar17 + 0x60);
      iVar6 = func_0x82763860(iVar5,uVar11,0);
      if (iVar6 != 0) {
        if (*(int *)(iVar5 + 0x4dc) == 0) {
          if (*(int *)(iVar5 + 0x4e0) != 0) {
            plVar8 = (longlong *)
                     (**(code **)(**(int **)(iVar5 + 0x130) + 0x28))
                               (*(int **)(iVar5 + 0x130),uVar11);
            if ((*plVar8 == local_f0) && (plVar8[1] == local_e8)) {
              iVar7 = 8;
              if (iVar14 != 0) {
                puVar9[2] = 0;
                iVar14 = 0;
LAB_82d5d95c:
                *puVar9 = 0x40000;
                puVar9[1] = 0x30;
                puVar9 = puVar9 + 4;
                local_150 = puVar9;
              }
            }
            else {
              iVar7 = *(int *)(iVar5 + 0x494);
              if (iVar14 != iVar1) {
                puVar9[2] = iVar1;
                iVar14 = iVar1;
                goto LAB_82d5d95c;
              }
            }
          }
        }
        else {
          plVar8 = (longlong *)
                   (**(code **)(**(int **)(iVar5 + 0x130) + 0x28))(*(int **)(iVar5 + 0x130),uVar11);
          if ((*plVar8 == local_f0) && (plVar8[1] == local_e8)) goto LAB_82d5dc5c;
        }
        local_110 = local_140;
        if (*(int *)(local_11c + 0x92c) == 0) {
          uVar15 = (uint)((ulonglong)*(undefined8 *)(iVar5 + 0x4fc) >> 0x20);
        }
        else {
          uVar15 = (uint)((ulonglong)*(undefined8 *)(iVar5 + 0x504) >> 0x20);
        }
        iVar6 = *(int *)(*(int *)(local_128 + -0x7418) + 8);
        if (((uVar15 & 0xffff) < (uint)(*(int *)(*(int *)(local_128 + -0x7418) + 0x10) - iVar6 >> 3)
            ) && (puVar10 = (uint *)((uVar15 & 0xffff) * 8 + iVar6), *puVar10 == uVar15)) {
          uVar19 = puVar10[1];
        }
        else {
          uVar19 = 0;
        }
        local_140 = CONCAT44(uVar15,uVar19);
        if (uVar19 != 0) {
          if ((*(uint *)(iVar17 + 0x8c) & 2) == 0) {
            if (iVar16 != 0) {
              *puVar9 = 0x40000;
              iVar16 = 0;
              puVar9[1] = 0x38;
              puVar9[2] = 0;
              goto LAB_82d5da4c;
            }
          }
          else if (iVar16 != 1) {
            iVar12 = piVar3[0x26];
            *puVar9 = 0x40000;
            puVar9[1] = 0x38;
            uVar11 = 2;
            if (iVar12 != 1) {
              uVar11 = 6;
            }
            puVar9[2] = uVar11;
            iVar16 = 1;
LAB_82d5da4c:
            puVar9 = puVar9 + 4;
            local_150 = puVar9;
          }
          if ((((*(int *)(iVar5 + 0x4dc) != 0) && (*(int *)(iVar5 + 0x534) != 0)) &&
              (*(int *)(*(int *)(iVar5 + 0x534) + 0x38) == 1)) && (iVar16 != 0)) {
            *puVar9 = 0x40000;
            iVar16 = 0;
            puVar9[1] = 0x38;
            puVar9[2] = 0;
            puVar9 = puVar9 + 4;
            local_150 = puVar9;
          }
          iVar12 = *(int *)(uVar19 + 0x10);
          if (iVar12 != local_130) {
            if ((local_130 != 0) && (iVar6 = func_0x8273ebd8(&local_110), iVar6 != 0)) {
              *puVar9 = 0x50001;
              puVar9[1] = local_110._4_4_;
              puVar9 = puVar9 + 4;
              local_150 = puVar9;
            }
            bVar4 = true;
            local_130 = iVar12;
          }
          iVar6 = local_12c;
          if (iVar7 != local_124) {
            if (!bVar4) {
              puVar9[1] = uVar19;
              *puVar9 = 0x50001;
              puVar9 = puVar9 + 4;
              local_150 = puVar9;
            }
            iVar6 = 1;
          }
          if ((bVar4) || (iVar6 != 0)) {
            puVar9[1] = uVar19;
            local_150 = puVar9 + 8;
            puVar9[2] = iVar7;
            *puVar9 = 0x50000;
            puVar9[3] = 0;
            puVar9[4] = 0;
            local_124 = iVar7;
          }
          if (local_120 == 0) {
            func_0x82d5b3d8(iVar5,&local_14c,&local_150,uVar19);
            local_120 = 1;
          }
          func_0x82d5b630(iVar5,&local_14c,&local_150,uVar19);
          uVar2 = *(uint *)(iVar17 + 0x5c);
          bVar4 = false;
          local_12c = 0;
          if (uVar2 != local_134) {
            uVar11 = *(undefined4 *)
                      (&DAT_83336cb4 + (0xffffffffU - ((int)uVar2 >> 0x1f) & uVar2) * 4);
            *local_150 = 0xa0000;
            local_150[1] = 0;
            local_150[3] = 5;
            local_150[2] = uVar11;
            local_150 = local_150 + 4;
            local_134 = uVar2;
          }
          iVar6 = (&DAT_83336c70)[uVar2];
          if (*(char *)(iVar17 + 0xa7) == '\x01') {
            iVar6 = iVar6 + 0xc;
          }
          if (local_138 != iVar6) {
            uVar11 = *(undefined4 *)((iVar6 + 0x88) * 8 + iVar5);
            *local_150 = 0x60000;
            local_150[1] = uVar11;
            local_150 = local_150 + 4;
            local_138 = iVar6;
          }
          if (*(int *)(iVar5 + 0x4d0) == 0) {
            func_0x82d5b950(iVar5,&local_14c,&local_150,uVar19,lVar13);
            puVar9 = local_150;
          }
          else {
            func_0x82d5bc68();
            puVar9 = local_150;
          }
        }
      }
LAB_82d5dc5c:
      lVar13 = lVar13 + 1;
      local_148 = local_148 + 0xb8;
    } while ((int)lVar13 < *(int *)(iVar5 + 0x490));
  }
  iVar7 = *(int *)(*(int *)(local_128 + -0x7418) + 8);
  if (((((uVar15 & 0xffff) < (uint)(*(int *)(*(int *)(local_128 + -0x7418) + 0x10) - iVar7 >> 3)) &&
       (puVar10 = (uint *)((uVar15 & 0xffff) * 8 + iVar7), *puVar10 == uVar15)) &&
      (uVar15 = puVar10[1], uVar15 != 0)) && (iVar12 != 0)) {
    puVar9[1] = uVar15;
    *puVar9 = 0x50001;
    puVar9 = puVar9 + 4;
  }
  *(undefined4 **)(iVar18 + 0x14) = puVar9;
  iVar7 = *(int *)(iVar18 + 0x10);
  uVar15 = (uint)((int)puVar9 - iVar18) >> 4;
  *(uint *)(iVar18 + 8) = uVar15;
  iVar12 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
  *(int *)(iVar12 + iVar7) = *(int *)(iVar12 + iVar7) + 1;
  *(uint *)(iVar7 + 0x1e8) = uVar15 + 1 + *(int *)(iVar7 + 0x1e8);
  local_dc = piVar3;
  func_0x8277ef98(auStack_e0,0,0,0,0);
  local_bc = piVar3;
  func_0x8277ef98(auStack_c0,1,0,0,0);
  (**(code **)(*piVar3 + 0x5c))(param_2,local_fc,1);
  FUN_82efc920(1);
  return;
}

