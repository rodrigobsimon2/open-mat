// rea decompile_all
// name: FUN_82cf88c8
// address: 0x82cf88c8
// body: available
// range: 0x82cf88c8-0x82cf9267 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c97e1aba3cbb9bc182d7d643536dda0225bc998f9c5fb49a9de91c362b9d3cb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cf8a04 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cf8fb8 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cf923c to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82cf9264 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdms_probe/seeds.tsv (sha256 16592469dc2eb7dcaaa351b94cecc9fc36f71c912a03b37cb8824b0fd8a4ff4d: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf88c8(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  bool bVar1;
  short sVar2;
  uint uVar3;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  longlong lVar4;
  int iVar10;
  int iVar11;
  undefined8 uVar12;
  undefined4 *puVar13;
  int iVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined2 local_144;
  ushort uStack_142;
  uint local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined2 local_114;
  ushort uStack_112;
  uint local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f0 [60];
  
  iVar5 = FUN_82efc8e8();
  if (*(int **)(iVar5 + 0x128) == (int *)0x0) goto LAB_82cf8a00;
  iVar6 = (**(code **)(**(int **)(iVar5 + 0x128) + 0xbc))();
  if ((iVar6 < 0) || (9 < iVar6)) {
    iVar6 = 0;
LAB_82cf8940:
    iVar7 = 0;
  }
  else {
    iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
    if (iVar6 == 0) goto LAB_82cf8940;
    iVar7 = func_0x82c8be68(iVar6);
    iVar7 = *(int *)(iVar7 + 0x130);
  }
  if (((DAT_83574a68 == 0) || (iVar10 = *(int *)(*(int *)(iVar5 + 0x128) + 0x664), iVar10 < 0)) ||
     (1 < iVar10)) {
    iVar10 = 0;
  }
  else {
    iVar10 = *(int *)((iVar10 + 1) * 4 + DAT_83574a68);
  }
  uVar15 = 0xffffffffffffffff;
  iVar14 = (int)param_2;
  if ((param_2 & 0xffffffff) < 8) {
    bVar1 = iVar14 != 0;
    if (param_2 == 1 && bVar1) {
      uVar16 = 0xd2;
      uVar15 = 0xd3;
      if (*(int *)(iVar5 + 0x1f8) != 5) {
        iVar11 = *(int *)(iVar5 + 0x128);
        *(undefined4 *)(iVar11 + 0x2d78) = 0;
        *(undefined4 *)(iVar11 + 0x2d7c) = 0;
        *(undefined4 *)(iVar11 + 0x2d80) = 0;
        *(undefined4 *)(iVar11 + 0x2d84) = 0;
        *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x2d78) =
             *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0xf20);
        if (iVar6 != 0) {
          *(undefined4 *)(iVar6 + 0x2d78) = 0;
          *(undefined4 *)(iVar6 + 0x2d7c) = 0;
          *(undefined4 *)(iVar6 + 0x2d80) = 0;
          *(undefined4 *)(iVar6 + 0x2d84) = 0;
          *(undefined4 *)(iVar6 + 0x2d78) = *(undefined4 *)(iVar6 + 0xf20);
        }
      }
      if (iVar10 != 0) {
        *(undefined4 *)(iVar10 + 0x3aec) = 1;
      }
      if (DAT_8353280c != 0) {
        func_0x82ce6ec0(DAT_8353280c,0x2f);
      }
    }
    else {
      if (param_2 == 2 && bVar1) {
        *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x2d7c) =
             *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0xf20);
        if (iVar6 != 0) {
          *(undefined4 *)(iVar6 + 0x2d7c) = *(undefined4 *)(iVar6 + 0xf20);
        }
        iVar6 = DAT_8344ac98;
        if (DAT_8344ac98 == 0) goto LAB_82cf921c;
        func_0x82cf3e40(DAT_8344ac98,*(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664));
        iVar10 = iVar5 + 0x158;
        iVar7 = FUN_82b994e8(*(undefined4 *)(iVar5 + 0x128),iVar10);
        if (iVar7 != 0) {
          if (*(undefined4 **)(iVar7 + 0x14) != (undefined4 *)0x0) {
            func_0x82b93cf8(iVar6,*(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664),
                            **(undefined4 **)(iVar7 + 0x14));
          }
          if ((*(int *)(iVar7 + 0x14) != 0) &&
             ((*(uint *)(*(int *)(iVar7 + 0x14) + 0x1c) & 0x100) != 0)) {
            func_0x82b88300(DAT_8344ac98,*(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664));
          }
        }
        iVar11 = func_0x822c1278(*(undefined4 *)(iVar5 + 0x128),iVar10);
        iVar8 = FUN_82b7ac40();
        if (iVar8 == 0) {
          if (iVar11 != 0) {
            sVar2 = *(short *)(iVar11 + 2);
            if ((sVar2 == 6) || (sVar2 == 7)) {
              uVar15 = 1;
            }
            else {
              if ((sVar2 != 8) && (sVar2 != 9)) goto LAB_82cf90cc;
              uVar15 = 2;
            }
            goto LAB_82cf90c4;
          }
        }
        else {
          uVar15 = 0;
LAB_82cf90c4:
          func_0x82cf3ea8(iVar6,uVar15);
        }
