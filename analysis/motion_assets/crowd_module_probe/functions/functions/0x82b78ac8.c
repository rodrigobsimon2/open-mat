// rea decompile_all
// name: FUN_82b78ac8
// address: 0x82b78ac8
// body: available
// range: 0x82b78ac8-0x82b78f63 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b78ac8(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  char *pcVar4;
  undefined4 uVar5;
  int in_r0;
  int iVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  undefined1 *puVar12;
  undefined4 *puVar13;
  int iVar14;
  int iVar15;
  int *piVar16;
  longlong lVar17;
  double dVar18;
  double dVar19;
  undefined1 auVar20 [16];
  undefined4 uStack_d4;
  int local_d0 [52];
  
  iVar6 = FUN_82efc8e4();
  puVar11 = &uStack_d4;
  lVar17 = 0x14;
  do {
    puVar11 = puVar11 + 1;
    *puVar11 = 0;
    lVar17 = lVar17 + -1;
  } while (lVar17 != 0);
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90(0xa0,2);
  }
  else {
    iVar7 = func_0x8279cf88(0xa00);
  }
  piVar16 = (int *)(iVar6 + 0x3649c);
  *piVar16 = iVar7;
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90(0xa0,2);
  }
  else {
    iVar7 = func_0x8279cf88(0xa00);
  }
  auVar20 = vectorSplatImmediateSignedWord128(0);
  piVar8 = (int *)(iVar6 + 0x364a0);
  auVar20 = vectorUnpackD3D128(auVar20,4);
  iVar14 = 0;
  lVar17 = 0x10;
  *piVar8 = iVar7;
  uVar3 = auVar20._12_4_;
  dVar19 = 0.0;
  uVar5 = auVar20._8_4_;
  do {
    puVar12 = (undefined1 *)(*piVar16 + iVar14);
    *(undefined4 *)(puVar12 + 0xc) = 0;
    *(undefined4 *)(puVar12 + 0x14) = 0;
    *puVar12 = 0;
    *(undefined4 *)(puVar12 + 0x30) = 0;
    puVar12[1] = 0;
    *(undefined4 *)(puVar12 + 0x34) = 0;
    puVar12[2] = 0;
    *(undefined4 *)(puVar12 + 0x38) = 0;
    *(undefined2 *)(puVar12 + 6) = 0xffff;
    *(undefined4 *)(puVar12 + 0x40) = 0;
    *(undefined4 *)(puVar12 + 0x10) = 0xffffffff;
    *(undefined4 *)(puVar12 + 0x44) = 0;
    *(undefined4 *)(puVar12 + 0x48) = 0;
    *(undefined4 *)(puVar12 + 0x18) = 0xffffffff;
    *(undefined4 *)(puVar12 + 0x1c) = 0xffffffff;
    puVar12[3] = 0;
    puVar12[4] = 0;
    *(undefined2 *)(puVar12 + 8) = 0;
    *(undefined2 *)(puVar12 + 10) = 0;
    *(undefined4 *)(puVar12 + 0x20) = 0xffffffff;
    puVar12[0x90] = 0xff;
    puVar12[0x91] = 0xff;
    puVar12[0x92] = 0xff;
    puVar12[0x93] = 0xff;
    puVar11 = (undefined4 *)((uint)(puVar12 + in_r0 + 0x50) & 0xfffffff0);
    *puVar11 = uVar3;
    puVar11[1] = uVar3;
    puVar11[2] = uVar3;
    puVar11[3] = uVar3;
    puVar11 = (undefined4 *)((uint)(puVar12 + 0x60) & 0xfffffff0);
    *puVar11 = uVar3;
    puVar11[1] = uVar3;
    puVar11[2] = uVar3;
    puVar11[3] = uVar5;
    puVar11 = (undefined4 *)((uint)(puVar12 + 0x70) & 0xfffffff0);
    *puVar11 = uVar3;
    puVar11[1] = uVar3;
    puVar11[2] = uVar3;
    puVar11[3] = uVar5;
    puVar11 = (undefined4 *)((uint)(puVar12 + 0x80) & 0xfffffff0);
    *puVar11 = uVar3;
    puVar11[1] = uVar3;
    puVar11[2] = uVar3;
    puVar11[3] = uVar5;
    *(undefined2 *)(puVar12 + 0x94) = 0xffff;
    *(undefined2 *)(puVar12 + 0x96) = 0xffff;
    puVar12[5] = 0;
    *(undefined4 *)(puVar12 + 0x24) = 0;
    puVar12 = (undefined1 *)(*piVar8 + iVar14);
    *(undefined4 *)(puVar12 + 0xc) = 0;
    *(undefined4 *)(puVar12 + 0x14) = 0;
    *puVar12 = 0;
    *(undefined4 *)(puVar12 + 0x30) = 0;
    puVar12[1] = 0;
    *(undefined4 *)(puVar12 + 0x34) = 0;
    puVar12[2] = 0;
    *(undefined4 *)(puVar12 + 0x38) = 0;
    *(undefined2 *)(puVar12 + 6) = 0xffff;
    *(undefined4 *)(puVar12 + 0x40) = 0;
    *(undefined4 *)(puVar12 + 0x10) = 0xffffffff;
    *(undefined4 *)(puVar12 + 0x44) = 0;
    *(undefined4 *)(puVar12 + 0x18) = 0xffffffff;
    *(undefined4 *)(puVar12 + 0x48) = 0;
    *(undefined4 *)(puVar12 + 0x1c) = 0xffffffff;
    puVar12[3] = 0;
    iVar14 = iVar14 + 0xa0;
    puVar12[4] = 0;
    *(undefined2 *)(puVar12 + 8) = 0;
    *(undefined2 *)(puVar12 + 10) = 0;
    *(undefined4 *)(puVar12 + 0x20) = 0xffffffff;
    puVar12[0x90] = 0xff;
    puVar12[0x91] = 0xff;
    puVar12[0x92] = 0xff;
    puVar12[0x93] = 0xff;
    puVar11 = (undefined4 *)((uint)(puVar12 + in_r0 + 0x50) & 0xfffffff0);
    *puVar11 = uVar3;
    puVar11[1] = uVar3;
    puVar11[2] = uVar3;
    puVar11[3] = uVar3;
    puVar11 = (undefined4 *)((uint)(puVar12 + 0x60) & 0xfffffff0);
    *puVar11 = uVar3;
    puVar11[1] = uVar3;
    puVar11[2] = uVar3;
    puVar11[3] = uVar5;
    puVar11 = (undefined4 *)((uint)(puVar12 + 0x70) & 0xfffffff0);
    *puVar11 = uVar3;
    puVar11[1] = uVar3;
    puVar11[2] = uVar3;
    puVar11[3] = uVar5;
    puVar11 = (undefined4 *)((uint)(puVar12 + 0x80) & 0xfffffff0);
    *puVar11 = uVar3;
    puVar11[1] = uVar3;
    puVar11[2] = uVar3;
    puVar11[3] = uVar5;
    *(undefined2 *)(puVar12 + 0x94) = 0xffff;
    *(undefined2 *)(puVar12 + 0x96) = 0xffff;
    puVar12[5] = 0;
    *(undefined4 *)(puVar12 + 0x24) = 0;
    lVar17 = lVar17 + -1;
  } while (lVar17 != 0);
  iVar7 = *piVar16;
  iVar14 = *piVar8;
  dVar18 = 1.0;
  iVar15 = 0;
  piVar16 = (int *)(iVar6 + 0x361a4);
