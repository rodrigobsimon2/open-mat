// rea decompile_all
// name: FUN_82bed8d8
// address: 0x82bed8d8
// body: available
// range: 0x82bed8d8-0x82bedf5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void FUN_82bed8d8(undefined8 param_1,int param_2)

{
  float fVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  longlong lVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  int *piVar12;
  int iVar14;
  longlong lVar13;
  int *in_r13;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  double dVar18;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  uint local_b0;
  uint local_ac;
  uint local_a8;
  uint local_a4;
  uint local_a0;
  int local_90 [10];
  undefined1 local_68;
  undefined1 local_67;
  int local_64;
  uint local_60;
  uint local_5c;
  
  iVar5 = FUN_82efc8f4();
  local_90[0] = *(int *)(iVar5 + 0x28);
  iVar6 = *(int *)(*(int *)(iVar5 + 0xe8) + 0xbc);
  uVar2 = *(uint *)(*(int *)(*(int *)(iVar5 + 0xc) + 0x2c) + 0x1c);
  uVar15 = (ulonglong)uVar2;
  local_90[3] = 0x80000000;
  local_90[6] = 0x80000000;
  local_90[9] = 0x80000000;
  local_90[1] = 0;
  local_64 = 0;
  local_90[2] = 0;
  local_60 = 0;
  local_90[4] = 0;
  local_5c = 0x80000000;
  local_90[5] = 0;
  local_90[7] = 0;
  local_90[8] = 0;
  local_68 = 0;
  local_67 = 0;
  iVar14 = *(int *)(local_90[0] + 0x1c);
  uVar3 = iVar14 + 3U & 0xfffffffc;
  if (0 < (int)uVar3) {
    func_0x824b39d0(0xffffffff8327bccc,local_90 + 4,uVar3,0x30);
  }
  if ((int)(local_90[3] & 0x3fffffffU) < (int)uVar3) {
    func_0x824b39d0(0xffffffff8327bccc,local_90 + 1,uVar3,0x30);
  }
  if ((int)(local_90[9] & 0x3fffffffU) < (int)uVar3) {
    func_0x824b39d0(0xffffffff8327bccc,local_90 + 7,uVar3,4);
  }
  if ((int)(local_90[6] & 0x3fffffffU) < iVar14) {
    iVar9 = (local_90[6] & 0x3fffffffU) << 1;
    if (iVar9 <= iVar14) {
      iVar9 = iVar14;
    }
    func_0x824b39d0(0xffffffff8327bccc,local_90 + 4,iVar9,0x30);
  }
  local_90[5] = iVar14;
  if ((int)(local_90[3] & 0x3fffffffU) < iVar14) {
    iVar9 = (local_90[3] & 0x3fffffffU) << 1;
    if (iVar9 <= iVar14) {
      iVar9 = iVar14;
    }
    func_0x824b39d0(0xffffffff8327bccc,local_90 + 1,iVar9,0x30);
  }
  local_90[2] = iVar14;
  if ((int)(local_90[9] & 0x3fffffffU) < iVar14) {
    iVar9 = (local_90[9] & 0x3fffffffU) << 1;
    if (iVar9 <= iVar14) {
      iVar9 = iVar14;
    }
    func_0x824b39d0(0xffffffff8327bccc,local_90 + 7,iVar9,4);
  }
  uVar3 = *(uint *)(local_90[0] + 0x40);
  uVar16 = (ulonglong)uVar3;
  uVar17 = uVar16 + 3 & 0xfffffffc;
  local_90[8] = iVar14;
  if ((int)(local_5c & 0x3fffffff) < (int)uVar17) {
    func_0x824b39d0(0xffffffff8327bccc,&local_64,uVar17,4);
  }
  if ((int)(local_5c & 0x3fffffff) < (int)uVar3) {
    uVar17 = ((ulonglong)local_5c & 0x3fffffff) << 1;
    if ((int)uVar17 <= (int)uVar3) {
      uVar17 = uVar16;
    }
    func_0x824b39d0(0xffffffff8327bccc,&local_64,uVar17,4);
  }
  uVar16 = uVar16 - local_60;
  if (0 < (longlong)uVar16) {
    puVar7 = (undefined4 *)(local_60 * 4 + local_64 + -4);
    uVar17 = uVar16 & 0xffffffff;
    while (uVar17 != 0) {
      puVar7 = puVar7 + 1;
      *puVar7 = 0;
      uVar16 = uVar16 - 1;
      uVar17 = uVar16;
    }
  }
  local_c0 = 0;
  local_bc = 0;
  local_b8 = 0;
  local_b4 = 0;
  local_b0 = 0;
  local_ac = 0;
  local_a8 = 0x80000000;
  local_a0 = uVar2;
  local_60 = uVar3;
  if (uVar2 == 0) {
    local_b0 = 0;
  }
  else {
    iVar14 = *(int *)(*in_r13 + 8);
    uVar4 = uVar2 * 4 + 0x7f & 0xffffff80;
    uVar3 = *(uint *)(iVar14 + 0xc);
    uVar11 = uVar4 + uVar3;
    if ((*(int *)(iVar14 + 8) < (int)uVar4) || (*(uint *)(iVar14 + 0x10) < uVar11)) {
      local_b0 = func_0x824be8c8();
    }
    else {
      *(uint *)(iVar14 + 0xc) = uVar11;
      local_b0 = uVar3;
    }
  }
  local_a8 = uVar2 | 0x80000000;
  local_a4 = local_b0;
  if ((int)(uVar2 & 0x3fffffff) < (int)uVar2) {
    uVar17 = (uVar15 & 0x3fffffff) << 1;
    if ((int)uVar17 <= (int)uVar2) {
      uVar17 = uVar15;
    }
    func_0x824b39d0(0xffffffff8327bccc,&local_b0,uVar17,4);
  }
  dVar18 = 0.0;
  if (0 < (int)uVar2) {
    iVar14 = 0;
    uVar17 = uVar15;
    do {
      *(undefined4 *)(iVar14 + local_b0) = 0;
      iVar14 = iVar14 + 4;
      uVar17 = uVar17 - 1;
    } while (uVar17 != 0);
  }
  local_ac = uVar2;
  func_0x827a4840(*(undefined4 *)(iVar5 + 0xfc),*(undefined4 *)(iVar5 + 0xf8),iVar6 << 5);
  iVar6 = func_0x82bed020(iVar5,local_90,0,&local_c0,0);
  if (iVar6 == 0) {
    iVar6 = *(int *)(*in_r13 + 8);
    uVar2 = local_a0 * 4 + 0x7f & 0xffffff80;
    local_ac = -(uint)(local_b0 != local_a4) & local_ac;
    if ((((int)uVar2 <= *(int *)(iVar6 + 8)) && (local_a4 + uVar2 == *(int *)(iVar6 + 0xc))) &&
       (*(uint *)(iVar6 + 0x14) != local_a4)) {
      *(uint *)(iVar6 + 0xc) = local_a4;
      goto LAB_82bedf14;
    }
  }
  else {
    if (param_2 == 0) {
      puVar7 = (undefined4 *)func_0x8262cb78(local_90);
      func_0x82649688(*(undefined4 *)(iVar5 + 0xc),*puVar7);
      uVar17 = 0;
      if (3 < (int)uVar2) {
        piVar12 = (int *)(iVar5 + 0xbb6c);
        iVar6 = 0;
        do {
          uVar17 = uVar17 + 4;
          *(float *)(iVar6 + *piVar12) = (float)dVar18;
          *(float *)(iVar6 + *piVar12 + 4) = (float)dVar18;
          *(float *)(iVar6 + 0xc + *piVar12 + -4) = (float)dVar18;
          *(float *)(iVar6 + 0xc + *piVar12) = (float)dVar18;
          iVar6 = iVar6 + 0x10;
        } while ((int)uVar17 < (int)(uVar2 - 3));
      }
      if ((int)uVar17 < (int)uVar2) {
        lVar8 = uVar15 - uVar17;
        lVar13 = (uVar17 & 0x3fffffff) << 2;
        do {
          *(float *)((int)lVar13 + *(int *)(iVar5 + 0xbb6c)) = (float)dVar18;
          lVar13 = lVar13 + 4;
          lVar8 = lVar8 + -1;
        } while (lVar8 != 0);
      }
    }
    else if (param_2 == 1) {
      func_0x8262d688(local_90);
      if (dVar18 < (double)DAT_8333a044) {
        dVar18 = (double)(float)((double)DAT_8333a044 / (double)DAT_833c80d4);
      }
      FUN_82e16c08(dVar18,*(undefined4 *)(iVar5 + 0x10));
      uVar17 = 0;
      if (3 < (int)uVar2) {
        iVar6 = *(int *)(iVar5 + 0xbb6c);
        iVar14 = 0;
        do {
          iVar10 = iVar14 + 0xc;
          uVar17 = uVar17 + 4;
          iVar9 = iVar14 + 8;
          *(float *)(iVar14 + iVar6) =
               (*(float *)(iVar14 + local_b0) - *(float *)(iVar14 + iVar6)) * 0.1 +
               *(float *)(iVar14 + iVar6);
          fVar1 = *(float *)(iVar14 + iVar6 + 4);
          *(float *)(iVar14 + iVar6 + 4) = (*(float *)(iVar14 + local_b0 + 4) - fVar1) * 0.1 + fVar1
          ;
          iVar14 = iVar14 + 0x10;
          *(float *)(iVar9 + iVar6) =
               (*(float *)(iVar9 + local_b0) - *(float *)(iVar9 + iVar6)) * 0.1 +
               *(float *)(iVar9 + iVar6);
          *(float *)(iVar10 + iVar6) =
               (*(float *)(iVar10 + local_b0) - *(float *)(iVar10 + iVar6)) * 0.1 +
               *(float *)(iVar10 + iVar6);
        } while ((int)uVar17 < (int)(uVar2 - 3));
      }
      if ((int)uVar17 < (int)uVar2) {
        lVar8 = uVar15 - uVar17;
        iVar6 = *(int *)(iVar5 + 0xbb6c);
        lVar13 = (uVar17 & 0x3fffffff) << 2;
        do {
          iVar14 = (int)lVar13;
          fVar1 = *(float *)(iVar6 + iVar14);
          *(float *)(iVar6 + iVar14) = (*(float *)(local_b0 + iVar14) - fVar1) * 0.1 + fVar1;
          lVar13 = lVar13 + 4;
          lVar8 = lVar8 + -1;
        } while (lVar8 != 0);
      }
    }
    FUN_82e165d8(*(undefined4 *)(iVar5 + 0x10),0);
    func_0x82bf3740(iVar5 + 0xbbfc);
    iVar6 = *(int *)(*in_r13 + 8);
    local_ac = 8 - ((local_b0 != local_a4) + 8) & local_ac;
    uVar2 = local_a0 * 4 + 0x7f & 0xffffff80;
    if ((((int)uVar2 <= *(int *)(iVar6 + 8)) && (local_a4 + uVar2 == *(int *)(iVar6 + 0xc))) &&
       (*(uint *)(iVar6 + 0x14) != local_a4)) {
      *(uint *)(iVar6 + 0xc) = local_a4;
      goto LAB_82bedf14;
    }
  }
  func_0x824bebf0();
LAB_82bedf14:
  local_ac = 0;
  if ((local_a8 & 0x80000000) == 0) {
    (**(code **)(PTR_DAT_8327bccc + 0x10))(0xffffffff8327bccc,local_b0,local_a8 << 2);
  }
  local_b0 = 0;
  local_a8 = 0x80000000;
  func_0x8273a730(local_90);
  return;
}

