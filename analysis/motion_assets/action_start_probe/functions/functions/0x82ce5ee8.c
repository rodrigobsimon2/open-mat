// rea decompile_all
// name: FUN_82ce5ee8
// address: 0x82ce5ee8
// body: available
// range: 0x82ce5ee8-0x82ce645b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f9e449f45f1bf6a48c896e9ee782add0d5696af803c63becbc2ebd0dff84b838
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ce60cc to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ce6108 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ce62b8 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ce6458 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_start_probe/seeds.tsv (sha256 65ec5b98343352bc572fae4db2d2628c8aa18f1605fb9a2fc734f5bf25241171: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ce5ee8(void)

{
  int *piVar1;
  float *pfVar2;
  undefined4 *puVar3;
  float fVar4;
  bool bVar5;
  float fVar6;
  undefined4 uVar7;
  undefined8 in_r0;
  int *piVar8;
  int iVar9;
  undefined2 uVar13;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined8 uVar14;
  longlong lVar15;
  int iVar16;
  double dVar17;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs62 [16];
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  int local_d0 [4];
  longlong local_c0;
  undefined8 local_b8;
  undefined1 auStack_b0 [12];
  undefined4 local_a4;
  
  piVar8 = (int *)FUN_82efc8d0();
  iVar12 = 0x17c;
  iVar10 = 0;
  iVar16 = 0;
  bVar5 = false;
  iVar11 = 0;
  do {
    if ((-1 < iVar11) && (iVar11 < 10)) {
      piVar1 = *(int **)(iVar12 + DAT_83574a08);
      if (piVar1 != (int *)0x0) {
        iVar9 = (**(code **)(*piVar1 + 0xb8))(piVar1);
        if ((iVar9 == 0) &&
           ((piVar1[0x1b0e] == 0 || (iVar9 = func_0x82b9a478(piVar1,0), iVar9 == 0)))) {
          uVar13 = func_0x82c5d490(piVar1);
          uVar7 = DAT_83576fd8;
          local_d0[0] = 0;
          func_0x82edb008(DAT_83576fe8,local_d0,uVar13,piVar1,0);
          if ((local_d0[0] == 0x4e303000) ||
             ((local_d0[0] == 0x4e303100 || (local_d0[0] == 0x4e303200)))) {
            if (!bVar5) {
              bVar5 = true;
              goto LAB_82ce60ac;
            }
            local_d0[0] = 0x4e303100;
          }
          else if (local_d0[0] == 0x41303500) {
            local_d0[0] = 0x41303600;
          }
          if ((piVar1[0x1b0e] != 0) && (piVar8[5] != piVar1[0x199])) {
            iVar16 = 1;
          }
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            uVar14 = 0x3e;
          }
          else {
            uVar14 = 0x3a;
          }
          iVar10 = FUN_82edaa48(uVar7,10,uVar14,local_d0,0,0);
          iVar9 = (int)in_r0;
          if (piVar8[1] != local_d0[0]) {
            piVar8[1] = local_d0[0];
            iVar16 = 1;
          }
          if (*(int *)(DAT_83574a08 + 0x2f4) != 0) {
            iVar10 = 1;
            dVar17 = (double)func_0x82ee6b60();
            if ((0.0 <= dVar17) && ((double)(float)piVar8[3] != dVar17)) {
              piVar8[3] = (int)(float)dVar17;
              *piVar8 = 1;
              FUN_82efc920(iVar16);
              return;
            }
LAB_82ce6448:
            *piVar8 = iVar10;
            FUN_82efc920(iVar16);
            return;
          }
          if (iVar10 != 0) {
            if (iVar16 == 0) {
              if (*piVar8 != 0) {
                iVar11 = piVar1[0x199];
                if ((iVar11 < 0) || (9 < iVar11)) {
                  iVar11 = 0;
                }
                else {
                  iVar11 = *(int *)((iVar11 + 0x5f) * 4 + DAT_83574a08);
                }
                iVar12 = (**(code **)(*piVar1 + 0xbc))(piVar1);
                if ((iVar12 < 0) || (9 < iVar12)) {
                  iVar12 = 0;
                }
                else {
                  iVar12 = *(int *)((iVar12 + 0x5f) * 4 + DAT_83574a08);
                }
                if ((((iVar11 != 0) && (iVar12 != 0)) && (local_d0[0] == 0x41303500)) ||
                   (local_d0[0] == 0x41303600)) {
                  uVar14 = *(undefined8 *)(iVar12 + 0x58);
                  lVar15 = *(longlong *)(iVar12 + 0x50);
                  altv207_13(in_vs32,in_vs39);
                  altv207_13(in_vs62,in_vs37);
                  local_b8._4_4_ = (undefined4)uVar14;
                  pfVar2 = (float *)((uint)(auStack_b0 + iVar9) & 0xfffffff0);
                  *pfVar2 = in_register_000103f0 - in_register_000103e0;
                  pfVar2[1] = in_register_000103f4 - in_register_000103e4;
                  pfVar2[2] = in_register_000103f8 - in_register_000103e8;
                  pfVar2[3] = in_vr63 - in_vr62;
                  local_a4 = local_b8._4_4_;
                  altv207_13(in_vs32,in_vs35);
                  puVar3 = (undefined4 *)(iVar9 + (int)&local_c0 & 0xfffffff0);
                  *puVar3 = in_register_000103c0;
                  puVar3[1] = in_register_000103c4;
                  puVar3[2] = in_register_000103c8;
                  puVar3[3] = in_vr60;
                  local_b8._0_4_ = (float)((ulonglong)uVar14 >> 0x20);
                  fVar4 = local_b8._0_4_ * local_b8._0_4_;
                  local_c0._0_4_ = (float)((ulonglong)lVar15 >> 0x20);
                  fVar6 = local_c0._0_4_ * local_c0._0_4_;
                  local_c0 = lVar15;
                  local_b8 = uVar14;
                  dVar17 = (double)func_0x82ee6a40((double)SQRT(fVar6 + fVar4),auStack_b0,auStack_b0
                                                   ,0x50,&local_c0,&local_c0);
                  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
                    iVar11 = FUN_82edaa48(uVar7,10,0x3d,local_d0,0,0);
                  }
                  else {
                    iVar11 = FUN_82edaa48(uVar7,10,0x39,local_d0,0,0);
                  }
                  local_c0 = (longlong)iVar11;
                  if (dVar17 < 0.0) {
                    dVar17 = (double)local_c0;
                  }
                  if ((double)(float)piVar8[3] != dVar17) {
                    piVar8[3] = (int)(float)dVar17;
                  }
                }
              }
            }
            else {
              if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
                iVar11 = FUN_82edaa48(uVar7,10,0x3d,local_d0,0,0);
                local_c0 = (longlong)iVar11;
                piVar8[3] = (int)(float)local_c0;
                iVar11 = FUN_82edaa48(uVar7,10,0x3f,local_d0,0,0);
                uVar14 = 0x3f;
              }
              else {
                iVar11 = FUN_82edaa48(uVar7,10,0x39,local_d0,0,0);
                local_c0 = (longlong)iVar11;
                piVar8[3] = (int)(float)local_c0;
                iVar11 = FUN_82edaa48(uVar7,10,0x3b,local_d0,0,0);
                uVar14 = 0x3b;
              }
              piVar8[7] = iVar11;
              iVar11 = FUN_82edaa48(uVar7,10,uVar14,local_d0,1,0);
              piVar8[8] = iVar11;
              dVar17 = 0.0;
              piVar8[2] = 0;
              piVar8[5] = piVar1[0x199];
              iVar11 = (**(code **)(*piVar1 + 0xbc))(piVar1);
              piVar8[6] = iVar11;
              if ((double)(float)piVar8[3] <= dVar17) {
                *piVar8 = 0;
              }
              iVar12 = piVar8[5];
              if ((iVar12 < 0) || (9 < iVar12)) {
                iVar12 = 0;
              }
              else {
                iVar12 = *(int *)((iVar12 + 0x5f) * 4 + DAT_83574a08);
              }
              if ((iVar11 < 0) || (9 < iVar11)) {
                iVar11 = 0;
              }
              else {
                iVar11 = *(int *)((iVar11 + 0x5f) * 4 + DAT_83574a08);
              }
              if ((iVar12 != 0) && (iVar11 != 0)) {
                piVar8[9] = *(int *)(iVar12 + 0x327c);
                piVar8[10] = *(int *)(iVar11 + 0x327c);
                *piVar8 = iVar10;
                FUN_82efc920(iVar16);
                return;
              }
            }
            goto LAB_82ce6448;
          }
        }
      }
    }
LAB_82ce60ac:
    iVar12 = iVar12 + 4;
    iVar11 = iVar11 + 1;
    if (0x1a3 < iVar12) {
      *piVar8 = iVar10;
      FUN_82efc920(iVar16);
      return;
    }
  } while( true );
}

