// rea decompile_all
// name: FUN_82d6b688
// address: 0x82d6b688
// body: available
// range: 0x82d6b688-0x82d6badb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d6b688(undefined8 param_1,undefined8 param_2)

{
  int iVar3;
  int iVar4;
  longlong lVar1;
  int iVar5;
  undefined8 uVar2;
  uint uVar6;
  uint uVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  float *pfVar10;
  longlong lVar11;
  ulonglong uVar12;
  uint *puVar13;
  uint *puVar14;
  ulonglong uVar15;
  double dVar16;
  double dVar17;
  
  iVar3 = FUN_82efc8e8();
  puVar13 = *(uint **)((int)param_2 + 0x3b0);
  dVar16 = 1.0;
  dVar17 = 0.0;
  if (puVar13 == (uint *)0x0) goto LAB_82d6b864;
  uVar6 = *puVar13;
  uVar12 = (ulonglong)uVar6;
  lVar11 = 0;
  iVar4 = func_0x8279d3b0();
  func_0x8279c6c8();
  func_0x8279c748(1);
  lVar1 = ((ulonglong)uVar6 & 0x3ffffff) << 6;
  if (0x3ffffff < uVar12) {
    lVar1 = -1;
  }
  iVar5 = func_0x827a9df0(lVar1);
  if (iVar5 == 0) {
    iVar5 = 0;
  }
  else if (-1 < (longlong)(uVar12 - 1)) {
    pfVar10 = (float *)(iVar5 + -0x14);
    uVar15 = uVar12;
    do {
      pfVar10[0xd] = (float)dVar17;
      pfVar10[0xe] = (float)dVar17;
      pfVar10[0xf] = (float)dVar17;
      pfVar10 = pfVar10 + 0x10;
      *pfVar10 = (float)dVar16;
      uVar15 = uVar15 - 1;
    } while (uVar15 != 0);
  }
  if (iVar4 == 0) {
    if (iVar4 == 0) {
      uVar2 = 1;
      goto LAB_82d6b75c;
    }
  }
  else {
    uVar2 = 0;
LAB_82d6b75c:
    func_0x8279c748(uVar2);
  }
  if (0 < (int)uVar6) {
    puVar14 = (uint *)(iVar5 + 8);
    puVar13 = puVar13 + 5;
    do {
      puVar14[-2] = puVar13[-1];
      puVar14[-1] = *puVar13;
      *puVar14 = puVar13[1];
      puVar14[1] = puVar13[2];
      *(undefined8 *)(puVar14 + 2) = *(undefined8 *)(puVar13 + 3);
      *(undefined8 *)(puVar14 + 4) = *(undefined8 *)(puVar13 + 5);
      *(undefined8 *)(puVar14 + 6) = *(undefined8 *)(puVar13 + 7);
      *(undefined8 *)(puVar14 + 8) = *(undefined8 *)(puVar13 + 9);
      *(undefined8 *)(puVar14 + 10) = *(undefined8 *)(puVar13 + 0xb);
      *(undefined8 *)(puVar14 + 0xc) = *(undefined8 *)(puVar13 + 0xd);
      uVar6 = func_0x82754e90(iVar3,puVar14[-2]);
      puVar14[-2] = uVar6;
      uVar7 = func_0x82d671d0(iVar3,puVar14 + -2);
      puVar14[-1] = uVar7;
      if (uVar6 != 0xffffffff) {
        lVar11 = lVar11 + 1;
        puVar14 = puVar14 + 0x10;
      }
      uVar12 = uVar12 - 1;
      puVar13 = puVar13 + 0x10;
    } while (uVar12 != 0);
  }
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar12 = func_0x8279dd90(0x38,1);
  }
  else {
    uVar12 = func_0x8279cf88(0x380);
  }
  if ((uVar12 & 0xffffffff) == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = func_0x82d51758((double)*(float *)(iVar3 + 0x120),uVar12,iVar3,iVar5,lVar11);
  }
  *(undefined4 *)(iVar3 + 0x722c) = uVar8;
  func_0x8279dfd0(iVar5,2);