LAB_82cf90cc:
        iVar6 = DAT_835329a0;
        if (DAT_835329a0 != 0) {
          puVar13 = &local_118;
          local_118 = 0;
          lVar4 = 8;
          do {
            puVar13 = puVar13 + 1;
            *puVar13 = 0;
            lVar4 = lVar4 + -1;
          } while (lVar4 != 0);
          local_120 = 0x13;
          local_11c = *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664);
          if ((iVar7 != 0) && (*(undefined4 **)(iVar7 + 0x14) != (undefined4 *)0x0)) {
            local_118 = **(undefined4 **)(iVar7 + 0x14);
          }
          iVar7 = *(int *)(iVar5 + 0x1f8);
          uStack_112 = 0;
          local_110 = 0;
          local_10c = 0;
          local_108 = 0;
          local_104 = 0;
          local_100 = 0;
          local_fc = 0;
          local_f8 = 0;
          if (((iVar7 - 1U < 7) && (iVar7 != 1)) && (iVar7 != 2)) {
            if (iVar7 == 3) {
              local_114 = 1;
            }
            else if (iVar7 == 4) {
              local_114 = 2;
            }
            else if (iVar7 == 5) {
              local_114 = 3;
            }
            else if (iVar7 == 6) {
              local_114 = 4;
            }
            else {
              local_114 = 5;
            }
          }
          else {
            local_114 = 0;
          }
          iVar7 = FUN_82b994e8(*(int *)(iVar5 + 0x128),iVar10);
          if ((iVar7 != 0) && (*(int *)(iVar7 + 0x14) != 0)) {
            uVar3 = *(uint *)(*(int *)(iVar7 + 0x14) + 0x3c);
            if ((uVar3 & 0xfc000000) == 0x10000000) {
              uStack_112 = (ushort)(uVar3 >> 0x14) & 0x3f;
            }
            local_110 = (*(uint *)(*(int *)(iVar7 + 0x14) + 0x1c) & 0x100) << 0x17 |
                        local_110 & 0x7fffffff;
          }
          func_0x82d53c70(iVar6,&local_120);
        }
