// rea decompile_all
// name: FUN_822354a8
// address: 0x822354a8
// body: available
// range: 0x822354a8-0x8223589f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_822354a8(undefined8 param_1,ulonglong param_2)

{
  uint uVar1;
  int iVar2;
  float *pfVar3;
  undefined4 *puVar4;
  ulonglong uVar5;
  undefined8 in_r0;
  longlong lVar6;
  int iVar7;
  undefined8 uVar8;
  longlong lVar9;
  longlong lVar10;
  undefined8 uVar11;
  longlong lVar12;
  int iVar14;
  ulonglong uVar13;
  longlong lVar15;
  int iVar16;
  longlong lVar17;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar18 [16];
  undefined1 in_vs63 [16];
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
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
  float local_70;
  float fStack_6c;
  undefined8 local_68;
  undefined1 auStack_60 [12];
  undefined4 local_54;
  
  lVar6 = FUN_82efc8f8();
  iVar2 = (int)lVar6;
  lVar10 = (param_2 + (param_2 & 0x7fffffff) * 2 & 0x7ffffff) * 0x20 + lVar6;
  iVar7 = 0;
  iVar16 = (int)lVar10;
  if (0 < *(int *)(iVar2 + 4)) {
    lVar15 = (param_2 & 0xfffffff) << 4;
    do {
      uVar1 = *(uint *)(iVar2 + 0x12d0);
      iVar14 = (int)(lVar15 + (ulonglong)uVar1);
      uVar8 = *(undefined8 *)(iVar14 + 800);
      local_68 = *(undefined8 *)(iVar14 + 0x328);
      func_0x82234de0(lVar10 + 0x20,*(undefined8 *)((int)lVar15 + uVar1),
                      *(undefined8 *)((int)lVar15 + uVar1 + 8),uVar8,lVar15 + (ulonglong)uVar1 + 800
                     );
      func_0x82234de0(lVar10 + 0x40,uVar8,local_68);
      iVar7 = iVar7 + 1;
      lVar15 = lVar15 + 0x710;
    } while (iVar7 < *(int *)(iVar2 + 4));
  }
  iVar7 = (int)in_r0;
  *(undefined4 *)(iVar16 + 0x10) = 0;
  *(undefined4 *)(iVar16 + 0x14) = 0;
  iVar14 = 0;
  *(undefined4 *)(iVar16 + 0x28) = 0;
  *(undefined4 *)(iVar16 + 0x24) = 0;
  *(undefined4 *)(iVar16 + 0x20) = 0;
  *(undefined4 *)(iVar16 + 0x2c) = 0x3f800000;
  *(undefined4 *)(iVar16 + 0x28) = 0x461c4000;
  *(undefined4 *)(iVar16 + 0x24) = 0x461c4000;
  *(undefined4 *)(iVar16 + 0x20) = 0x461c4000;
  *(undefined4 *)(iVar16 + 0x38) = 0;
  *(undefined4 *)(iVar16 + 0x34) = 0;
  *(undefined4 *)(iVar16 + 0x30) = 0;
  *(undefined4 *)(iVar16 + 0x3c) = 0x3f800000;
  *(undefined4 *)(iVar16 + 0x38) = 0xc61c4000;
  *(undefined4 *)(iVar16 + 0x34) = 0xc61c4000;
  *(undefined4 *)(iVar16 + 0x30) = 0xc61c4000;
  *(undefined4 *)(iVar16 + 0x48) = 0;
  *(undefined4 *)(iVar16 + 0x44) = 0;
  *(undefined4 *)(iVar16 + 0x40) = 0;
  *(undefined4 *)(iVar16 + 0x4c) = 0x3f800000;
  *(undefined4 *)(iVar16 + 0x48) = 0x461c4000;
  *(undefined4 *)(iVar16 + 0x44) = 0x461c4000;
  *(undefined4 *)(iVar16 + 0x40) = 0x461c4000;
  *(undefined4 *)(iVar16 + 0x58) = 0;
  *(undefined4 *)(iVar16 + 0x54) = 0;
  *(undefined4 *)(iVar16 + 0x50) = 0;
  *(undefined4 *)(iVar16 + 0x5c) = 0x3f800000;
  *(undefined4 *)(iVar16 + 0x58) = 0xc61c4000;
  *(undefined4 *)(iVar16 + 0x54) = 0xc61c4000;
  *(undefined4 *)(iVar16 + 0x50) = 0xc61c4000;
  *(undefined4 *)(iVar16 + 0x60) = 0;
  if (0 < *(int *)(iVar2 + 4)) {
    lVar15 = (param_2 & 0xfffffff) << 4;
    do {
      uVar1 = *(uint *)(iVar2 + 0x12d0);
      iVar7 = (int)((ulonglong)uVar1 + lVar15);
      uVar8 = *(undefined8 *)(iVar7 + 800);
      local_68 = *(undefined8 *)(iVar7 + 0x328);
      func_0x82234de0(lVar10 + 0x20,*(undefined8 *)(uVar1 + (int)lVar15),
                      *(undefined8 *)(uVar1 + (int)lVar15 + 8),uVar8,(ulonglong)uVar1 + lVar15 + 800
                     );
      func_0x82234de0(lVar10 + 0x40,uVar8,local_68);
      iVar7 = (int)in_r0;
      iVar14 = iVar14 + 1;
      lVar15 = lVar15 + 0x710;
    } while (iVar14 < *(int *)(iVar2 + 4));
  }
  uVar11 = *(undefined8 *)(iVar16 + 0x30);
  uVar8 = *(undefined8 *)(iVar16 + 0x38);
  altv207_13(in_vs32,in_vs63);
  auVar18 = altv207_13(in_vs32,in_vs40);
  pfVar3 = (float *)((uint)(auStack_60 + iVar7) & 0xfffffff0);
  *pfVar3 = in_register_000103e0 - in_register_000103f0;
  pfVar3[1] = in_register_000103e4 - in_register_000103f4;
  pfVar3[2] = in_register_000103e8 - in_register_000103f8;
  pfVar3[3] = in_vr62 - in_vr63;
  altv207_13(in_vs32,in_vs37);
  puVar4 = (undefined4 *)((int)&local_70 + iVar7 & 0xfffffff0);
  *puVar4 = in_register_000103c0;
  puVar4[1] = in_register_000103c4;
  puVar4[2] = in_register_000103c8;
  puVar4[3] = in_vr60;
  local_70 = (float)((ulonglong)uVar11 >> 0x20);
  if ((((local_70 <= 1e-06) && (fStack_6c = (float)uVar11, fStack_6c <= 1e-06)) &&
      (local_68._0_4_ = (float)((ulonglong)uVar8 >> 0x20), local_68._0_4_ <= 1e-06)) &&
     (((-1e-06 <= local_70 && (-1e-06 <= fStack_6c)) && (-1e-06 <= local_68._0_4_)))) {
    *(undefined4 *)(iVar16 + 0x10) = 1;
  }
  uVar11 = *(undefined8 *)(iVar16 + 0x50);
  uVar8 = *(undefined8 *)(iVar16 + 0x58);
  altv207_13(in_vs32,auVar18);
  local_68._4_4_ = (undefined4)uVar8;
  altv207_13(in_vs32,in_vs39);
  pfVar3 = (float *)((uint)(auStack_60 + iVar7) & 0xfffffff0);
  *pfVar3 = in_register_000103a0 - in_register_000103b0;
  pfVar3[1] = in_register_000103a4 - in_register_000103b4;
  pfVar3[2] = in_register_000103a8 - in_register_000103b8;
  pfVar3[3] = in_vr58 - in_vr59;
  local_54 = local_68._4_4_;
  altv207_13(in_vs32,in_vs36);
  puVar4 = (undefined4 *)((int)&local_70 + iVar7 & 0xfffffff0);
  *puVar4 = in_register_00010380;
  puVar4[1] = in_register_00010384;
  puVar4[2] = in_register_00010388;
  puVar4[3] = in_vr56;
  local_70 = (float)((ulonglong)uVar11 >> 0x20);
  if (((local_70 <= 1e-06) && (fStack_6c = (float)uVar11, fStack_6c <= 1e-06)) &&
     ((local_68._0_4_ = (float)((ulonglong)uVar8 >> 0x20), local_68._0_4_ <= 1e-06 &&
      (((-1e-06 <= local_70 && (-1e-06 <= fStack_6c)) && (-1e-06 <= local_68._0_4_)))))) {
    *(undefined4 *)(iVar16 + 0x14) = 1;
  }
  iVar16 = *(int *)(iVar2 + 4);
  uVar13 = 0;
  local_68 = uVar8;
  if (0 < iVar16) {
    do {
      iVar7 = (int)uVar13;
      lVar10 = uVar13 + ((longlong)(iVar7 >> 2) + (ulonglong)(iVar7 < 0 && (uVar13 & 3) != 0) &
                        0x3fffffff) * -4;
      if (((int)lVar10 == 3) || (iVar7 == iVar16 + -1)) {
        lVar10 = lVar10 + 1;
        lVar15 = 0;
        uVar5 = (longlong)(iVar7 >> 2) + (ulonglong)(iVar7 < 0 && (uVar13 & 3) != 0) & 0x3fffffff;
        iVar16 = (int)(uVar5 * 4);
        if (0 < iVar16) {
LAB_822357c4:
          iVar7 = FUN_82235390(lVar6,param_2,uVar5 * 4,lVar15);
          if (iVar7 != 1) goto code_r0x822357e0;
          if (0 < (int)lVar10) {
            lVar9 = (uVar5 * 0x710 + param_2 + 400 & 0x3fffffff) << 2;
            lVar12 = (lVar15 * 0x1c4 + param_2 + 400 & 0x3fffffff) << 2;
            lVar17 = lVar10;
            do {
              iVar7 = (int)lVar12;
              lVar12 = lVar12 + 0x710;
              *(undefined4 *)(*(int *)(iVar2 + 0x12d0) + (int)lVar9) =
                   *(undefined4 *)(*(int *)(iVar2 + 0x12d0) + iVar7);
              lVar9 = lVar9 + 0x710;
              lVar17 = lVar17 + -1;
            } while (lVar17 != 0);
          }
          if (iVar16 <= (int)lVar15) goto LAB_8223583c;
          goto LAB_82235888;
        }
LAB_8223583c:
        if (0 < (int)lVar10) {
          lVar15 = (uVar5 * 0x710 + param_2 + 400 & 0x3fffffff) << 2;
          do {
            *(undefined4 *)(*(int *)(iVar2 + 0x12d0) + (int)lVar15) =
                 *(undefined4 *)((int)((param_2 + 0x4b5 & 0xffffffff) << 2) + iVar2);
            lVar15 = lVar15 + 0x710;
            lVar10 = lVar10 + -1;
          } while (lVar10 != 0);
        }
        iVar16 = (int)((param_2 + 0x4b5 & 0xffffffff) << 2);
        *(int *)(iVar16 + iVar2) = *(int *)(iVar16 + iVar2) + 1;
      }
LAB_82235888:
      iVar16 = *(int *)(iVar2 + 4);
      uVar13 = uVar13 + 1;
    } while ((int)uVar13 < iVar16);
  }
  return;
code_r0x822357e0:
  lVar15 = lVar15 + 4;
  if (iVar16 <= (int)lVar15) goto LAB_8223583c;
  goto LAB_822357c4;
}

