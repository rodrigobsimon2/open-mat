// rea decompile_all
// name: FUN_82b7d290
// address: 0x82b7d290
// body: available
// range: 0x82b7d290-0x82b7da57 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82b7da54 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b7d290(void)

{
  float fVar1;
  float *pfVar2;
  undefined8 in_r0;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  ulonglong uVar3;
  int iVar8;
  undefined1 *puVar9;
  undefined8 *puVar10;
  undefined8 uVar11;
  longlong lVar12;
  undefined4 *puVar13;
  undefined4 *puVar14;
  uint uVar15;
  int *piVar16;
  uint uVar17;
  int *piVar18;
  int *piVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  undefined1 in_vs32 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar27 [16];
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  int local_1a0;
  undefined2 local_19c;
  undefined2 local_19a;
  int local_198 [6];
  float local_180;
  float fStack_17c;
  float local_178;
  float fStack_174;
  float local_170 [4];
  float local_160;
  float fStack_15c;
  float local_158;
  float fStack_154;
  int local_150;
  int iStack_14c;
  int local_148;
  float fStack_144;
  float local_140;
  undefined4 uStack_13c;
  undefined8 local_138;
  int local_130 [8];
  float local_110 [4];
  undefined1 auStack_100 [16];
  undefined1 auStack_f0 [16];
  undefined1 auStack_e0 [224];
  
  FUN_82efc8d0();
  iVar4 = FUN_82efd1ac();
  iVar5 = 0;
  if (*(int *)(iVar4 + 0x3aa4) != 0) {
    iVar5 = (**(code **)(**(int **)(iVar4 + 0x3aa4) + 0x1c))();
  }
  if ((DAT_83532818 != 0) && ((*(int *)(iVar4 + 0x3df0) == 0 || (iVar5 != 0)))) {
    piVar18 = (int *)(iVar4 + 0x17c);
    if (((*(int *)(iVar4 + 0x17c) != 0) && (*(int *)(*(int *)(iVar4 + 0x17c) + 0x3954) != 0)) ||
       ((*(int *)(iVar4 + 0x180) != 0 && (*(int *)(*(int *)(iVar4 + 0x180) + 0x3954) != 0)))) {
      func_0x82cf2540(DAT_83532818,0,1);
    }
    lVar12 = 0;
    puVar14 = (undefined4 *)(iVar4 + 600);
    uVar15 = 0;
    dVar24 = 1.0;
    do {
      if ((((-1 < (int)lVar12) && ((int)lVar12 < 10)) &&
          (piVar16 = (int *)*piVar18, piVar16 != (int *)0x0)) &&
         (iVar5 = piVar16[0x2ed], iVar5 != 0)) {
        if ((*(int *)(iVar5 + 0xb0) == 1) && (iVar6 = func_0x827d6608(puVar14[-1]), iVar6 == 0)) {
          local_180 = *(float *)(iVar5 + 0xb4);
          fStack_17c = *(float *)(iVar5 + 0xb8);
          local_178 = *(float *)(iVar5 + 0xbc);
          local_198[0] = 7;
          local_198[1] = 8;
          fStack_174 = (float)dVar24;
          func_0x8228df78(&local_150,piVar16,0xc);
          uVar7 = FUN_82cf2cf0(DAT_83532818,CONCAT44(local_150,iStack_14c),
                               CONCAT44(local_148,fStack_144),CONCAT44(local_180,fStack_17c),
                               CONCAT44(local_178,fStack_174),
                               *(undefined4 *)((int)local_198 + uVar15));
          puVar14[-1] = uVar7;
        }
        if ((*(int *)(iVar5 + 0xc4) == 1) && (iVar6 = func_0x827d6608(*puVar14), iVar6 == 0)) {
          local_160 = *(float *)(iVar5 + 200);
          fStack_15c = *(float *)(iVar5 + 0xcc);
          local_158 = *(float *)(iVar5 + 0xd0);
          local_198[2] = 9;
          local_198[3] = 10;
          fStack_154 = (float)dVar24;
          func_0x8228df78(&local_140,piVar16,0xd);
          uVar7 = FUN_82cf2cf0(DAT_83532818,CONCAT44(local_140,uStack_13c),local_138,
                               CONCAT44(local_160,fStack_15c),CONCAT44(local_158,fStack_154),
                               *(undefined4 *)((int)local_198 + uVar15 + 8));
          *puVar14 = uVar7;
        }
        local_170[1] = 4.2039e-45;
        local_170[0] = 2.8026e-45;
        if (((piVar16[0x3e6] == 7) && (iVar5 = func_0x82cf2580(DAT_83532818,0), iVar5 == 0)) &&
           (iVar5 = func_0x82cf2580(DAT_83532818,1), iVar5 == 0)) {
          func_0x82cf2540(DAT_83532818,*(undefined4 *)((int)local_170 + uVar15),0);
        }
        else {
          uVar7 = *(undefined4 *)((int)local_170 + uVar15);
          iVar5 = func_0x82cf2580(DAT_83532818,uVar7);
          if ((iVar5 == 0) &&
             (uVar3 = (**(code **)(*piVar16 + 300))(piVar16), (uVar3 & 0xffffffff) != 0)) {
            uVar17 = 0;
            local_1a0 = 0x1000a;
            piVar19 = &local_1a0;
            local_19c = 0xb;
            local_19a = 0xc;
            do {
              iVar5 = func_0x82d62e88(uVar3,2,0,*(undefined2 *)piVar19);
              if (iVar5 != 0) {
                iVar5 = (**(code **)(*piVar16 + 8))(piVar16,piVar16[0x166]);
                FUN_82cf2f90(DAT_83532818,*(undefined8 *)(iVar5 + 0x30),
                             *(undefined8 *)(iVar5 + 0x38),lVar12);
                func_0x82cf2540(DAT_83532818,uVar7,1);
                func_0x82cf2540(DAT_83532818,0,0);
                func_0x82cf2540(DAT_83532818,1,0);
                break;
              }
              uVar17 = uVar17 + 1;
              piVar19 = (int *)((int)piVar19 + 2);
            } while (uVar17 < 4);
          }
        }
      }
      iVar5 = DAT_833dfa84;
      uVar15 = uVar15 + 4;
      lVar12 = lVar12 + 1;
      puVar14 = puVar14 + 6;
      piVar18 = piVar18 + 1;
    } while (uVar15 < 8);
    if (DAT_833dfa84 != 0) {
      puVar14 = (undefined4 *)(iVar4 + 0x17c);
      if (*(uint *)(iVar4 + 0x17c) == 0) {
        local_1a0 = 0;
      }
      else {
        local_1a0 = func_0x82b6dfa8((ulonglong)*(uint *)(iVar4 + 0x17c) + 0x563e);
      }
      if (*(uint *)(iVar4 + 0x180) == 0) {
        iVar6 = 0;
      }
      else {
        iVar6 = func_0x82b6dfa8((ulonglong)*(uint *)(iVar4 + 0x180) + 0x563e);
      }
      local_130[0] = 7;
      local_130[4] = 0xc;
      local_130[1] = 0x16;
      local_130[2] = 0x17;
      local_130[3] = 2;
      dVar22 = 3.0;
      dVar20 = 1.7000000476837158;
      lVar12 = 0;
      dVar23 = 2.0;
      local_130[5] = 0xd;
      dVar26 = 0.0;
      dVar21 = 1.5;
      puVar13 = (undefined4 *)(iVar4 + 0x264);
      uVar15 = 0;
      do {
        if (((int)lVar12 < 0) || (9 < (int)lVar12)) {
          piVar18 = (int *)0x0;
        }
        else {
          piVar18 = (int *)*puVar14;
        }
        if ((piVar18 != (int *)0x0) && (iVar4 = piVar18[0x2ed], iVar4 != 0)) {
          piVar16 = (int *)(iVar4 + 0x60);
          if (((*(int *)(iVar4 + 0x9c) == 8) || (*piVar16 == 8)) &&
             ((((local_1a0 == 0 && (iVar6 == 0)) &&
               (iVar8 = FUN_827d2aa0(iVar5,*puVar13), iVar8 == 0)) && (piVar18[0xe93] != 0)))) {
            if (*(int *)(iVar4 + 0x9c) == 8) {
              local_170[0] = *(float *)(iVar4 + 0xa0);
              uVar11 = 2;
              local_170[1] = *(float *)(iVar4 + 0xa4);
              puVar9 = auStack_100;
              local_170[2] = *(float *)(iVar4 + 0xa8);
            }
            else {
              local_170[0] = *(float *)(iVar4 + 100);
              uVar11 = 7;
              local_170[1] = *(float *)(iVar4 + 0x68);
              puVar9 = auStack_e0;
              local_170[2] = *(float *)(iVar4 + 0x6c);
            }
            func_0x8228df78(puVar9,piVar18,uVar11);
            local_170[3] = (float)dVar24;
            auVar27 = vectorSplatImmediateSignedWord128(1);
            vectorSplatImmediateSignedWord128(0);
            altv207_13(in_vs32,in_vs43);
            fVar1 = in_register_000103f0 * in_register_000103f0 +
                    in_register_000103f4 * in_register_000103f4 +
                    in_register_000103f8 * in_register_000103f8;
            auVar27 = vectorConvertFromSignedFixedPoint128(auVar27,1);
            in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
            in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
            in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
            pfVar2 = (float *)((int)&local_140 + (int)in_r0 & 0xfffffff0);
            *pfVar2 = fVar1 * auVar27._0_4_;
            pfVar2[1] = fVar1 * auVar27._4_4_;
            pfVar2[2] = fVar1 * auVar27._8_4_;
            pfVar2[3] = fVar1 * auVar27._12_4_;
            dVar25 = (double)local_140;
            if (dVar21 < dVar25) {
              puVar10 = (undefined8 *)func_0x8228df78(auStack_f0,piVar18,2);
              fStack_15c = (float)dVar26;
              local_160 = (float)dVar26;
              local_158 = (float)dVar26;
              local_198[2] = 0xd;
              fStack_154 = (float)dVar24;
              local_198[3] = 0xe;
              uVar7 = *(undefined4 *)((int)local_198 + uVar15 + 8);
              FUN_827d2868(iVar5,*puVar10,puVar10[1],CONCAT44(local_160,fStack_15c),
                           CONCAT44(local_158,fStack_154),0xffffffffffffffff,uVar7,0);
              if (dVar25 <= dVar23) {
                if ((dVar25 <= dVar20) || (dVar23 < dVar25)) {
                  uVar11 = 0x4bd70b03;
                }
                else {
                  uVar11 = 0x21d48adb;
                }
              }
              else {
                uVar11 = 0xb324057;
              }
              uVar7 = FUN_827d26f8(iVar5,uVar11,uVar7);
              *puVar13 = uVar7;
              piVar18[0xe93] = 0;
            }
          }
          uVar17 = 0;
          do {
            if (*piVar16 == 2) {
              iVar4 = FUN_827d2aa0(iVar5,puVar13[-1]);
              if (iVar4 == 0) {
                local_150 = piVar16[1];
                iStack_14c = piVar16[2];
                auVar27 = vectorSplatImmediateSignedWord128(1);
                local_148 = piVar16[3];
                vectorSplatImmediateSignedWord128(0);
                fStack_144 = (float)dVar24;
                auVar27 = vectorConvertFromSignedFixedPoint128(auVar27,1);
                altv207_13(in_vs32,in_vs43);
                fVar1 = in_register_000103f0 * in_register_000103f0 +
                        in_register_000103f4 * in_register_000103f4 +
                        in_register_000103f8 * in_register_000103f8;
                in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs42);
                in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
                in_vs44 = vectorConditionalSelect(in_vs32,in_vs45,in_vs41);
                pfVar2 = (float *)((int)local_110 + (int)in_r0 & 0xfffffff0);
                *pfVar2 = fVar1 * auVar27._0_4_;
                pfVar2[1] = fVar1 * auVar27._4_4_;
                pfVar2[2] = fVar1 * auVar27._8_4_;
                pfVar2[3] = fVar1 * auVar27._12_4_;
                dVar25 = (double)local_110[0];
                if (dVar24 < dVar25) {
                  iVar8 = (**(code **)(*piVar18 + 8))(piVar18,piVar18[local_130[uVar17] + 0x164]);
                  fStack_17c = (float)dVar26;
                  local_178 = (float)dVar26;
                  local_180 = (float)dVar26;
                  fStack_174 = (float)dVar24;
                  local_198[0] = 0x11;
                  local_198[1] = 0x12;
                  iVar4 = *(int *)((int)local_198 + uVar15);
                  FUN_827d2868(iVar5,*(undefined8 *)(iVar8 + 0x30),*(undefined8 *)(iVar8 + 0x38),
                               CONCAT44(local_180,fStack_17c),CONCAT44(local_178,fStack_174),
                               0xffffffffffffffff,iVar4 + uVar17,0);
                  if (dVar25 <= dVar22) {
                    if ((dVar25 <= dVar23) || (dVar22 < dVar25)) {
                      uVar7 = FUN_827d26f8(iVar5,0x2b12b567,iVar4);
                      puVar13[-1] = uVar7;
                      func_0x827d90d8((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,lVar12);
                    }
                    else {
                      uVar7 = FUN_827d26f8(iVar5,0x11104def,iVar4);
                      puVar13[-1] = uVar7;
                      func_0x827d9140((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,lVar12);
                    }
                  }
                  else {
                    uVar7 = FUN_827d26f8(iVar5,0xffffffff834c83a3,iVar4);
                    puVar13[-1] = uVar7;
                    func_0x827d91a8((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,lVar12);
                  }
                }
              }
              break;
            }
            uVar17 = uVar17 + 1;
            piVar16 = piVar16 + 5;
          } while (uVar17 < 6);
        }
        uVar15 = uVar15 + 4;
        lVar12 = lVar12 + 1;
        puVar13 = puVar13 + 6;
        puVar14 = puVar14 + 1;
      } while (uVar15 < 8);
    }
  }
  FUN_82efd1f8();
  FUN_82efc920();
  return;
}