LAB_82b78cfc:
  piVar16[-1] = iVar7;
  iVar7 = iVar7 + 0xa0;
  *piVar16 = iVar14;
  iVar14 = iVar14 + 0xa0;
  piVar16[1] = *(int *)(iVar6 + 0x1674);
  if ((piVar16[-1] != 0) && (*(int *)(iVar6 + 0x166c) != 0)) {
    func_0x82b71090();
  }
  if ((*piVar16 != 0) && (*(int *)(iVar6 + 0x1670) != 0)) {
    func_0x82b71090();
  }
  iVar9 = 0;
  piVar16[2] = *(int *)(iVar6 + 0x1678);
  piVar16[3] = *(int *)(iVar6 + 0x167c);
  piVar16[4] = *(int *)(iVar6 + 0x1680);
  piVar16[5] = *(int *)(iVar6 + 0x1684);
  piVar16[6] = *(int *)(iVar6 + 0x1688);
  piVar16[7] = *(int *)(iVar6 + 0x168c);
  piVar16[8] = *(int *)(iVar6 + 0x1690);
  piVar16[9] = *(int *)(iVar6 + 0x1694);
  if (*(int *)(iVar6 + 0x1664) < 1) {
    return;
  }
  puVar11 = (undefined4 *)(iVar6 + 0x166c);
  do {
    pcVar4 = (char *)*puVar11;
    cVar2 = *pcVar4;
    if (cVar2 == '\a') {
      bVar1 = pcVar4[2] == '\x02';
    }
    else {
      bVar1 = cVar2 == -1;
    }
    if (!bVar1) {
      iVar10 = 0;
      if (iVar15 < 1) break;
      puVar13 = (undefined4 *)(iVar6 + 0x361a0);
      while ((cVar2 != *(char *)*puVar13 || (pcVar4[2] != ((char *)*puVar13)[2]))) {
        iVar10 = iVar10 + 1;
        puVar13 = puVar13 + 0xc;
        if (iVar15 <= iVar10) goto LAB_82b78e10;
      }
    }
    iVar9 = iVar9 + 1;
    puVar11 = puVar11 + 0xc;
    if (*(int *)(iVar6 + 0x1664) <= iVar9) {
      return;
    }
  } while( true );