LAB_82cf921c:
        func_0x82cf74a8(iVar5,1,1);
        func_0x82cf3cf0(iVar5);
        *(int *)(iVar5 + 300) = iVar14;
        FUN_82efc938();
        return;
      }
      if ((param_2 == 3 && bVar1) || (param_2 == 4 && bVar1)) {
        *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x2d7c) =
             *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0xf20);
        if (iVar6 != 0) {
          *(undefined4 *)(iVar6 + 0x2d7c) = *(undefined4 *)(iVar6 + 0xf20);
        }
        if (iVar10 != 0) {
          if (*(int *)(iVar5 + 300) == 1) {
            *(undefined4 *)(iVar10 + 0x3af8) = 1;
          }
          else if (*(int *)(iVar5 + 300) == 0) {
            *(undefined4 *)(iVar10 + 0x3af0) = 1;
          }
        }
        iVar11 = iVar5 + 0x158;
        iVar10 = FUN_82b994e8(*(undefined4 *)(iVar5 + 0x128),iVar11);
        iVar7 = DAT_8344ac98;
        if (DAT_8344ac98 != 0) {
          uVar15 = (**(code **)(**(int **)(iVar5 + 0x128) + 0xbc))();
          func_0x82b93ea8(iVar7,uVar15);
          if (((iVar10 != 0) && (*(int *)(iVar10 + 0x14) != 0)) &&
             ((*(uint *)(*(int *)(iVar10 + 0x14) + 0x1c) & 0x100) != 0)) {
            func_0x82b88300(DAT_8344ac98,*(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664));
          }
          iVar8 = func_0x822c1278(*(undefined4 *)(iVar5 + 0x128),iVar11);
          iVar9 = FUN_82b7ac40();
          if (iVar9 == 0) {
            if (iVar8 == 0) goto LAB_82cf8d98;
            sVar2 = *(short *)(iVar8 + 2);
            if ((sVar2 == 6) || (sVar2 == 7)) {
              uVar15 = 1;
            }
            else {
              if ((sVar2 != 8) && (sVar2 != 9)) goto LAB_82cf8d98;
              uVar15 = 2;
            }
          }
          else {
            uVar15 = 0;
          }
          func_0x82cf3ea8(iVar7,uVar15);
        }
LAB_82cf8d98:
        iVar7 = DAT_835329a0;
        if (DAT_835329a0 != 0) {
          puVar13 = &local_148;
          local_148 = 0;
          lVar4 = 8;
          do {
            puVar13 = puVar13 + 1;
            *puVar13 = 0;
            lVar4 = lVar4 + -1;
          } while (lVar4 != 0);
          local_150 = 0x14;
          local_14c = *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664);
          if ((iVar10 != 0) && (*(undefined4 **)(iVar10 + 0x14) != (undefined4 *)0x0)) {
            local_148 = **(undefined4 **)(iVar10 + 0x14);
          }
          iVar10 = *(int *)(iVar5 + 0x1f8);
          uStack_142 = 0;
          local_140 = 0;
          local_13c = 0;
          local_138 = 0;
          local_134 = 0;
          local_130 = 0;
          local_12c = 0;
          local_128 = 0;
          if (((iVar10 - 1U < 7) && (iVar10 != 1)) && (iVar10 != 2)) {
            if (iVar10 == 3) {
              local_144 = 1;
            }
            else if (iVar10 == 4) {
              local_144 = 2;
            }
            else if (iVar10 == 5) {
              local_144 = 3;
            }
            else if (iVar10 == 6) {
              local_144 = 4;
            }
            else {
              local_144 = 5;
            }
          }
          else {
            local_144 = 0;
          }
          iVar10 = FUN_82b994e8(*(int *)(iVar5 + 0x128),iVar11);
          if ((iVar10 != 0) && (*(int *)(iVar10 + 0x14) != 0)) {
            uVar3 = *(uint *)(*(int *)(iVar10 + 0x14) + 0x3c);
            if ((uVar3 & 0xfc000000) == 0x10000000) {
              uStack_142 = (ushort)(uVar3 >> 0x14) & 0x3f;
            }
            local_140 = (*(uint *)(*(int *)(iVar10 + 0x14) + 0x1c) & 0x100) << 0x17 |
                        local_140 & 0x7fffffff;
          }
          if ((((param_3 & 0xffffffff) != 0) && (iVar6 != 0)) &&
             ((iVar6 = FUN_82b994e8(iVar6,param_3), iVar6 != 0 &&
              (*(undefined4 **)(iVar6 + 0x14) != (undefined4 *)0x0)))) {
            local_13c = **(undefined4 **)(iVar6 + 0x14);
          }
          func_0x82d53c70(iVar7,&local_150);
        }
        func_0x82b3c8f8(local_f0);
        func_0x82b7fe80(local_f0);
        local_f0[0] = (**(code **)(**(int **)(iVar5 + 0x128) + 0xbc))();
        func_0x82b80278(DAT_83574a08,0x23,local_f0,1,0);
        uVar15 = func_0x82b33760();
        func_0x82b338b8(uVar15,2);
        uVar15 = func_0x82b9c8a8(*(undefined4 *)(iVar5 + 0x128),iVar11);
        uVar15 = func_0x82ccf5d8(uVar15,*(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664));
        lVar4 = func_0x82b33760();
        func_0x82cce158(lVar4 + 0x80,0,uVar15);
        func_0x82cf74a8(iVar5,0,1);
        func_0x82cf3cf0(iVar5);
        *(int *)(iVar5 + 300) = iVar14;
        FUN_82efc938();
        return;
      }
      if ((param_2 != 5 || !bVar1) && (param_2 != 6 || !bVar1)) {
        if (bVar1) {
          func_0x827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xa16fe4e,3);
          *(int *)(iVar5 + 300) = iVar14;
          FUN_82efc938();
          return;
        }
        uVar16 = 0x198;
        goto LAB_82cf89b4;
      }
      uVar16 = 0xd2;
      uVar15 = 0xd3;
      *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x2d7c) =
           *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0xf20);
      if (iVar6 != 0) {
        *(undefined4 *)(iVar6 + 0x2d7c) = *(undefined4 *)(iVar6 + 0xf20);
      }
      iVar11 = DAT_8344ac98;
      if ((DAT_8344ac98 != 0) && (*(int *)(iVar5 + 0x128) != 0)) {
        if (*(float *)(*(int *)(iVar5 + 0x128) + 0xf20) <= 0.0) {
          func_0x82b8a0c0(DAT_8344ac98);
        }
        iVar8 = FUN_82b994e8(*(undefined4 *)(iVar5 + 0x128),iVar5 + 0x158);
        if (((iVar8 != 0) && (*(int *)(iVar8 + 0x14) != 0)) &&
           ((*(uint *)(*(int *)(iVar8 + 0x14) + 0x1c) & 0x100) != 0)) {
          func_0x82b88300(DAT_8344ac98,*(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664));
        }
        iVar8 = func_0x822c1278(*(undefined4 *)(iVar5 + 0x128),iVar5 + 0x158);
        iVar9 = FUN_82b7ac40();
        if (iVar9 == 0) {
          if (iVar8 == 0) goto LAB_82cf8b9c;
          sVar2 = *(short *)(iVar8 + 2);
          if ((sVar2 == 6) || (sVar2 == 7)) {
            uVar12 = 1;
          }
          else {
            if ((sVar2 != 8) && (sVar2 != 9)) goto LAB_82cf8b9c;
            uVar12 = 2;
          }
        }
        else {
          uVar12 = 0;
        }
        func_0x82cf3ea8(iVar11,uVar12);
      }
