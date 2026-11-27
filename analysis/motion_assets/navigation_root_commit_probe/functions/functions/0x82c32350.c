// rea decompile_all
// name: FUN_82c32350
// address: 0x82c32350
// body: available
// range: 0x82c32350-0x82c328e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1101c03accdbea279499e8c938af76fe620799d631fd288bf2eb1beef717f63f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c328e0 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_commit_probe/seeds.tsv (sha256 eb9e12837f08baa51f333471d76252894714e3832a7f2e64be84881f17d36a8d: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c32350(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  int iVar2;
  int *piVar6;
  int iVar7;
  undefined8 uVar3;
  longlong lVar4;
  undefined8 *puVar8;
  ulonglong uVar5;
  int iVar9;
  int *piVar10;
  uint uVar11;
  int aiStack_b0 [4];
  undefined8 uStack_a0;
  undefined8 uStack_98;
  int aiStack_90 [36];
  
  piVar6 = (int *)FUN_82efc8e8();
  iVar2 = (int)param_2;
  func_0x82c82230(piVar6,*(undefined4 *)(iVar2 + 0x978));
  iVar7 = func_0x82bcdec8(param_2);
  if (iVar7 == 0) {
    iVar7 = *(int *)(iVar2 + 0x944);
  }
  else {
    iVar7 = func_0x82bcdec8(param_2);
    iVar7 = *(int *)(iVar7 + 0x170);
  }
  piVar6[0x1e6] = iVar7;
  (**(code **)(*piVar6 + 0x40))(piVar6,piVar6[0x1e6]);
  (**(code **)(*piVar6 + 0x18))(piVar6);
  uVar3 = (**(code **)(*piVar6 + 0x70))(piVar6);
  uVar11 = piVar6[0x2f];
  if (0 < (int)uVar11) {
    lVar4 = ((ulonglong)uVar11 & 0x3ffffff) << 6;
    if (0x3ffffff < uVar11) {
      lVar4 = -1;
    }
    iVar7 = func_0x827a9df0(lVar4);
    piVar6[0x33e] = iVar7;
    lVar4 = ((ulonglong)(uint)piVar6[0x2f] & 0x3ffffff) << 6;
    if (0x3ffffff < (uint)piVar6[0x2f]) {
      lVar4 = -1;
    }
    uVar3 = func_0x827a9df0(lVar4);
    piVar6[0x33f] = (int)uVar3;
    if (piVar6[100] != 0) {
      if (piVar6[0x33e] != 0) {
        FUN_82efcac0(piVar6[0x33e],piVar6[100],piVar6[0x2f] << 6);
      }
      uVar3 = 0;
      if (piVar6[0x33f] != 0) {
        uVar3 = FUN_82efcac0(piVar6[0x33f],piVar6[100],piVar6[0x2f] << 6);
      }
    }
  }
  if (iRam83541e80 != 0) {
    uStack_98 = 0;
    uStack_a0 = 0;
    func_0x827a0568(&uStack_a0,0xffffffff82139df0);
    puVar8 = (undefined8 *)func_0x827591c0(aiStack_b0,iRam83541e80,&uStack_a0);
    uVar3 = (**(code **)(*piVar6 + 0x98))(piVar6,0xffffffff82139de8,*puVar8);
  }
  if (iRam833c8108 != 0) {
    uVar5 = func_0x82220188(0x14);
    if ((uVar5 & 0xffffffff) == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = func_0x82750b10(uVar5,piVar6);
    }
    piVar6[0x1e5] = (int)uVar3;
  }
  aiStack_90[1] = 0;
  aiStack_90[3] = 0;
  aiStack_90[2] = 2;
  aiStack_90[6] = 4;
  aiStack_90[8] = 5;
  aiStack_90[0] = 1;
  aiStack_90[4] = 3;
  aiStack_90[5] = 0;
  aiStack_90[7] = 0;
  uVar11 = 0;
  aiStack_90[9] = 0;
