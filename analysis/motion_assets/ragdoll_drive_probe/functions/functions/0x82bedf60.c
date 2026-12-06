// rea decompile_all
// name: FUN_82bedf60
// address: 0x82bedf60
// body: available
// range: 0x82bedf60-0x82bee8a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82bee8a0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void FUN_82bedf60(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined8 in_r0;
  int iVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  undefined4 *puVar11;
  int iVar12;
  undefined4 *puVar14;
  uint uVar15;
  undefined4 *puVar16;
  int iVar17;
  longlong lVar13;
  float *pfVar18;
  longlong lVar19;
  undefined8 in_r13;
  ulonglong uVar20;
  int iVar21;
  ulonglong uVar22;
  ulonglong uVar23;
  ulonglong uVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs46 [16];
  undefined1 in_vs59 [16];
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  uint local_160;
  uint local_15c;
  uint local_158;
  uint local_154;
  uint local_150;
  int local_140 [10];
  undefined1 local_118;
  undefined1 local_117;
  int local_114;
  uint local_110;
  uint local_10c;
  int local_108;
  undefined *local_104;
  undefined *local_100;
  uint local_fc;
  undefined1 auStack_f0 [16];
  undefined1 auStack_e0 [16];
  undefined1 auStack_d0 [208];
  
  FUN_82efc8d0();
  iVar6 = FUN_82efd1b8();
  local_fc = *(uint *)(iVar6 + 0x110) >> 1 & 1;
  dVar26 = 0.0;
  dVar27 = 0.10000000149011612;
  dVar28 = 1.0;
  local_104 = &DAT_833691f0;
  local_108 = 0;
  uVar20 = 1;
  iVar21 = 0;
  local_100 = &DAT_833c80b8;
  do {
    if (((uint)uVar20 & *(uint *)(iVar6 + 0x110)) != 0) {
      local_140[0] = *(int *)(iVar6 + 0x28);
      *(uint *)(iVar6 + 0x110) = *(uint *)(iVar6 + 0x110) & ~(uint)uVar20;
      uVar3 = *(uint *)(iVar6 + 0xdce0);
      uVar4 = *(undefined4 *)(iVar6 + 0xdce4);
      uVar1 = *(uint *)(*(int *)(*(int *)(iVar6 + 0xc) + 0x2c) + 0x1c);
      uVar22 = (ulonglong)uVar1;
      local_140[3] = 0x80000000;
      local_140[6] = 0x80000000;
      local_140[9] = 0x80000000;
      local_140[1] = 0;
      local_114 = 0;
      local_140[2] = 0;
      local_110 = 0;
      local_140[4] = 0;
      local_10c = 0x80000000;
      local_140[5] = 0;
      local_140[7] = 0;
      local_140[8] = 0;
      local_118 = 0;
      local_117 = 0;
      iVar7 = *(int *)(local_140[0] + 0x1c);
      uVar2 = iVar7 + 3U & 0xfffffffc;
      if (0 < (int)uVar2) {
        func_0x824b39d0(0xffffffff8327bccc,local_140 + 4,uVar2,0x30);
      }
      if ((int)(local_140[3] & 0x3fffffffU) < (int)uVar2) {
        func_0x824b39d0(0xffffffff8327bccc,local_140 + 1,uVar2,0x30);
      }
      if ((int)(local_140[9] & 0x3fffffffU) < (int)uVar2) {
        func_0x824b39d0(0xffffffff8327bccc,local_140 + 7,uVar2,4);
      }
      if ((int)(local_140[6] & 0x3fffffffU) < iVar7) {
        iVar8 = (local_140[6] & 0x3fffffffU) << 1;
        if (iVar8 <= iVar7) {
          iVar8 = iVar7;
        }
        func_0x824b39d0(0xffffffff8327bccc,local_140 + 4,iVar8,0x30);
      }
      local_140[5] = iVar7;
      if ((int)(local_140[3] & 0x3fffffffU) < iVar7) {
        iVar8 = (local_140[3] & 0x3fffffffU) << 1;
        if (iVar8 <= iVar7) {
          iVar8 = iVar7;
        }
        func_0x824b39d0(0xffffffff8327bccc,local_140 + 1,iVar8,0x30);
      }
      local_140[2] = iVar7;
      if ((int)(local_140[9] & 0x3fffffffU) < iVar7) {
        iVar8 = (local_140[9] & 0x3fffffffU) << 1;
        if (iVar8 <= iVar7) {
          iVar8 = iVar7;
        }
        func_0x824b39d0(0xffffffff8327bccc,local_140 + 7,iVar8,4);
      }
      uVar2 = *(uint *)(local_140[0] + 0x40);
      uVar23 = (ulonglong)uVar2;
      uVar24 = uVar23 + 3 & 0xfffffffc;
      local_140[8] = iVar7;
      if ((int)(local_10c & 0x3fffffff) < (int)uVar24) {
        func_0x824b39d0(0xffffffff8327bccc,&local_114,uVar24,4);
      }
      if ((int)(local_10c & 0x3fffffff) < (int)uVar2) {
        uVar24 = ((ulonglong)local_10c & 0x3fffffff) << 1;
        if ((int)uVar24 <= (int)uVar2) {
          uVar24 = uVar23;
        }
        func_0x824b39d0(0xffffffff8327bccc,&local_114,uVar24,4);
      }
      uVar23 = uVar23 - local_110;
      if (0 < (longlong)uVar23) {
        puVar14 = (undefined4 *)(local_110 * 4 + local_114 + -4);
        uVar24 = uVar23 & 0xffffffff;
        while (uVar24 != 0) {
          puVar14 = puVar14 + 1;
          *puVar14 = 0;
          uVar23 = uVar23 - 1;
          uVar24 = uVar23;
        }
      }
      local_160 = 0;
      local_15c = 0;
      local_158 = 0x80000000;
      local_150 = uVar1;
      local_110 = uVar2;
      if (uVar1 == 0) {
        local_160 = 0;
      }
      else {
        iVar7 = *(int *)(*(int *)in_r13 + 8);
        uVar5 = uVar1 * 4 + 0x7f & 0xffffff80;
        uVar2 = *(uint *)(iVar7 + 0xc);
        uVar15 = uVar2 + uVar5;
        if ((*(int *)(iVar7 + 8) < (int)uVar5) || (*(uint *)(iVar7 + 0x10) < uVar15)) {
          local_160 = func_0x824be8c8();
        }
        else {
          *(uint *)(iVar7 + 0xc) = uVar15;
          local_160 = uVar2;
        }
      }
      local_158 = uVar1 | 0x80000000;
      local_154 = local_160;
      if ((int)(uVar1 & 0x3fffffff) < (int)uVar1) {
        uVar24 = (uVar22 & 0x3fffffff) << 1;
        if ((int)uVar24 <= (int)uVar1) {
          uVar24 = uVar22;
        }
        func_0x824b39d0(0xffffffff8327bccc,&local_160,uVar24,4);
      }
      if (0 < (int)uVar1) {
        iVar7 = 0;
        uVar24 = uVar22;
        do {
          *(float *)(local_160 + iVar7) = (float)dVar26;
          iVar7 = iVar7 + 4;
          uVar24 = uVar24 - 1;
        } while (uVar24 != 0);
      }
      local_15c = uVar1;
      iVar7 = func_0x82bed020(iVar6,local_140,uVar4,iVar6 + 0xdce8,iVar21);
      if (iVar7 == 0) {
        iVar7 = *(int *)(*(int *)in_r13 + 8);
        uVar1 = local_150 * 4 + 0x7f & 0xffffff80;
        local_15c = -(uint)(local_160 != local_154) & local_15c;
        if (((*(int *)(iVar7 + 8) < (int)uVar1) || (local_154 + uVar1 != *(int *)(iVar7 + 0xc))) ||
           (*(uint *)(iVar7 + 0x14) == local_154)) goto LAB_82bee840;
        *(uint *)(iVar7 + 0xc) = local_154;
      }
      else {
        if (iVar21 == 0) {
          func_0x82be84e8(iVar6,local_140);
          func_0x82be5b08(iVar6,local_140);
          func_0x82be6720(iVar6);
          local_108 = func_0x82be68a0();
        }
        if (local_108 == 0) {
          dVar25 = dVar28;
          if ((double)(*(float *)(local_100 + 0x38) * DAT_8333a044) != dVar26) {
            dVar25 = (double)(float)(dVar28 / (double)(*(float *)(local_100 + 0x38) * DAT_8333a044))
            ;
          }
          puVar14 = (undefined4 *)**(undefined4 **)(iVar6 + 0x10);
          iVar7 = iVar21 * 0x508 + iVar6;
          puVar11 = puVar14 + (*(undefined4 **)(iVar6 + 0x10))[1] * 0xc;
          if (local_fc == 0) {
            if (puVar14 != puVar11) {
              puVar16 = (undefined4 *)(iVar7 + 0xdcf4);
              do {
                *puVar14 = puVar16[3];
                puVar14[1] = puVar16[4];
                puVar14[2] = puVar16[5];
                puVar14[3] = puVar16[6];
                puVar14[4] = puVar16[7];
                puVar14[5] = (float)((double)(float)puVar16[8] * dVar25);
                puVar14[6] = (float)((double)(float)puVar16[9] * dVar25);
                puVar14[7] = puVar16[10];
                puVar14[8] = (float)((double)(float)puVar16[0xb] * dVar25);
                puVar14[9] = (float)((double)(float)puVar16[0xc] * dVar25);
                puVar14[10] = puVar16[0xd];
                puVar16 = puVar16 + 0xe;
                puVar14[0xb] = *puVar16;
                puVar14 = puVar14 + 0xc;
              } while (puVar14 != puVar11);
            }
          }
          else if (puVar14 != puVar11) {
            puVar16 = (undefined4 *)(iVar7 + 0xdcf4);
            do {
              *puVar14 = puVar16[3];
              puVar14[1] = puVar16[4];
              puVar14[2] = puVar16[5];
              puVar14[3] = puVar16[6];
              puVar14[4] = puVar16[7];
              puVar14[5] = (float)((double)(float)puVar16[8] * dVar25);
              puVar14[6] = (float)((double)(float)puVar16[9] * dVar25);
              puVar14[7] = puVar16[10];
              puVar14[8] = (float)((double)(float)puVar16[0xb] * dVar25);
              puVar14[9] = (float)((double)(float)puVar16[0xc] * dVar25);
              puVar14[10] = puVar16[0xd];
              puVar16 = puVar16 + 0xe;
              puVar14[0xb] = *puVar16;
              puVar14 = puVar14 + 0xc;
            } while (puVar14 != puVar11);
          }
          func_0x8262d688(local_140);
          FUN_82e16c08((double)*(float *)(iVar6 + 0xe774),*(undefined4 *)(iVar6 + 0x10));
          if (iVar21 == 0) {
            uVar24 = 0;
            if (3 < (int)uVar1) {
              piVar9 = (int *)(iVar6 + 0xbb6c);
              iVar7 = 0;
              do {
                iVar17 = iVar7 + 0xc;
                uVar24 = uVar24 + 4;
                iVar12 = iVar7 + 8;
                dVar25 = (double)*(float *)(iVar7 + *piVar9);
                *(float *)(iVar7 + *piVar9) =
                     (float)((double)(float)((double)*(float *)(iVar7 + local_160) - dVar25) *
                             dVar27 + dVar25);
                iVar8 = iVar7 + local_160;
                iVar10 = iVar7 + *piVar9;
                iVar7 = iVar7 + 0x10;
                dVar25 = (double)*(float *)(iVar10 + 4);
                *(float *)(iVar10 + 4) =
                     (float)((double)(float)((double)*(float *)(iVar8 + 4) - dVar25) * dVar27 +
                            dVar25);
                dVar25 = (double)*(float *)(*piVar9 + iVar12);
                *(float *)(*piVar9 + iVar12) =
                     (float)((double)(float)((double)*(float *)(local_160 + iVar12) - dVar25) *
                             dVar27 + dVar25);
                dVar25 = (double)*(float *)(*piVar9 + iVar17);
                *(float *)(*piVar9 + iVar17) =
                     (float)((double)(float)((double)*(float *)(local_160 + iVar17) - dVar25) *
                             dVar27 + dVar25);
              } while ((int)uVar24 < (int)(uVar1 - 3));
            }
            if ((int)uVar24 < (int)uVar1) {
              lVar13 = uVar22 - uVar24;
              lVar19 = (uVar24 & 0x3fffffff) << 2;
              do {
                iVar7 = (int)lVar19;
                pfVar18 = (float *)(*(int *)(iVar6 + 0xbb6c) + iVar7);
                lVar19 = lVar19 + 4;
                dVar25 = (double)*pfVar18;
                *pfVar18 = (float)((double)(float)((double)*(float *)(local_160 + iVar7) - dVar25) *
                                   dVar27 + dVar25);
                lVar13 = lVar13 + -1;
              } while (lVar13 != 0);
            }
          }
          uVar22 = 1;
          dVar25 = (double)(float)(dVar28 / (double)*(float *)(iVar6 + 0xe774));
          piVar9 = (int *)(iVar6 + 0x114);
          lVar13 = 0x1b;
          do {
            if (*piVar9 != -1) {
              if ((*(uint *)(*piVar9 * 4 + local_140[7]) & 2) != 0) {
                func_0x8262c118(local_140);
              }
              altv207_13(in_vs32,in_vs35);
              iVar7 = (int)in_r0;
              puVar14 = (undefined4 *)((uint)(auStack_f0 + iVar7) & 0xfffffff0);
              *puVar14 = in_register_000103f0;
              puVar14[1] = in_register_000103f4;
              puVar14[2] = in_register_000103f8;
              puVar14[3] = in_vr63;
              altv207_13(in_vs35,in_vs59);
              puVar14 = (undefined4 *)((uint)(auStack_e0 + iVar7) & 0xfffffff0);
              *puVar14 = in_register_000103e0;
              puVar14[1] = in_register_000103e4;
              puVar14[2] = in_register_000103e8;
              puVar14[3] = in_vr62;
              altv207_13(in_vs35,in_vs46);
              puVar14 = (undefined4 *)((uint)(auStack_d0 + iVar7) & 0xfffffff0);
              *puVar14 = in_register_000103d0;
              puVar14[1] = in_register_000103d4;
              puVar14[2] = in_register_000103d8;
              puVar14[3] = in_vr61;
              if ((uVar22 & uVar3) != 0) {
                func_0x82605398(dVar25,auStack_f0,auStack_e0);
              }
            }
            lVar13 = lVar13 + -1;
            piVar9 = piVar9 + 1;
            uVar22 = (uVar22 & 0x7fffffff) << 1 | uVar22 >> 0x1f;
          } while (lVar13 != 0);
          if (iVar21 == 0) {
            func_0x82be5d40(iVar6,local_140);
          }
          iVar7 = *(int *)(*(int *)in_r13 + 8);
          uVar1 = local_150 * 4 + 0x7f & 0xffffff80;
          local_15c = -(uint)(local_160 != local_154) & local_15c;
          if (((*(int *)(iVar7 + 8) < (int)uVar1) || (local_154 + uVar1 != *(int *)(iVar7 + 0xc)))
             || (*(uint *)(iVar7 + 0x14) == local_154)) goto LAB_82bee840;
          *(uint *)(iVar7 + 0xc) = local_154;
        }
        else {
          iVar7 = *(int *)(*(int *)in_r13 + 8);
          uVar1 = local_150 * 4 + 0x7f & 0xffffff80;
          local_15c = -(uint)(local_160 != local_154) & local_15c;
          if (((*(int *)(iVar7 + 8) < (int)uVar1) || (local_154 + uVar1 != *(int *)(iVar7 + 0xc)))
             || (*(uint *)(iVar7 + 0x14) == local_154)) {
LAB_82bee840:
            func_0x824bebf0();
          }
          else {
            *(uint *)(iVar7 + 0xc) = local_154;
          }
        }
      }
      local_15c = 0;
      if ((local_158 & 0x80000000) == 0) {
        (**(code **)(PTR_DAT_8327bccc + 0x10))(0xffffffff8327bccc,local_160,local_158 << 2);
      }
      local_160 = 0;
      local_158 = 0x80000000;
      func_0x8273a730(local_140);
    }
    iVar21 = iVar21 + 1;
    uVar20 = (uVar20 & 0x7fffffff) << 1 | uVar20 >> 0x1f;
    if (1 < iVar21) {
      FUN_82efd204();
      FUN_82efc920();
      return;
    }
  } while( true );
}