LAB_82b78e10:
  iVar9 = iVar9 * 0x30 + iVar6;
  piVar16[1] = *(int *)(iVar9 + 0x1674);
  if ((piVar16[-1] != 0) && (*(int *)(iVar9 + 0x166c) != 0)) {
    func_0x82b71090();
  }
  if ((*piVar16 != 0) && (*(int *)(iVar9 + 0x1670) != 0)) {
    func_0x82b71090();
  }
  piVar16[2] = *(int *)(iVar9 + 0x1678);
  piVar16[3] = *(int *)(iVar9 + 0x167c);
  piVar16[4] = *(int *)(iVar9 + 0x1680);
  piVar16[5] = *(int *)(iVar9 + 0x1684);
  piVar16[6] = *(int *)(iVar9 + 0x1688);
  piVar16[7] = *(int *)(iVar9 + 0x168c);
  piVar16[8] = *(int *)(iVar9 + 0x1690);
  piVar16[9] = *(int *)(iVar9 + 0x1694);
  *(int *)(iVar6 + 0x36198) = *(int *)(iVar6 + 0x36198) + 1;
  iVar9 = piVar16[-1];
  *(float *)(iVar9 + 0x34) = (float)dVar19;
  *(float *)(iVar9 + 0x38) = (float)dVar19;
  *(float *)(iVar9 + 0x30) = (float)dVar19;
  *(float *)(iVar9 + 0x3c) = (float)dVar18;
  uVar3 = *(undefined4 *)(pcVar4 + 0x48);
  *(undefined4 *)(iVar9 + 0x40) = *(undefined4 *)(pcVar4 + 0x40);
  *(float *)(iVar9 + 0x44) = (float)dVar19;
  *(undefined4 *)(iVar9 + 0x48) = uVar3;
  *(float *)(iVar9 + 0x4c) = (float)dVar18;
  func_0x8279ec00(iVar9 + 0x50,iVar9 + 0x40);
  iVar15 = iVar15 + 1;
  *(undefined1 *)(piVar16[-1] + 0x90) = 0xff;
  iVar10 = local_d0[cVar2];
  *(undefined1 *)(piVar16[-1] + 0x91) = 0xff;
  *(undefined1 *)(piVar16[-1] + 0x92) = 0xff;
  *(undefined1 *)(piVar16[-1] + 0x93) = 0xff;
  iVar9 = piVar16[-1];
  piVar16 = piVar16 + 0xc;
  local_d0[cVar2] = iVar10 + 1;
  *(int *)(iVar9 + 0x20) = iVar10;
  if (0xf < iVar15) {
    return;
  }
  goto LAB_82b78cfc;
}

