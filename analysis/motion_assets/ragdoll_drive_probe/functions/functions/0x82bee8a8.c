// rea decompile_all
// name: FUN_82bee8a8
// address: 0x82bee8a8
// body: available
// range: 0x82bee8a8-0x82bef0ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bee8a8(void)

{
  uint *puVar1;
  int in_r0;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  longlong lVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  undefined8 extraout_f1;
  undefined8 uVar15;
  double dVar16;
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined4 in_register_00010370;
  undefined4 in_register_00010374;
  undefined4 in_register_00010378;
  undefined4 in_vr55;
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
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
  int aiStack_c14 [16];
  undefined4 local_bd4;
  undefined4 local_bd0;
  undefined4 local_bcc;
  undefined4 local_bc8;
  undefined4 local_bc4;
  undefined4 local_bc0;
  undefined4 local_bbc;
  undefined4 local_bb8;
  undefined4 local_bb4;
  undefined4 local_bb0;
  undefined4 local_bac;
  undefined4 local_ba8;
  undefined4 local_ba4;
  uint local_ba0 [8];
  undefined4 *local_b80;
  undefined4 *local_b7c;
  undefined4 *local_b78;
  undefined4 *local_b74;
  undefined4 *local_b70;
  undefined4 local_b60;
  undefined4 local_b5c;
  undefined4 local_b58;
  undefined4 local_b54;
  undefined4 local_b50;
  undefined4 local_b4c;
  undefined4 local_b40;
  undefined4 local_b3c;
  undefined4 local_b38;
  undefined4 local_b34;
  undefined4 local_b30;
  undefined4 local_b2c;
  undefined4 auStack_b24 [2];
  int local_b1c;
  int local_b08;
  int local_b04;
  int local_af8;
  int local_af4;
  int local_af0;
  int local_ae8;
  int local_acc;
  int local_ac8;
  undefined1 auStack_ab0 [1296];
  undefined1 auStack_5a0 [1440];
  
  iVar2 = FUN_82efc8dc();
  if (((*(int *)(iVar2 + 0xc) != 0) && (iVar6 = **(int **)(*(int *)(iVar2 + 0xc) + 8), iVar6 != 0))
     && (*(int *)(iVar6 + 8) != 0)) {
    uVar15 = extraout_f1;
    FUN_82be4cc0();
    FUN_82be50d0(iVar2,0);
    FUN_82bec6e0(iVar2);
    *(undefined4 *)(iVar2 + 0x104) = 0;
    *(undefined4 *)(iVar2 + 0x60) = 0xffffffff;
    *(undefined4 *)(iVar2 + 0x74) = 0xffffffff;
    *(undefined4 *)(iVar2 + 100) = 0;
    *(undefined4 *)(iVar2 + 0x68) = 0;
    puVar4 = auStack_b24;
    *(undefined4 *)(iVar2 + 0x6c) = 0;
    uVar9 = 0;
    *(undefined4 *)(iVar2 + 0x70) = 0;
    uVar10 = 0;
    *(undefined4 *)(iVar2 + 0x78) = 0;
    lVar5 = 2;
    *(undefined4 *)(iVar2 + 0x7c) = 0;
    piVar3 = (int *)(iVar2 + 0x118);
    *(undefined4 *)(iVar2 + 0x80) = 0;
    *(undefined4 *)(iVar2 + 0x84) = 0;
    *(undefined4 *)(iVar2 + 0x88) = 0xffffffff;
    *(undefined4 *)(iVar2 + 0x8c) = 0;
    *(undefined4 *)(iVar2 + 0x90) = 0;
    *(undefined4 *)(iVar2 + 0x94) = 0;
    *(undefined4 *)(iVar2 + 0x98) = 0;
    *(undefined4 *)(iVar2 + 0x9c) = 0xffffffff;
    *(undefined4 *)(iVar2 + 0xa0) = 0;
    *(undefined4 *)(iVar2 + 0xa4) = 0;
    *(undefined4 *)(iVar2 + 0xa8) = 0;
    *(undefined4 *)(iVar2 + 0xac) = 0;
    *(undefined4 *)(iVar2 + 0xb0) = 0xffffffff;
    *(undefined4 *)(iVar2 + 0xb4) = 0;
    *(undefined4 *)(iVar2 + 0xb8) = 0;
    *(undefined4 *)(iVar2 + 0xbc) = 0;
    *(undefined4 *)(iVar2 + 0xc0) = 0;
    *(undefined4 *)(iVar2 + 0xc4) = 0xffffffff;
    *(undefined4 *)(iVar2 + 200) = 0;
    *(undefined4 *)(iVar2 + 0xcc) = 0;
    *(undefined4 *)(iVar2 + 0xd0) = 0;
    *(undefined4 *)(iVar2 + 0xd4) = 0;
    uVar11 = *(uint *)(iVar2 + 0xbb48);
    uVar12 = *(int *)(iVar2 + 0xbb4c) * 0x40 + uVar11;
    do {
      if (((lVar5 + -2 < 0) || (0x1a < (int)(lVar5 + -2))) || (piVar3[-1] == -1)) {
LAB_82beea04:
        uVar7 = 0;
      }
      else {
        iVar6 = *(int *)(*(int *)(*(int *)(iVar2 + 0xc) + 0x20) + piVar3[-1] * 4);
        if (iVar6 < 0) goto LAB_82beea04;
        uVar7 = *(undefined4 *)(iVar6 * 4 + *(int *)(*(int *)(iVar2 + 0xc) + 8));
      }
      puVar4[1] = uVar7;
      if ((lVar5 + -1 < 0) || (0x1a < (int)(lVar5 + -1))) {
LAB_82beea50:
        uVar7 = 0;
      }
      else {
        if (*piVar3 == -1) goto LAB_82beea50;
        iVar6 = *(int *)(*(int *)(*(int *)(iVar2 + 0xc) + 0x20) + *piVar3 * 4);
        if (iVar6 < 0) goto LAB_82beea50;
        uVar7 = *(undefined4 *)(iVar6 * 4 + *(int *)(*(int *)(iVar2 + 0xc) + 8));
      }
      puVar4[2] = uVar7;
      iVar6 = (int)lVar5;
      if ((iVar6 < 0) || (0x1a < iVar6)) {
LAB_82beea9c:
        uVar7 = 0;
      }
      else {
        if (piVar3[1] == -1) goto LAB_82beea9c;
        iVar13 = *(int *)(*(int *)(*(int *)(iVar2 + 0xc) + 0x20) + piVar3[1] * 4);
        if (iVar13 < 0) goto LAB_82beea9c;
        uVar7 = *(undefined4 *)(iVar13 * 4 + *(int *)(*(int *)(iVar2 + 0xc) + 8));
      }
      lVar5 = lVar5 + 3;
      puVar4 = puVar4 + 3;
      *puVar4 = uVar7;
      piVar3 = piVar3 + 3;
    } while (iVar6 + 1 < 0x1b);
    if (uVar11 < uVar12) {
      lVar5 = (ulonglong)((uVar12 - uVar11) - 1 >> 6) + 1;
      uVar10 = 0;
      uVar9 = 0;
      do {
        iVar6 = *(int *)(uVar11 + 0x28);
        iVar8 = -1;
        iVar13 = *(int *)(uVar11 + 0x2c);
        uVar12 = *(uint *)(iVar6 + 0x2c) & 0xf;
        uVar14 = *(uint *)(iVar13 + 0x2c) & 0xf;
        if ((((*(uint *)(iVar13 + 0x2c) ^ *(uint *)(iVar6 + 0x2c)) & 0xff0000) == 0) ||
           (uVar12 != 8)) {
          if (uVar12 != 1) goto LAB_82beeb4c;
LAB_82beeb6c:
          iVar8 = 1;
        }
        else if (uVar14 == 8) {
          iVar8 = 8;
        }
        else {
LAB_82beeb4c:
          if (uVar14 == 1) goto LAB_82beeb6c;
          if ((uVar12 == 2) || (uVar14 == 2)) {
            iVar8 = 2;
          }
        }
        if ((local_ae8 == iVar6) || (local_ae8 == iVar13)) {
          uVar10 = 1;
          if ((-1 < iVar8) && (*(int *)(iVar2 + 0x60) < 0)) {
            *(int *)(iVar2 + 0x60) = iVar8;
            altv207_13(in_vs62,in_vs39);
            puVar4 = (undefined4 *)((int)&local_bd0 + in_r0 & 0xfffffff0);
            *puVar4 = in_register_00010370;
            puVar4[1] = in_register_00010374;
            puVar4[2] = in_register_00010378;
            puVar4[3] = in_vr55;
            *(undefined4 *)(iVar2 + 100) = local_bd0;
            *(undefined4 *)(iVar2 + 0x68) = local_bcc;
            *(undefined4 *)(iVar2 + 0x6c) = local_bc8;
            *(undefined4 *)(iVar2 + 0x70) = local_bc4;
          }
        }
        else if ((local_acc == iVar6) || (local_acc == iVar13)) {
          if ((-1 < iVar8) && (*(int *)(iVar2 + 0x74) < 0)) {
            *(int *)(iVar2 + 0x74) = iVar8;
            in_vs56 = altv207_13(in_vs35,in_vs39);
            puVar4 = (undefined4 *)((int)&local_bd0 + in_r0 & 0xfffffff0);
            *puVar4 = in_register_00010380;
            puVar4[1] = in_register_00010384;
            puVar4[2] = in_register_00010388;
            puVar4[3] = in_vr56;
            *(undefined4 *)(iVar2 + 0x84) = local_bc4;
            *(undefined4 *)(iVar2 + 0x78) = local_bd0;
            *(undefined4 *)(iVar2 + 0x7c) = local_bcc;
            *(undefined4 *)(iVar2 + 0x80) = local_bc8;
          }
        }
        else if ((local_ac8 == iVar6) || (local_ac8 == iVar13)) {
          if ((-1 < iVar8) && (*(int *)(iVar2 + 0x88) < 0)) {
            *(int *)(iVar2 + 0x88) = iVar8;
            in_vs57 = altv207_13(in_vs36,in_vs39);
            puVar4 = (undefined4 *)((int)&local_bd0 + in_r0 & 0xfffffff0);
            *puVar4 = in_register_00010390;
            puVar4[1] = in_register_00010394;
            puVar4[2] = in_register_00010398;
            puVar4[3] = in_vr57;
            *(undefined4 *)(iVar2 + 0x8c) = local_bd0;
            *(undefined4 *)(iVar2 + 0x90) = local_bcc;
            *(undefined4 *)(iVar2 + 0x94) = local_bc8;
            *(undefined4 *)(iVar2 + 0x98) = local_bc4;
          }
        }
        else if ((local_af8 == iVar6) || (local_af8 == iVar13)) {
          if ((-1 < iVar8) && (*(int *)(iVar2 + 0x9c) < 0)) {
            *(int *)(iVar2 + 0x9c) = iVar8;
            in_vs58 = altv207_13(in_vs59,in_vs39);
            puVar4 = (undefined4 *)((int)&local_bd0 + in_r0 & 0xfffffff0);
            *puVar4 = in_register_000103a0;
            puVar4[1] = in_register_000103a4;
            puVar4[2] = in_register_000103a8;
            puVar4[3] = in_vr58;
            *(undefined4 *)(iVar2 + 0xa0) = local_bd0;
            *(undefined4 *)(iVar2 + 0xa4) = local_bcc;
            *(undefined4 *)(iVar2 + 0xa8) = local_bc8;
            *(undefined4 *)(iVar2 + 0xac) = local_bc4;
          }
        }
        else if ((local_af4 == iVar6) || (local_af4 == iVar13)) {
          if ((-1 < iVar8) && (*(int *)(iVar2 + 0x9c) < 0)) {
            *(int *)(iVar2 + 0x9c) = iVar8;
            in_vs59 = altv207_13(in_vs60,in_vs39);
            puVar4 = (undefined4 *)((int)&local_bd0 + in_r0 & 0xfffffff0);
            *puVar4 = in_register_000103b0;
            puVar4[1] = in_register_000103b4;
            puVar4[2] = in_register_000103b8;
            puVar4[3] = in_vr59;
            *(undefined4 *)(iVar2 + 0xa0) = local_bd0;
            *(undefined4 *)(iVar2 + 0xa4) = local_bcc;
            *(undefined4 *)(iVar2 + 0xa8) = local_bc8;
            *(undefined4 *)(iVar2 + 0xac) = local_bc4;
          }
        }
        else if ((local_af0 == iVar6) || (local_af0 == iVar13)) {
          if ((-1 < iVar8) && (*(int *)(iVar2 + 0x9c) < 0)) {
            *(int *)(iVar2 + 0x9c) = iVar8;
            in_vs60 = altv207_13(in_vs61,in_vs39);
            puVar4 = (undefined4 *)((int)&local_bd0 + in_r0 & 0xfffffff0);
            *puVar4 = in_register_000103c0;
            puVar4[1] = in_register_000103c4;
            puVar4[2] = in_register_000103c8;
            puVar4[3] = in_vr60;
            *(undefined4 *)(iVar2 + 0xa4) = local_bcc;
            *(undefined4 *)(iVar2 + 0xa0) = local_bd0;
            *(undefined4 *)(iVar2 + 0xa8) = local_bc8;
            *(undefined4 *)(iVar2 + 0xac) = local_bc4;
          }
        }
        else if ((local_b1c == iVar6) || (local_b1c == iVar13)) {
          if ((-1 < iVar8) && (*(int *)(iVar2 + 0x9c) < 0)) {
            *(int *)(iVar2 + 0x9c) = iVar8;
            in_vs61 = altv207_13(in_vs56,in_vs39);
            puVar4 = (undefined4 *)((int)&local_bd0 + in_r0 & 0xfffffff0);
            *puVar4 = in_register_000103d0;
            puVar4[1] = in_register_000103d4;
            puVar4[2] = in_register_000103d8;
            puVar4[3] = in_vr61;
            *(undefined4 *)(iVar2 + 0xa4) = local_bcc;
            *(undefined4 *)(iVar2 + 0xa0) = local_bd0;
            *(undefined4 *)(iVar2 + 0xa8) = local_bc8;
            *(undefined4 *)(iVar2 + 0xac) = local_bc4;
          }
        }
        else if ((local_b08 == iVar6) || (local_b08 == iVar13)) {
          if ((-1 < iVar8) && (*(int *)(iVar2 + 0xb0) < 0)) {
            *(int *)(iVar2 + 0xb0) = iVar8;
            in_vs62 = altv207_13(in_vs57,in_vs39);
            puVar4 = (undefined4 *)((int)&local_bd0 + in_r0 & 0xfffffff0);
            *puVar4 = in_register_000103e0;
            puVar4[1] = in_register_000103e4;
            puVar4[2] = in_register_000103e8;
            puVar4[3] = in_vr62;
            *(undefined4 *)(iVar2 + 0xb4) = local_bd0;
            *(undefined4 *)(iVar2 + 0xb8) = local_bcc;
            *(undefined4 *)(iVar2 + 0xbc) = local_bc8;
            *(undefined4 *)(iVar2 + 0xc0) = local_bc4;
          }
        }
        else if ((((local_b04 == iVar6) || (local_b04 == iVar13)) && (-1 < iVar8)) &&
                (*(int *)(iVar2 + 0xc4) < 0)) {
          *(int *)(iVar2 + 0xc4) = iVar8;
          altv207_13(in_vs58,in_vs39);
          puVar4 = (undefined4 *)((int)&local_bd0 + in_r0 & 0xfffffff0);
          *puVar4 = in_register_000103f0;
          puVar4[1] = in_register_000103f4;
          puVar4[2] = in_register_000103f8;
          puVar4[3] = in_vr63;
          *(undefined4 *)(iVar2 + 200) = local_bd0;
          *(undefined4 *)(iVar2 + 0xcc) = local_bcc;
          *(undefined4 *)(iVar2 + 0xd0) = local_bc8;
          *(undefined4 *)(iVar2 + 0xd4) = local_bc4;
        }
        if ((uVar12 == 1) || (uVar14 == 1)) {
          uVar9 = 1;
        }
        uVar11 = uVar11 + 0x40;
        lVar5 = lVar5 + -1;
      } while (lVar5 != 0);
    }
    *(undefined4 *)(iVar2 + 0xd8) = uVar9;
    *(undefined4 *)(iVar2 + 0xdc) = uVar10;
    if (*(int *)(iVar2 + 0xbb78) != 0) {
      FUN_82be4080();
      local_bd0 = 0;
      local_bc8 = 2;
      local_b38 = 5;
      local_b30 = 7;
      local_b2c = 0xc;
      local_b60 = 0xd;
      local_b5c = 0xe;
      local_b58 = 0xf;
      local_b54 = 0x10;
      local_b50 = 0x11;
      local_b4c = 0x16;
      local_bbc = 9;
      local_bb8 = 10;
      local_bc0 = 8;
      local_bb4 = 0xb;
      local_bb0 = 0x12;
      local_bac = 0x13;
      local_ba8 = 0x14;
      local_ba4 = 0x15;
      local_bcc = 1;
      local_b80 = &local_bd0;
      local_b3c = 4;
      local_b7c = &local_b40;
      local_b40 = 3;
      local_b78 = &local_b60;
      local_b34 = 6;
      local_b74 = &local_bc0;
      local_b70 = &local_bb0;
      uVar12 = 0;
      local_ba0[0] = 3;
      local_ba0[1] = 6;
      local_ba0[2] = 6;
      local_ba0[3] = 4;
      local_ba0[4] = 4;
      FUN_82be1e48(auStack_ab0);
      FUN_82be1e48(auStack_5a0);
      FUN_82e16430(iVar2 + 0x5a14,auStack_ab0);
      FUN_82e16058(auStack_5a0,iVar2 + 0x4eb4,0xffffffffffffffff);
      uVar11 = 0x94;
      do {
        if (*(int *)(iVar2 + 0xd6f4 + uVar11) != 0) {
          uVar14 = 0;
          iVar6 = *(int *)((int)aiStack_c14 + uVar11);
          iVar13 = 0;
          dVar16 = (double)*(float *)(uVar11 + *(int *)(iVar2 + 0xbb78));
          do {
            iVar8 = *(int *)(iVar13 + iVar6) * 0x38;
            FUN_82e15f60(dVar16,auStack_ab0 + iVar8,auStack_ab0 + iVar8,auStack_5a0 + iVar8);
            uVar14 = uVar14 + 1;
            puVar1 = (uint *)(iVar13 + iVar6);
            iVar13 = uVar14 * 4;
            uVar12 = 1 << (*puVar1 & 0x3f) | uVar12;
          } while (uVar14 < local_ba0[uVar14]);
        }
        uVar11 = uVar11 + 4;
      } while (uVar11 < 0xa8);
      local_bd4 = 0;
      FUN_82be6b98(0x3ff0000000000000,0x3ff0000000000000,iVar2,2,auStack_ab0,1,1,uVar12);
    }
    iVar6 = iVar2 + 0x5a14;
    lVar5 = 2;
    do {
      FUN_82e16268(uVar15,iVar6);
      lVar5 = lVar5 + -1;
      iVar6 = iVar6 + 0x3094;
    } while (lVar5 != 0);
    func_0x82bf3910(iVar2 + 0xbbfc);
    if (*(int *)(iVar2 + 0xe4) == 0) {
      FUN_82be4310(iVar2 + 0xbf20,iVar2);
    }
  }
  return;
}

