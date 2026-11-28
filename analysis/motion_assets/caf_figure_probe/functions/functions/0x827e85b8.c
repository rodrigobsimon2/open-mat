// rea decompile_all
// name: FUN_827e85b8
// address: 0x827e85b8
// body: available
// range: 0x827e85b8-0x827e8acb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827e85b8(undefined8 param_1,undefined8 param_2,longlong param_3,undefined8 param_4)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  float fVar5;
  uint uVar6;
  int iVar7;
  undefined2 uVar13;
  uint uVar8;
  int iVar9;
  char *pcVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  ulonglong uVar14;
  longlong lVar15;
  uint uVar16;
  char *pcVar17;
  longlong lVar18;
  
  iVar7 = FUN_82efc8fc();
  func_0x82ecf0e8();
  func_0x8279fe68(iVar7 + 0xc,0x19,param_3 + 100);
  func_0x8279fe68(iVar7 + 0x3e,0x19,param_3 + 0x7d);
  func_0x8279fe68(iVar7 + 0x57,0x20,param_3 + 0x96);
  lVar15 = param_3 + 0x10;
  puVar12 = (undefined4 *)(iVar7 + 0x9c);
  lVar18 = 5;
  iVar3 = (int)param_3;
  *(undefined4 *)(iVar7 + 0x9c) = *(undefined4 *)(iVar3 + 0x10);
  do {
    lVar15 = lVar15 + 4;
    puVar12 = puVar12 + 1;
    *puVar12 = *(undefined4 *)lVar15;
    lVar18 = lVar18 + -1;
  } while (lVar18 != 0);
  uVar13 = func_0x82ed4098(iVar7 + 0x9c);
  *(undefined2 *)(iVar7 + 0x178) = uVar13;
  uVar8 = *(uint *)(iVar3 + 4);
  *(uint *)(iVar7 + 0xc4) =
       (uint)(((ulonglong)uVar8 & 0x38000) << 5) | *(uint *)(iVar7 + 0xc4) & 0xfe0fffff;
  uVar8 = func_0x82ecf2b0(((ulonglong)uVar8 & 0x38000) >> 0xf);
  *(uint *)(iVar7 + 0xc4) = (uVar8 & 0x1f) << 0xf | *(uint *)(iVar7 + 0xc4) & 0xfff07fff;
  uVar8 = (*(uint *)(iVar3 + 4) >> 0x1a) + 0xa5;
  *(uint *)(iVar7 + 0xb8) = uVar8 * 0x400000 | *(uint *)(iVar7 + 0xb8) & 0x3fffff;
  uVar14 = (longlong)((float)uVar8 * 0.39370078) & 0xffffffff;
  lVar15 = uVar14 - ((uVar14 / 0xc) * 0xc & 0xfffffffc);
  if ((int)lVar15 < 10) {
    *(uint *)(iVar7 + 0xb4) =
         (uint)((((uVar14 / 0xc) * 10 & 0xfffffffe) + lVar15 & 0xffffffff) << 0x16) |
         *(uint *)(iVar7 + 0xb4) & 0x3fffff;
  }
  else {
    *(uint *)(iVar7 + 0xb4) =
         (uint)(((uVar14 / 0xc) * 100 + lVar15 & 0xffffffff) << 0x16) |
         *(uint *)(iVar7 + 0xb4) & 0x3fffff;
  }
  *(uint *)(iVar7 + 0xb4) =
       ((*(uint *)(iVar3 + 4) >> 0x12 & 0xff) + 0x87) * 0x2800 & 0x3ff800 |
       *(uint *)(iVar7 + 0xb4) & 0xffc003ff;
  uVar8 = func_0x827ea7b8(param_2,uVar8,*(uint *)(iVar7 + 0xc4) >> 0x14 & 0x1f);
  *(uint *)(iVar7 + 0xb8) = (uVar8 & 0x3ff) << 0xc | *(uint *)(iVar7 + 0xb8) & 0xffc00fff;
  fVar5 = (float)((*(uint *)(iVar3 + 4) >> 0x1a) + 0xa5) * 0.0054054055;
  *(float *)(iVar7 + 0x184) = fVar5;
  *(float *)(iVar7 + 0x188) = fVar5;
  *(uint *)(iVar3 + 0x2b4) = *(uint *)(iVar3 + 0x2b4) & 0xffff03ff | *(ushort *)(iVar3 + 4) & 0xfc00
  ;
  uVar8 = *(uint *)(iVar7 + 0xc4);
  uVar14 = (ulonglong)(*(float *)(iVar7 + 0x184) * 74.0);
  *(uint *)(iVar7 + 0xb4) =
       (uint)(((uVar14 & 0xffffffff) + (uVar14 & 0x3fffffff) * 4 & 0xffffffff) << 1) & 0x3fe |
       *(uint *)(iVar7 + 0xb4) & 0xfffffc00;
  uVar16 = (*(uint *)(iVar3 + 8) >> 2 & 0x3e000000) + 0x24000000;
  *(uint *)(iVar7 + 0xc4) = uVar8 & 0x1ffffff | uVar16;
  *(uint *)(iVar7 + 0xc0) =
       (*(uint *)(iVar3 + 8) & 0xf) << 0x16 | *(uint *)(iVar7 + 0xc0) & 0xfc3fffff;
  *(undefined4 *)(iVar7 + 0x94) = 3;
  *(uint *)(iVar7 + 0xcc) =
       *(int *)(&UNK_820f276c + (*(ushort *)(iVar3 + 0x2b4) & 0xf) * 4) << 0x16 |
       *(uint *)(iVar7 + 0xcc) & 0x3fffff;
  uVar6 = *(uint *)(iVar3 + 8) >> 0x19 & 2;
  *(uint *)(iVar7 + 0xc4) = uVar6 | uVar8 & 0x1fffffd | uVar16;
  uVar4 = *(uint *)(iVar3 + 4) >> 0xd;
  uVar2 = *(uint *)(iVar7 + 0x120);
  *(uint *)(iVar7 + 200) = *(uint *)(iVar7 + 200) | 6;
  *(uint *)(iVar7 + 0xc4) =
       uVar6 | uVar8 & 0x1fffff8 | uVar16 | ((int)(uVar4 & 3) >> 1) << 2 | uVar4 & 1;
  uVar14 = (ulonglong)(*(uint *)(iVar3 + 8) >> 3) & 0x7fc000;
  uVar8 = (uint)uVar14;
  *(uint *)(iVar7 + 0x120) = uVar8 | uVar2 & 0xff803fff;
  *(uint *)(iVar7 + 0x120) = (*(uint *)(iVar3 + 8) & 0x1ff00) << 0xf | uVar8 | uVar2 & 0x3fff;
  iVar9 = func_0x82ef3f78(uVar14 >> 0xe);
  if (iVar9 == 0) {
    *(undefined4 *)(iVar7 + 0xd4) = 0;
    *(uint *)(iVar7 + 0xc0) = *(uint *)(iVar7 + 0xc0) & 0xffffc0ff;
  }
  else {
    uVar8 = func_0x82ef3eb0(*(undefined4 *)(iVar9 + 8));
    *(uint *)(iVar7 + 0xc0) = (uVar8 & 0x3f) << 8 | *(uint *)(iVar7 + 0xc0) & 0xffffc0ff;
    pcVar10 = (char *)func_0x82ef3f60(*(undefined4 *)(iVar9 + 8));
    pcVar17 = pcVar10;
    if (pcVar10 == (char *)0x0) {
      uVar11 = func_0x82ecfa88(0,0);
      *(undefined4 *)(iVar7 + 0xd4) = uVar11;
    }
    else {
      do {
        cVar1 = *pcVar17;
        pcVar17 = pcVar17 + 1;
      } while (cVar1 != '\0');
      uVar11 = func_0x82ecfa88(pcVar10,pcVar17 + (-1 - (int)pcVar10));
      *(undefined4 *)(iVar7 + 0xd4) = uVar11;
    }
  }
  *(undefined4 *)(iVar7 + 0x78) = 0;
  if ((*(uint *)(iVar3 + 0x2b4) & 0x3f8) == 0) {
    *(uint *)(iVar3 + 0x2b4) = *(uint *)(iVar3 + 0x2b4) & 0xfffffc07 | 8;
  }
  if (DAT_83574a28 == 0) {
    *(undefined4 *)(iVar7 + 0x7c) = 0;
    *(undefined4 *)(iVar7 + 0x80) = 0;
    *(undefined4 *)(iVar7 + 0x84) = 0;
  }
  else {
    puVar12 = (undefined4 *)func_0x827ee068(DAT_83574a28,*(undefined1 *)(iVar3 + 0xc));
    if (puVar12 == (undefined4 *)0x0) {
      uVar11 = 0;
    }
    else {
      uVar11 = *puVar12;
    }
    *(undefined4 *)(iVar7 + 0x7c) = uVar11;
    puVar12 = (undefined4 *)func_0x827ee090(DAT_83574a28,*(undefined1 *)(iVar3 + 0xd));
    if (puVar12 == (undefined4 *)0x0) {
      uVar11 = 0;
    }
    else {
      uVar11 = *puVar12;
    }
    *(undefined4 *)(iVar7 + 0x80) = uVar11;
    puVar12 = (undefined4 *)func_0x827ee0b8(DAT_83574a28,*(uint *)(iVar3 + 0x2b4) >> 3 & 0x7f);
    if (puVar12 == (undefined4 *)0x0) {
      *(undefined4 *)(iVar7 + 0x84) = 0;
    }
    else {
      *(undefined4 *)(iVar7 + 0x84) = *puVar12;
    }
  }
  iVar9 = func_0x82ef3fc8(*(uint *)(iVar3 + 8) >> 8 & 0x1ff);
  if (iVar9 == 0) {
    uVar11 = 0;
  }
  else {
    uVar11 = *(undefined4 *)(iVar9 + 0x10);
  }
  *(undefined4 *)(iVar7 + 0xe0) = uVar11;
  iVar9 = func_0x82ef3f78(*(uint *)(iVar3 + 8) >> 0x11 & 0x1ff);
  if (iVar9 == 0) {
    uVar11 = 0;
  }
  else {
    uVar11 = *(undefined4 *)(iVar9 + 0x10);
  }
  *(undefined4 *)(iVar7 + 0xe4) = uVar11;
  *(uint *)(iVar7 + 0x120) =
       (*(uint *)(iVar3 + 8) & 0xe0) << 6 | *(uint *)(iVar7 + 0x120) & 0xffffc7ff;
  iVar3 = (*(int *)((int)param_2 + 0x180) << 0x12) >> 0x18;
  if (iVar3 < 6) {
    if (-0x12 < iVar3) {
      *(uint *)(iVar7 + 0xd0) = *(uint *)(iVar7 + 0xd0) & 0xfc7fffff | 0x1000000;
      goto LAB_827e8a6c;
    }
    if (-0x32 < iVar3) {
      *(uint *)(iVar7 + 0xd0) = *(uint *)(iVar7 + 0xd0) & 0xfc7fffff | 0x800000;
      goto LAB_827e8a6c;
    }
  }
  *(uint *)(iVar7 + 0xd0) = *(uint *)(iVar7 + 0xd0) & 0xfc7fffff;
LAB_827e8a6c:
  FUN_82efcac0(iVar7 + 0x128,param_3 + 0x28,0x3c);
  *(undefined4 *)(iVar7 + 0x11c) = 0;
  *(uint *)(iVar7 + 0xcc) = *(uint *)(iVar7 + 0xcc) & 0xffc1ffff;
  FUN_82efca20(iVar7 + 0x25,0,0x19);
  uVar11 = FUN_827e8490(param_3,param_4);
  *(undefined4 *)(iVar7 + 0x88) = uVar11;
  *(uint *)(iVar7 + 0x124) = *(uint *)(iVar7 + 0x124) & 0x3fffff;
  func_0x827eb220(iVar7,param_2);
  return;
}