LAB_82cf8b9c:
      if (((DAT_83574a08 != 0) && (*(int *)(DAT_83574a08 + 0x3a48) == 0)) &&
         (*(int *)(*(int *)(iVar5 + 0x128) + 0x39ec) == 0)) {
        uVar12 = func_0x82b33760();
        func_0x82b338b8(uVar12,2);
        uVar12 = func_0x82b9c8a8(*(undefined4 *)(iVar5 + 0x128),iVar5 + 0x158);
        uVar12 = func_0x82ccf5d8(uVar12,*(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664));
        lVar4 = func_0x82b33760();
        func_0x82cce158(lVar4 + 0x80,0,uVar12);
      }
      func_0x82b3c8f8(local_f0);
      func_0x82b7fe80(local_f0);
      local_f0[0] = (**(code **)(**(int **)(iVar5 + 0x128) + 0xbc))();
      func_0x82b80278(DAT_83574a08,0x22,local_f0,1,0);
      if (iVar10 != 0) {
        *(undefined4 *)(iVar10 + 0x3af4) = 1;
      }
      func_0x82cf74a8(iVar5,0,1);
      func_0x82cf3cf0(iVar5);
    }
LAB_82cf89b4:
    func_0x82b98eb0(*(undefined4 *)(iVar5 + 0x128),uVar16,0,0,0);
    if ((((int)uVar15 != -1) && (iVar7 == 0)) && (iVar6 != 0)) {
      func_0x82b98eb0(iVar6,uVar15,0,0,0);
    }
  }
  *(int *)(iVar5 + 300) = iVar14;
LAB_82cf8a00:
  FUN_82efc938();
  return;
}