LAB_82c32558:
  iVar7 = (aiStack_90[uVar11 * 2] + 0x25e) * 4;
  if (*(int *)(iVar7 + iVar2) != 0) {
    if (uVar11 == 1) {
      iVar7 = func_0x8279d3b0(uVar3);
      if (iVar7 == 0) {
        uVar5 = func_0x8279dd90(0x74,1);
      }
      else {
        uVar5 = func_0x8279cf88(0x740);
      }
      if ((uVar5 & 0xffffffff) == 0) {
        uVar3 = 0;
      }
      else {
        uVar3 = func_0x82b5f510((double)(float)piVar6[0xde],uVar5,piVar6,0xffffffff820f2fa8,
                                *(undefined4 *)(iVar2 + 0x980),*(undefined4 *)(iVar2 + 0x944));
      }
      piVar6[0x1a6] = (int)uVar3;
      goto LAB_82c327a0;
    }
    if (uVar11 != 3) {
      if (uVar11 == 4) {
        uVar5 = func_0x82220188(0x730);
        if ((uVar5 & 0xffffffff) == 0) {
          uVar3 = 0;
          piVar6[0x1a9] = 0;
        }
        else {
          uVar3 = func_0x82b63130((double)(float)piVar6[0xde],uVar5,piVar6,
                                  *(undefined4 *)(iVar2 + 0x98c),*(undefined4 *)(iVar2 + 0x944));
          piVar6[0x1a9] = (int)uVar3;
        }
      }
      else {
        uVar5 = func_0x82220188(0x710);
        if ((uVar5 & 0xffffffff) == 0) {
          uVar3 = 0;
          piVar6[uVar11 + 0x1a5] = 0;
        }
        else {
          uVar3 = func_0x82b5f2d8((double)(float)piVar6[0xde],uVar5,piVar6,
                                  *(undefined4 *)(iVar7 + iVar2),
                                  *(undefined4 *)((aiStack_90[uVar11 * 2 + 1] + 0x251) * 4 + iVar2))
          ;
          piVar6[uVar11 + 0x1a5] = (int)uVar3;
        }
      }
      goto LAB_82c327a0;
    }
    uVar5 = 0;
    piVar10 = &DAT_82139ddc;
    do {
      if (*(int *)(iVar2 + 0x1c) == *piVar10) goto LAB_82c326fc;
      uVar5 = uVar5 + 4;
      piVar10 = piVar10 + 1;
    } while ((uVar5 & 0xffffffff) < 4);
    piVar10 = *(int **)(iVar2 + 0x988);
    lVar4 = 0;
    iVar7 = (**(code **)(*piVar10 + 0x24))(piVar10);
    if (0 < iVar7) {
      do {
        uVar3 = (**(code **)(*piVar10 + 0x28))(piVar10,lVar4);
        uVar3 = func_0x82f06e20(uVar3,0xffffffff82139de0);
        if ((int)uVar3 == 0) goto LAB_82c326fc;
        lVar4 = lVar4 + 1;
        iVar7 = (**(code **)(*piVar10 + 0x24))(piVar10);
      } while ((int)lVar4 < iVar7);
    }
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      uVar5 = func_0x8279dd90(0x79,1);
    }
    else {
      uVar5 = func_0x8279cf88(0x790);
    }
    if ((uVar5 & 0xffffffff) != 0) {
      uVar3 = func_0x82b5f690((double)(float)piVar6[0xde],uVar5,piVar6,0xffffffff820f2fb0,
                              *(undefined4 *)(iVar2 + 0x988),*(undefined4 *)(iVar2 + 0x944));
      piVar6[0x1a8] = (int)uVar3;
      goto LAB_82c327a0;
    }
    goto LAB_82c32744;
  }
  goto LAB_82c327a0;
LAB_82c326fc:
  iVar7 = func_0x8279d3b0(uVar3);
  if (iVar7 == 0) {
    uVar5 = func_0x8279dd90(0x71,1);
  }
  else {
    uVar5 = func_0x8279cf88(0x710);
  }
  if ((uVar5 & 0xffffffff) == 0) {
LAB_82c32744:
    uVar3 = 0;
    piVar6[0x1a8] = 0;
  }
  else {
    uVar3 = func_0x82b5f2d8((double)(float)piVar6[0xde],uVar5,piVar6,*(undefined4 *)(iVar2 + 0x988),
                            *(undefined4 *)(iVar2 + 0x944));
    piVar6[0x1a8] = (int)uVar3;
  }
LAB_82c327a0:
  uVar11 = uVar11 + 1;
  if (4 < uVar11) goto code_r0x82c327b0;
  goto LAB_82c32558;
code_r0x82c327b0:
  aiStack_b0[1] = 3;
  aiStack_b0[0] = 0;
  iVar7 = 0;
  uVar11 = 0;
  piVar10 = aiStack_b0;
  do {
    piVar1 = *(int **)((*piVar10 + 0x25e) * 4 + iVar2);
    if (piVar1 != (int *)0x0) {
      lVar4 = 0;
      iVar9 = (**(code **)(*piVar1 + 0x24))(piVar1);
      if (0 < iVar9) {
        do {
          uVar3 = (**(code **)(*piVar1 + 0x28))(piVar1,lVar4);
          iVar9 = func_0x82248750(uVar3,0xffffffff82001984);
          if ((iVar9 == 0) || (iVar9 = func_0x82248750(uVar3,0xffffffff82139dd0), iVar9 == 0)) {
            iVar7 = 1;
            break;
          }
          lVar4 = lVar4 + 1;
          iVar9 = (**(code **)(*piVar1 + 0x24))(piVar1);
        } while ((int)lVar4 < iVar9);
      }
      iVar9 = (**(code **)(*piVar1 + 0x24))(piVar1);
      if ((int)lVar4 != iVar9) break;
    }
    uVar11 = uVar11 + 1;
    piVar10 = piVar10 + 1;
  } while (uVar11 < 2);
  piVar6[0x339] = iVar7;
  if (piVar6[0x1a5] != 0) {
    *(undefined4 *)(piVar6[0x1a5] + 0x48c) = 1;
  }
  if (piVar6[0x1a6] != 0) {
    *(undefined4 *)(piVar6[0x1a6] + 0x48c) = 1;
  }
  if (piVar6[0x1a7] != 0) {
    *(undefined4 *)(piVar6[0x1a7] + 0x48c) = 1;
  }
  func_0x82c2fd88(piVar6);
  FUN_82efc938();
  return;
}

