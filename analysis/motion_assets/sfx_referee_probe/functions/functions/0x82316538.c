// rea decompile_all
// name: FUN_82316538
// address: 0x82316538
// body: available
// range: 0x82316538-0x82316a07 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82316538(undefined8 param_1,ulonglong param_2,int param_3)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  longlong lVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  undefined8 uVar17;
  uint uVar18;
  undefined8 *puVar19;
  longlong lVar20;
  ulonglong uVar21;
  longlong lVar22;
  undefined8 uStack_b8;
  undefined1 local_b0 [40];
  int local_88;
  int local_84;
  
  lVar13 = FUN_82efc8ec();
  if ((int)param_2 < 0) {
    return;
  }
  if (0x1f < (param_2 & 0xffffffff)) {
    return;
  }
  lVar20 = (param_2 + (param_2 & 0x3fffffff) * 4 & 0xfffffff) * 0x10 + lVar13;
  iVar4 = (int)lVar20;
  iVar16 = *(int *)(iVar4 + 0x28);
  if (iVar16 == 0) {
    return;
  }
  if (iVar16 == 0) {
    return;
  }
  if (iVar16 == 3) {
    return;
  }
  if (iVar16 == 4) {
    return;
  }
  uVar21 = (ulonglong)DAT_8333a048;
  if (uVar21 == 0xfe) {
    uVar21 = 0xffffffffffffffff;
  }
  iVar16 = (int)lVar13;
  func_0x82315c28((double)*(float *)(iVar16 + 0xae0),lVar13,lVar20 + 0x20);
  iVar14 = func_0x8279f748(*(undefined4 *)(iVar4 + 0x44));
  if (iVar14 != 0) {
    uVar21 = (ulonglong)*(uint *)(iVar4 + 0x44);
  }
  puVar19 = &uStack_b8;
  bVar8 = false;
  bVar7 = false;
  bVar6 = false;
  bVar5 = false;
  lVar22 = 10;
  bVar10 = false;
  bVar9 = false;
  bVar12 = false;
  bVar11 = false;
  lVar20 = lVar20 + 0x18;
  do {
    lVar20 = lVar20 + 8;
    puVar19 = puVar19 + 1;
    *puVar19 = *(undefined8 *)lVar20;
    lVar22 = lVar22 + -1;
  } while (lVar22 != 0);
  if ((param_3 == 0) && (*(int *)(iVar16 + 0xa68) == 0)) {
    iVar14 = func_0x8279f748(uVar21);
    bVar5 = bVar6;
    bVar7 = bVar8;
    bVar9 = bVar10;
    bVar11 = bVar12;
    if ((iVar14 != 0) && (*(int *)(iVar4 + 100) == 0)) {
      iVar14 = func_0x8279f778(uVar21);
      iVar15 = func_0x82ecf7c0();
      if ((iVar15 == 0) || (iVar15 = func_0x82322688(), *(int *)(iVar15 + 0x24) == 0)) {
        uVar2 = *(uint *)(iVar14 + 0xc);
      }
      else {
        uVar2 = *(uint *)(iVar14 + 0x10);
      }
      uVar18 = uVar2 & DAT_83322404;
      uVar2 = uVar2 & DAT_83322408;
      uVar3 = *(uint *)(iVar14 + 0xdc);
      if (((uVar3 & 1) == 0) && ((uVar3 & 0x10000) == 0)) {
        if (((uVar3 & 4) != 0) || ((uVar3 & 0x40000) != 0)) {
          iVar14 = *(int *)(iVar4 + 0x48) + 1;
          goto LAB_82316738;
        }
        if (((uVar3 & 8) == 0) && ((uVar3 & 0x80000) == 0)) {
          if (((uVar3 & 2) != 0) || ((uVar3 & 0x20000) != 0)) {
            *(int *)(iVar4 + 0x4c) = *(int *)(iVar4 + 0x4c) + 1;
          }
        }
        else {
          *(int *)(iVar4 + 0x4c) = *(int *)(iVar4 + 0x4c) + -1;
        }
      }
      else {
        iVar14 = *(int *)(iVar4 + 0x48) + -1;
LAB_82316738:
        *(int *)(iVar4 + 0x48) = iVar14;
      }
      if (uVar18 == 0) {
        if ((uVar2 != 0) &&
           (iVar14 = *(int *)(iVar4 + 0x30), (*(ushort *)(iVar14 + 6) & 0x200) != 0)) {
          cVar1 = *(char *)(iVar14 + 0x79);
          if ((cVar1 < 0) || ((int)(uint)*(byte *)(iVar14 + 0x7a) <= (int)cVar1)) {
            bVar6 = true;
          }
          else {
            *(int *)(iVar4 + 0x48) = (int)cVar1;
          }
          bVar12 = true;
          goto LAB_823167a8;
        }
      }
      else if ((*(ushort *)(*(int *)(iVar4 + 0x30) + 6) & 0x400) == 0) {
        bVar10 = true;
LAB_823167a8:
        bVar5 = bVar6;
        bVar7 = true;
        bVar9 = bVar10;
        bVar11 = bVar12;
      }
    }
    iVar14 = (int)*(short *)(*(int *)(iVar4 + 0x30) + 2);
    if ((0 < iVar14) && ((float)(longlong)iVar14 < *(float *)(iVar4 + 0x60))) {
      bVar5 = true;
      bVar11 = true;
      bVar9 = false;
      bVar7 = true;
    }
  }
  if ((*(int *)(iVar16 + 0xa68) != 0) &&
     ((DAT_83574a00 == 0 || (iVar14 = func_0x82ee8910(), iVar14 == 0)))) {
    *(int *)(iVar16 + 0xa68) = *(int *)(iVar16 + 0xa68) + -1;
  }
  *(float *)(iVar4 + 0x60) = *(float *)(iVar4 + 0x60) + 1.0;
  if (*(int *)(iVar4 + 0x48) < 0) {
    *(uint *)(iVar4 + 0x48) = *(byte *)(*(int *)(iVar4 + 0x30) + 0x7a) - 1;
  }
  if ((int)(uint)*(byte *)(*(int *)(iVar4 + 0x30) + 0x7a) <= *(int *)(iVar4 + 0x48)) {
    *(undefined4 *)(iVar4 + 0x48) = 0;
  }
  if (*(int *)(iVar4 + 0x4c) < 0) {
    *(int *)(iVar4 + 0x4c) = *(int *)(iVar4 + 0x34) + -1;
  }
  if (*(int *)(iVar4 + 0x34) <= *(int *)(iVar4 + 0x4c)) {
    *(undefined4 *)(iVar4 + 0x4c) = 0;
  }
  if (bVar5) {
    *(int *)(iVar4 + 0x4c) = local_84;
    *(int *)(iVar4 + 0x48) = local_88;
  }
  iVar16 = func_0x8279f748(uVar21);
  if (iVar16 != 0) {
    iVar16 = func_0x8279f778(uVar21);
    if (*(int *)(iVar4 + 0x4c) == local_84) {
      if (((*(int *)(iVar4 + 0x48) == local_88) ||
          ((((uVar2 = *(uint *)(iVar16 + 0xdc), (uVar2 & 1) == 0 && ((uVar2 & 0x10000) == 0)) &&
            ((uVar2 & 4) == 0)) && ((uVar2 & 0x40000) == 0)))) ||
         ((*(int *)(iVar4 + 0x48) == -1 || (local_88 == -1)))) goto LAB_8231697c;
      uVar17 = 0x7c504b7d;
    }
    else {
      uVar2 = *(uint *)(iVar16 + 0xdc);
      if ((((uVar2 & 8) == 0) && ((uVar2 & 0x80000) == 0)) &&
         (((uVar2 & 2) == 0 && ((uVar2 & 0x20000) == 0)))) goto LAB_8231697c;
      uVar17 = 0x73da6a2a;
    }
    FUN_827d26f8(DAT_833dfa84,uVar17,3);
  }
LAB_8231697c:
  func_0x82314e68(lVar13,param_2,local_b0);
  if (bVar7) {
    func_0x82314cf8(lVar13);
    if (*(int *)(iVar4 + 0x28) != 4) {
      *(undefined4 *)(iVar4 + 0x28) = 3;
    }
    if (bVar5) {
      *(undefined4 *)(iVar4 + 0x48) = 0xffffffff;
    }
    if (bVar9) {
      FUN_827d26f8(DAT_833dfa84,0x3e2ab9ba,3);
    }
    else if (bVar11) {
      FUN_827d26f8(DAT_833dfa84,0xadf721a,3);
    }
  }
  return;
}

