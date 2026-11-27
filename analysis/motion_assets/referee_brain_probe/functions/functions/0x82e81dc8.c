// rea decompile_all
// name: FUN_82e81dc8
// address: 0x82e81dc8
// body: available
// range: 0x82e81dc8-0x82e8207b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fad15869365f2b8afade26ed2202f9688443486c2303621e3c8da5a86a90038
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_brain_probe/seeds.tsv (sha256 480c2545935a63211de9ff8e92744455f773dbf84825e16df1373d80c178c738: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_82e81dc8(undefined8 param_1,longlong param_2)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  char *pcVar10;
  longlong lVar9;
  int iVar11;
  uint uVar12;
  uint uVar13;
  longlong lVar14;
  uint uVar15;
  
  iVar4 = FUN_82efc8fc();
  lVar14 = param_2 + 0x18;
  lVar9 = lVar14;
  do {
    pcVar10 = (char *)lVar9;
    lVar9 = lVar9 + 1;
  } while (*pcVar10 != '\0');
  iVar5 = func_0x82ecfa88(lVar14,(lVar9 - lVar14) - 1U & 0xffffffff);
  iVar2 = (int)param_2;
  uVar13 = 0xffffffff;
  uVar15 = 0;
  uVar12 = *(int *)(iVar2 + 8) << 0x10 | *(uint *)(iVar2 + 0x10);
  if (0 < *(int *)(iVar4 + 0x20)) {
    iVar11 = *(int *)(iVar4 + 0x10);
    iVar7 = 0;
    do {
      iVar3 = iVar7 + iVar11;
      if (((uVar12 == *(uint *)(iVar3 + 0xc)) && (iVar5 == *(int *)(iVar3 + 0xb0))) &&
         ((*(int *)(iVar3 + 0x10) != 0 ||
          ((*(int *)(iVar3 + 4) != -1 || (*(int *)(iVar3 + 0x2c) != 0)))))) {
        iVar11 = iVar11 + uVar15 * 0xb8;
        *(int *)(iVar11 + 8) = *(int *)(iVar11 + 8) + 1;
        return *(uint *)(*(int *)(iVar4 + 0x10) + uVar15 * 0xb8 + 4);
      }
      if ((((uVar13 == 0xffffffff) && (*(int *)(iVar3 + 0x10) == 0)) && (*(int *)(iVar3 + 4) == -1))
         && (*(int *)(iVar3 + 0x2c) == 0)) {
        uVar13 = uVar15;
      }
      uVar15 = uVar15 + 1;
      iVar7 = iVar7 + 0xb8;
    } while ((int)uVar15 < *(int *)(iVar4 + 0x20));
    if (uVar13 != 0xffffffff) {
      uVar1 = *(ushort *)(iVar4 + 0xc);
      iVar7 = uVar13 * 0xb8;
      iVar5 = *(int *)(iVar4 + 4);
      iVar11 = iVar7 + iVar11;
      *(ushort *)(iVar4 + 0xc) = uVar1 + 1;
      *(undefined4 *)(iVar11 + 4) = 0xffffffff;
      *(undefined4 *)(iVar11 + 8) = 0;
      *(undefined4 *)(iVar11 + 0xc) = 0xffffffff;
      *(undefined4 *)(iVar11 + 0x10) = 0;
      *(undefined4 *)(iVar11 + 0x14) = 0;
      *(undefined4 *)(iVar11 + 0x18) = 0;
      uVar15 = (iVar5 << 0x10 | (uint)uVar1) << 8 | uVar13 & 0xff;
      *(undefined4 *)(iVar11 + 0x1c) = 0;
      *(undefined4 *)(iVar11 + 0x20) = 8;
      *(undefined4 *)(iVar11 + 0x24) = 0;
      *(undefined4 *)(iVar11 + 0x28) = 0xffffffff;
      *(undefined4 *)(iVar11 + 0x2c) = 0;
      *(undefined4 *)(iVar11 + 0xb0) = 0;
      *(undefined4 *)(iVar11 + 0xb4) = 0xffffffff;
      FUN_82efca20(iVar11 + 0x30,0,0x80);
      *(undefined4 *)(*(int *)(iVar4 + 0x10) + iVar7 + 8) = 1;
      *(uint *)(*(int *)(iVar4 + 0x10) + iVar7 + 4) = uVar15;
      *(uint *)(*(int *)(iVar4 + 0x10) + iVar7 + 0xc) = uVar12;
      *(undefined4 *)(*(int *)(iVar4 + 0x10) + iVar7 + 0x20) = *(undefined4 *)(iVar2 + 8);
      *(undefined4 *)(*(int *)(iVar4 + 0x10) + iVar7 + 0x24) = *(undefined4 *)(iVar2 + 0xc);
      *(undefined4 *)(*(int *)(iVar4 + 0x10) + iVar7 + 0x28) = *(undefined4 *)(iVar2 + 0x10);
      *(undefined4 *)(*(int *)(iVar4 + 0x10) + iVar7 + 0x10) = 1;
      *(undefined4 *)(*(int *)(iVar4 + 0x10) + iVar7 + 0x14) = 2;
      lVar9 = lVar14;
      do {
        pcVar10 = (char *)lVar9;
        lVar9 = lVar9 + 1;
      } while (*pcVar10 != '\0');
      uVar6 = func_0x82ecfa88(lVar14,(lVar9 - lVar14) - 1U & 0xffffffff);
      *(undefined4 *)(*(int *)(iVar4 + 0x10) + iVar7 + 0xb0) = uVar6;
      FUN_82efcac0(*(int *)(iVar4 + 0x10) + iVar7 + 0x30,lVar14,0x80);
      uVar12 = *(uint *)(iVar4 + 0x20);
      uVar8 = *(int *)(iVar4 + 0x1c) + 1;
      trapWord(6,(ulonglong)uVar12,0);
      *(short *)(*(int *)(iVar4 + 0x1c) * 2 + *(int *)(iVar4 + 0x14)) = (short)uVar13;
      trapWord(5,(ulonglong)uVar12 &
                 ~((((ulonglong)uVar8 & 0x7fffffff) << 1 | (ulonglong)(uVar8 >> 0x1f)) - 1),0xffff);
      *(uint *)(iVar4 + 0x1c) = uVar8 - ((int)uVar8 / (int)uVar12) * uVar12;
      return uVar15;
    }
  }
  return 0xffffffff;
}

