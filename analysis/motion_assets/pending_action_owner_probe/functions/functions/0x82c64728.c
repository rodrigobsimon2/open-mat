// rea decompile_all
// name: FUN_82c64728
// address: 0x82c64728
// body: available
// range: 0x82c64728-0x82c64bef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62109bd6809abf6b59ac4a535f3bf349d0a28f4992ec69a528b65b70299375fe
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c64bec to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/pending_action_owner_probe/seeds.tsv (sha256 efeb2dc18eec61b843d3c97ba071e6065cceeb97edfd62d844b5c7cd32334283: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c64728(undefined8 param_1,int param_2,int *param_3)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  char cVar10;
  int *piVar11;
  uint uVar12;
  int *piVar13;
  int *piVar14;
  uint uVar15;
  uint uVar16;
  int iVar17;
  int iVar18;
  undefined1 *puVar19;
  double dVar20;
  int local_100 [4];
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  float local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  float local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  
  iVar7 = FUN_82efc8d4();
  if (*(int *)(iVar7 + 0x6c38) != 0) {
    iVar17 = *(int *)(iVar7 + 0x6c60);
    if (iVar17 != -1) {
      if ((iVar17 < 0) || (9 < iVar17)) {
        iVar7 = 0;
      }
      else {
        iVar7 = *(int *)((iVar17 + 0x5f) * 4 + DAT_83574a08);
      }
    }
    dVar20 = 0.0;
    iVar18 = 0;
    iVar17 = 0x17c;
    do {
      if ((((-1 < iVar18) && (iVar18 < 10)) && (iVar4 = *(int *)(iVar17 + DAT_83574a08), iVar4 != 0)
          ) && ((iVar4 != iVar7 && (*(int *)(iVar4 + 0x6c60) == *(int *)(iVar7 + 0x664))))) {
        if (param_2 == 2) {
          func_0x82c644b0(iVar4,0);
          if ((*(int *)(iVar4 + 0x6ee4) != 0) && (*(int *)(*(int *)(iVar4 + 0x6ee4) + 0x4dc) == 0))
          {
            *(undefined4 *)(iVar4 + 0x6e80) = 1;
            *(undefined4 *)(iVar4 + 0x6e84) = 1;
            *(undefined4 *)(iVar4 + 0x6e88) = *(undefined4 *)(iVar4 + 0x594);
          }
          *(undefined4 *)(iVar4 + 0x3db8) = 1;
        }
        else if (param_2 == 0x40) {
          bVar1 = false;
          iVar8 = func_0x822c2840(iVar4);
          iVar9 = func_0x82b95fa0();
          if ((iVar9 != 0) ||
             ((iVar8 != 0 &&
              ((((sVar2 = *(short *)(iVar8 + 4), sVar2 == 3 && (*(short *)(iVar8 + 6) != 0x12)) ||
                ((*(short *)(iVar8 + 8) == 0x1fe ||
                 (((sVar3 = *(short *)(iVar8 + 10), sVar3 == 400 || (sVar3 == 0x25f)) ||
                  (sVar3 == 0x26b)))))) ||
               (((*(short *)(iVar8 + 8) == 0x206 || (sVar2 == 0xd)) ||
                ((sVar3 == 0x1fb || (((sVar2 == 4 || (sVar2 == 0x195)) || (sVar2 == 0xc))))))))))))
          {
            bVar1 = true;
          }
          if ((*(int *)(iVar7 + 0x53a8) == 0) && (*(int *)(iVar7 + 0x5470) == 0)) {
            if (bVar1) {
              puVar19 = (undefined1 *)(iVar4 + 0x65f0);
              cVar10 = func_0x82904660(puVar19);
              if (cVar10 == '\0') goto LAB_82c64930;
            }
            else {
LAB_82c64930:
              iVar8 = *param_3;
              if ((((iVar8 == 0x31126) || (iVar8 == 0x31127)) || (iVar8 == 0x31128)) ||
                 (iVar8 == 0x31129)) {
                local_e0 = (float)dVar20;
                local_f0 = 0;
                local_d4 = (float)dVar20;
                local_ec = 0;
                local_e8 = 0;
                puVar19 = &stack0x00000000 + -0xf0;
                local_e4 = 0xffffffff;
                local_dc = 0;
                local_d8 = 0;
                local_d0 = 8;
                local_cc = 1;
                local_c8 = 0;
                local_c4 = 0xffffffff;
                local_c0 = 0;
                local_bc = 0;
                local_b8 = 0;
                local_b4 = 0xffffffff;
                local_b0 = 0xffffffff;
                local_ac = 0xffffffff;
                local_a8 = 0;
                local_a4 = 0;
              }
              else {
                puVar19 = (undefined1 *)(iVar4 + 0x6130);
              }
            }
            FUN_82efcac0(iVar4 + 0x65a0,puVar19,0x50);
          }
        }
        *(undefined4 *)(iVar4 + 0x6c60) = 0xffffffff;
        *(undefined4 *)(iVar4 + 0x6c3c) = 0xffffffff;
        *(undefined4 *)(iVar4 + 0x6c38) = 0;
        *(undefined4 *)(iVar4 + 0x3dc8) = 0;
        if (*(int *)(iVar4 + 0x6ee4) != 0) {
          *(undefined1 *)(*(int *)(iVar4 + 0x6ee4) + 0x4d0) = 0;
          if (*(char *)(*(int *)(iVar4 + 0x6ee4) + 0x4d1) == '\0') {
            *(char *)(*(int *)(iVar4 + 0x6ee4) + 0x4d1) = (char)param_2;
          }
        }
        uVar15 = 0;
        piVar13 = (int *)(iVar4 + 0x3d38);
        do {
          if (*piVar13 == -1) {
            *(undefined4 *)((uVar15 + 0xf4e) * 4 + iVar4) = *(undefined4 *)(iVar7 + 0x664);
            break;
          }
          uVar15 = uVar15 + 1;
          piVar13 = piVar13 + 1;
        } while (uVar15 < 9);
        uVar15 = 0;
        piVar13 = (int *)(iVar7 + 0x3d38);
        do {
          if (*piVar13 == -1) {
            *(int *)((uVar15 + 0xf4e) * 4 + iVar7) = iVar18;
            break;
          }
          uVar15 = uVar15 + 1;
          piVar13 = piVar13 + 1;
        } while (uVar15 < 9);
        *(undefined4 *)(iVar4 + 0x391c) = 1;
        *(undefined4 *)(iVar4 + 0x2e84) = 0;
        *(undefined4 *)(iVar4 + 0x2e8c) = 0xffffffff;
        if (*(int *)(iVar4 + 0x668c) == 3) {
          *(undefined4 *)(iVar4 + 0x668c) = 0;
        }
      }
      iVar17 = iVar17 + 4;
      iVar18 = iVar18 + 1;
    } while (iVar17 < 0x1a4);
    piVar13 = (int *)(iVar7 + 0x3d38);
    uVar15 = 1;
    do {
      uVar5 = uVar15;
      piVar6 = piVar13;
      if (*piVar13 < 0) break;
      for (; uVar5 < 9; uVar5 = uVar5 + 1) {
        iVar17 = piVar6[1];
        if (iVar17 < 0) break;
        local_100[0] = *piVar13;
        uVar12 = 0;
        piVar11 = (int *)(&stack0x00000000 + -0x100);
        do {
          iVar18 = *piVar11;
          if ((iVar18 < 0) || (9 < iVar18)) {
            iVar18 = 0;
          }
          else {
            iVar18 = *(int *)((iVar18 + 0x5f) * 4 + DAT_83574a08);
          }
          if (iVar18 != 0) {
            uVar16 = 0;
            piVar14 = (int *)(iVar18 + 0x3d38);
            do {
              if (*piVar14 < 0) {
                *(undefined4 *)((uVar16 + 0xf4e) * 4 + iVar18) =
                     *(undefined4 *)((int)local_100 + ((uVar12 - 1) * 4 & 4));
                break;
              }
              uVar16 = uVar16 + 1;
              piVar14 = piVar14 + 1;
            } while (uVar16 < 9);
          }
          uVar12 = uVar12 + 1;
          piVar11 = piVar11 + 1;
        } while (uVar12 < 2);
        local_100[1] = iVar17;
        piVar6 = piVar6 + 1;
      }
      piVar13 = piVar13 + 1;
      bVar1 = uVar15 < 9;
      uVar15 = uVar15 + 1;
    } while (bVar1);
    if (param_2 == 2) {
      func_0x82c644b0(iVar7,0);
      if ((*(int *)(iVar7 + 0x6ee4) != 0) && (*(int *)(*(int *)(iVar7 + 0x6ee4) + 0x4dc) == 0)) {
        *(undefined4 *)(iVar7 + 0x6e80) = 1;
        *(undefined4 *)(iVar7 + 0x6e84) = 1;
        *(undefined4 *)(iVar7 + 0x6e88) = *(undefined4 *)(iVar7 + 0x594);
      }
    }
    *(undefined4 *)(iVar7 + 0x6c3c) = 0xffffffff;
    *(undefined4 *)(iVar7 + 0x6c38) = 0;
    *(undefined4 *)(iVar7 + 0x3dc8) = 0;
    if (*(int *)(iVar7 + 0x6ee4) != 0) {
      *(undefined1 *)(*(int *)(iVar7 + 0x6ee4) + 0x4d0) = 0;
    }
    *(undefined4 *)(iVar7 + 0x391c) = 1;
    if (*(int *)(iVar7 + 0x668c) == 3) {
      *(undefined4 *)(iVar7 + 0x668c) = 0;
    }
  }
  FUN_82efc924();
  return;
}