LAB_82d6b864:
  puVar13 = *(uint **)((int)param_2 + 0x3ac);
  uVar12 = 0;
  puVar14 = (uint *)0x0;
  if (puVar13 != (uint *)0x0) {
    uVar12 = (ulonglong)*puVar13;
    puVar14 = puVar13 + 4;
  }
  iVar4 = func_0x8279d3b0();
  func_0x8279c6c8();
  func_0x8279c748(1);
  lVar1 = (uVar12 + 4 & 0x3ffffff) << 6;
  if (0x3ffffff < (uVar12 + 4 & 0xffffffff)) {
    lVar1 = -1;
  }
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    puVar9 = (undefined4 *)func_0x8279dd90((lVar1 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    puVar9 = (undefined4 *)func_0x8279cf88(lVar1);
  }
  if (puVar9 == (undefined4 *)0x0) {
    puVar9 = (undefined4 *)0x0;
  }
  else {
    lVar1 = uVar12 + 4;
    pfVar10 = (float *)(puVar9 + -5);
    do {
      pfVar10[0xd] = (float)dVar17;
      pfVar10[0xe] = (float)dVar17;
      pfVar10[0xf] = (float)dVar17;
      pfVar10 = pfVar10 + 0x10;
      *pfVar10 = (float)dVar16;
      lVar1 = lVar1 + -1;
    } while (lVar1 != 0);
  }
  func_0x8279c748(iVar4 == 0);
  puVar9[3] = 0;
  uVar8 = *(undefined4 *)(iVar3 + 0x594);
  puVar9[4] = (float)dVar17;
  lVar1 = 1;
  puVar9[5] = (float)dVar17;
  puVar9[6] = (float)dVar17;
  puVar9[1] = 0xffffffff;
  puVar9[2] = 0;
  puVar9[7] = (float)dVar17;
  *puVar9 = uVar8;
  puVar9[0xc] = 0x42a00000;
  puVar9[0xf] = (float)dVar17;
  puVar9[0xe] = (float)dVar17;
  puVar9[0xd] = (float)dVar17;
  if (0 < (int)uVar12) {
    puVar13 = puVar9 + 0x12;
    puVar14 = puVar14 + 1;
    do {
      puVar13[-2] = puVar14[-1];
      puVar13[-1] = *puVar14;
      *puVar13 = puVar14[1];
      puVar13[1] = puVar14[2];
      *(undefined8 *)(puVar13 + 2) = *(undefined8 *)(puVar14 + 3);
      *(undefined8 *)(puVar13 + 4) = *(undefined8 *)(puVar14 + 5);
      *(undefined8 *)(puVar13 + 6) = *(undefined8 *)(puVar14 + 7);
      *(undefined8 *)(puVar13 + 8) = *(undefined8 *)(puVar14 + 9);
      *(undefined8 *)(puVar13 + 10) = *(undefined8 *)(puVar14 + 0xb);
      *(undefined8 *)(puVar13 + 0xc) = *(undefined8 *)(puVar14 + 0xd);
      uVar6 = func_0x82754e90(iVar3,puVar13[-2]);
      puVar13[-2] = uVar6;
      uVar7 = func_0x82d671d0(iVar3,puVar13 + -2);
      puVar13[-1] = uVar7;
      if (uVar6 != 0xffffffff) {
        lVar1 = lVar1 + 1;
        puVar13 = puVar13 + 0x10;
      }
      uVar12 = uVar12 - 1;
      puVar14 = puVar14 + 0x10;
    } while (uVar12 != 0);
  }
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar12 = func_0x8279dd90(0x38,1);
  }
  else {
    uVar12 = func_0x8279cf88(0x380);
  }
  if ((uVar12 & 0xffffffff) == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = func_0x82d51758((double)*(float *)(iVar3 + 0x120),uVar12,iVar3,puVar9,lVar1);
  }
  *(undefined4 *)(iVar3 + 0x7228) = uVar8;
  func_0x8279dfd0(puVar9,2);
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar12 = func_0x8279dd90(2,1);
  }
  else {
    uVar12 = func_0x8279cf88(0x14);
  }
  if ((uVar12 & 0xffffffff) == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = func_0x82b6a128(uVar12,iVar3,param_2);
  }
  *(undefined4 *)(iVar3 + 0xee4) = uVar8;
  uVar8 = func_0x82d53958(iVar3);
  *(undefined4 *)(iVar3 + 0x7230) = uVar8;
  uVar8 = func_0x82d53a78(iVar3);
  *(undefined4 *)(iVar3 + 0x7234) = uVar8;
  return;
}

