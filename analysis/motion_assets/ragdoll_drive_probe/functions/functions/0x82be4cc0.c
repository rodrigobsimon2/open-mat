// rea decompile_all
// name: FUN_82be4cc0
// address: 0x82be4cc0
// body: available
// range: 0x82be4cc0-0x82be50cb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be4cc0(void)

{
  float fVar1;
  int iVar2;
  int iVar3;
  float *pfVar4;
  uint uVar5;
  undefined4 *puVar6;
  int *piVar7;
  int iVar8;
  longlong lVar9;
  int iVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  float local_c0;
  float local_bc [47];
  
  iVar2 = FUN_82efc904();
  piVar7 = (int *)(iVar2 + 0xd408);
  if (*piVar7 == 0) {
    return;
  }
  iVar10 = *(int *)(iVar2 + 0xe0);
  iVar8 = *(int *)(DAT_83574a08 + 0x17c);
  if ((iVar8 != iVar10) && (iVar8 = *(int *)(DAT_83574a08 + 0x180), iVar8 != iVar10)) {
    return;
  }
  if (iVar8 == 0) {
    return;
  }
  dVar12 = 1.0;
  dVar11 = 0.0;
  dVar13 = dVar12;
  if ((((DAT_8333b770 != 0) && (DAT_8333b774 == 0)) && (iVar10 != -0xd14)) &&
     ((uVar5 = *(uint *)(iVar10 + 0xdc8) >> 10, (uVar5 & 0xfff) != 0 && (DAT_8333b778 != 0)))) {
    lVar9 = 0;
    iVar10 = 0;
    dVar13 = (double)((float)(uVar5 & 0xfff) / (float)(longlong)(DAT_8333b778 * 10));
    do {
      iVar3 = func_0x827f04f8(iVar2,lVar9);
      if ((iVar3 != 0) && (dVar13 != dVar11)) {
        *(float *)(iVar10 + *piVar7 + 0x6d0) = (float)(dVar12 / dVar13);
      }
      iVar10 = iVar10 + 0xc;
      lVar9 = lVar9 + 1;
    } while (iVar10 < 0x144);
  }
  iVar2 = func_0x822c2840(iVar8);
  if (((iVar2 != 0) && (iVar2 = func_0x82b6dfa8(), iVar2 != 0)) &&
     (*(int *)(*(int *)(iVar8 + 0x6ee4) + 0xb64) != 2)) {
    FUN_82efcac0(&local_c0,*(int *)(iVar8 + 0x6ee4) + 0x330,0x50);
    iVar2 = func_0x82b9c7e8(iVar8,&local_c0);
    uVar5 = 0xffffffff;
    if ((iVar2 != 0) && (*(int *)(iVar2 + 8) == 1)) {
      uVar5 = *(byte *)(iVar2 + 0x24) & 0x1f;
    }
    if (uVar5 == 4) {
      dVar13 = (double)(float)(dVar13 * 5.0);
      iVar2 = func_0x82efa230(*(undefined4 *)(iVar8 + 0x3040));
      if (iVar2 == 0) {
        if (dVar13 != dVar11) {
          fVar1 = (float)(dVar12 / dVar13);
          *(float *)(*piVar7 + 0x79c) = fVar1;
          *(float *)(*piVar7 + 0x7b4) = fVar1;
          *(float *)(*piVar7 + 0x7fc) = fVar1;
          *(float *)(*piVar7 + 0x7cc) = fVar1;
        }
      }
      else if (dVar13 != dVar11) {
        fVar1 = (float)(dVar12 / dVar13);
        *(float *)(*piVar7 + 0x7a8) = fVar1;
        *(float *)(*piVar7 + 0x7c0) = fVar1;
        *(float *)(*piVar7 + 0x808) = fVar1;
        *(float *)(*piVar7 + 0x7d8) = fVar1;
      }
    }
    else if (uVar5 == 0x15) {
      dVar13 = (double)(float)(dVar13 * 1.5);
      iVar2 = func_0x82efa230(*(undefined4 *)(iVar8 + 0x3040));
      if (iVar2 == 0) {
        if (dVar13 != dVar11) {
          fVar1 = (float)(dVar12 / dVar13);
          *(float *)(*piVar7 + 0x6e8) = fVar1;
          *(float *)(*piVar7 + 0x700) = fVar1;
          *(float *)(*piVar7 + 0x718) = fVar1;
        }
      }
      else if (dVar13 != dVar11) {
        fVar1 = (float)(dVar12 / dVar13);
        *(float *)(*piVar7 + 0x6f4) = fVar1;
        *(float *)(*piVar7 + 0x70c) = fVar1;
        *(float *)(*piVar7 + 0x724) = fVar1;
      }
    }
  }
  iVar2 = func_0x822c1278(iVar8,(ulonglong)*(uint *)(iVar8 + 0x6ee4) + 0x330);
  if (iVar2 == 0) goto LAB_82be5088;
  iVar2 = func_0x82b7ac40();
  if (iVar2 == 0) {
    if (*(int *)(iVar8 + 0xef0) == 0) {
      iVar2 = *(int *)(iVar8 + 0xef8);
      goto LAB_82be4f94;
    }
  }
  else {
    iVar2 = *(int *)(iVar8 + 0x3d08);
LAB_82be4f94:
    if (iVar2 == 0) goto LAB_82be5088;
  }
  local_c0 = (float)dVar12;
  iVar2 = 0;
  pfVar4 = local_bc;
  local_bc[0] = 2.0;
  lVar9 = 9;
  local_bc[1] = 10.0;
  local_bc[2] = 10.0;
  local_bc[3] = 10.0;
  local_bc[4] = 10.0;
  local_bc[5] = 10.0;
  local_bc[6] = 10.0;
  local_bc[7] = 10.0;
  local_bc[8] = 10.0;
  local_bc[9] = 2.0;
  local_bc[10] = 2.0;
  local_bc[0xb] = 2.0;
  local_bc[0xc] = 2.0;
  local_bc[0xd] = 2.0;
  local_bc[0xe] = 2.0;
  local_bc[0xf] = 2.0;
  local_bc[0x10] = 2.0;
  local_bc[0x11] = 2.0;
  local_bc[0x12] = 2.0;
  local_bc[0x13] = 2.0;
  local_bc[0x14] = 2.0;
  local_bc[0x15] = 2.0;
  local_bc[0x16] = 10.0;
  local_bc[0x17] = 10.0;
  local_bc[0x18] = 2.0;
  local_bc[0x19] = 2.0;
  do {
    if ((double)pfVar4[-1] != dVar11) {
      *(float *)(iVar2 + *piVar7 + 0x6d0) = (float)(dVar12 / (double)pfVar4[-1]);
    }
    if ((double)*pfVar4 != dVar11) {
      *(float *)(iVar2 + *piVar7 + 0x6dc) = (float)(dVar12 / (double)*pfVar4);
    }
    if ((double)pfVar4[1] != dVar11) {
      *(float *)(iVar2 + *piVar7 + 0x6e8) = (float)(dVar12 / (double)pfVar4[1]);
    }
    pfVar4 = pfVar4 + 3;
    iVar2 = iVar2 + 0x24;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
LAB_82be5088:
  func_0x82be4750(*piVar7);
  lVar9 = 0x1b;
  puVar6 = (undefined4 *)(*piVar7 + 0x6cc);
  do {
    puVar6[1] = 0xbf800000;
    puVar6[2] = 0xbf800000;
    puVar6 = puVar6 + 3;
    *puVar6 = 0xbf800000;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  return;
}

