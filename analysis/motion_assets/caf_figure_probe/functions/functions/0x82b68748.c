// rea decompile_all
// name: FUN_82b68748
// address: 0x82b68748
// body: available
// range: 0x82b68748-0x82b68a87 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b68748(undefined8 param_1,int param_2)

{
  char cVar1;
  char cVar2;
  int iVar4;
  int iVar5;
  ulonglong uVar3;
  undefined4 *puVar6;
  int iVar7;
  char *pcVar8;
  undefined4 uVar9;
  int iVar10;
  char *pcVar11;
  char *pcVar12;
  int iVar13;
  double dVar14;
  
  iVar4 = FUN_82efc8ec();
  iVar7 = *(int *)(param_2 + 0x26c);
  uVar9 = *(undefined4 *)(param_2 + 0x268);
  if (iVar7 < 1) {
    return 0;
  }
  iVar5 = func_0x8279d3b0();
  func_0x8279c6c8();
  func_0x8279c748(1);
  uVar3 = func_0x82220188(0x224);
  if ((uVar3 & 0xffffffff) == 0) {
    puVar6 = (undefined4 *)0x0;
  }
  else {
    puVar6 = (undefined4 *)func_0x827a5c18(uVar3,uVar9,iVar7,7);
  }
  func_0x8279c748(iVar5 == 0);
  iVar7 = func_0x827a5cf0(puVar6);
  if (iVar7 != -1) {
    while (((iVar7 = func_0x827a5fa8(puVar6,0), -1 < iVar7 && (iVar7 < 0x10)) &&
           (iVar5 = func_0x827a5cf0(puVar6), iVar5 != -1))) {
      pcVar8 = (char *)func_0x827a61a0(puVar6,0);
      pcVar12 = "{";
      do {
        cVar1 = *pcVar8;
        cVar2 = *pcVar12;
        if (cVar1 == '\0') break;
        pcVar8 = pcVar8 + 1;
        pcVar12 = pcVar12 + 1;
      } while (cVar1 == cVar2);
      if ((cVar1 != cVar2) || (iVar5 = func_0x827a5cf0(puVar6), iVar5 == -1)) break;
      pcVar8 = (char *)func_0x827a61a0(puVar6,0);
      pcVar12 = "Frame";
      do {
        cVar1 = *pcVar8;
        cVar2 = *pcVar12;
        if (cVar1 == '\0') break;
        pcVar8 = pcVar8 + 1;
        pcVar12 = pcVar12 + 1;
      } while (cVar1 == cVar2);
      if (cVar1 != cVar2) break;
      iVar5 = iVar7 * 0x500 + iVar4;
      uVar9 = func_0x827a5fa8(puVar6,1);
      *(undefined4 *)(iVar5 + 0x54) = uVar9;
      iVar10 = func_0x827a5cf0(puVar6);
      if (iVar10 == -1) break;
      pcVar8 = (char *)func_0x827a61a0(puVar6,0);
      pcVar12 = "TransVector";
      do {
        cVar1 = *pcVar8;
        cVar2 = *pcVar12;
        if (cVar1 == '\0') break;
        pcVar8 = pcVar8 + 1;
        pcVar12 = pcVar12 + 1;
      } while (cVar1 == cVar2);
      if (cVar1 != cVar2) break;
      dVar14 = (double)func_0x827a6120(puVar6,1);
      *(float *)(iVar5 + 0x40) = (float)dVar14;
      dVar14 = (double)func_0x827a6120(puVar6,2);
      *(float *)(iVar5 + 0x44) = (float)dVar14;
      dVar14 = (double)func_0x827a6120(puVar6,3);
      *(float *)(iVar5 + 0x48) = (float)dVar14;
      dVar14 = (double)func_0x827a6120(puVar6,4);
      *(float *)(iVar5 + 0x50) = (float)dVar14;
      iVar5 = 0;
      do {
        iVar10 = func_0x827a5cf0(puVar6);
        if (iVar10 == -1) break;
        iVar10 = iVar5 + iVar7 * 0x500 + iVar4;
        pcVar11 = (char *)(iVar10 + 0x58);
        iVar13 = 0x1f;
        pcVar8 = (char *)func_0x827a61a0(puVar6,0);
        pcVar12 = pcVar11;
        do {
          iVar13 = iVar13 + -1;
          if (*pcVar8 == '\0') break;
          *pcVar12 = *pcVar8;
          pcVar12 = pcVar12 + 1;
          pcVar8 = pcVar8 + 1;
        } while (0 < iVar13);
        *pcVar12 = '\0';
        pcVar12 = "}";
        do {
          cVar1 = *pcVar11;
          cVar2 = *pcVar12;
          if (cVar1 == '\0') break;
          pcVar11 = pcVar11 + 1;
          pcVar12 = pcVar12 + 1;
        } while (cVar1 == cVar2);
        if (cVar1 == cVar2) break;
        dVar14 = (double)func_0x827a6120(puVar6,1);
        *(float *)(iVar10 + 0x78) = (float)dVar14;
        uVar9 = func_0x827a5fa8(puVar6,2);
        *(undefined4 *)(iVar10 + 0x80) = uVar9;
        uVar9 = func_0x827a5fa8(puVar6,3);
        *(undefined4 *)(iVar10 + 0x84) = uVar9;
        dVar14 = (double)func_0x827a6120(puVar6,4);
        iVar5 = iVar5 + 0x30;
        *(float *)(iVar10 + 0x7c) = (float)dVar14;
      } while (iVar5 < 0x4e0);
      iVar7 = func_0x827a5cf0(puVar6);
      if (iVar7 == -1) break;
    }
  }
  if (puVar6 != (undefined4 *)0x0) {
    (**(code **)*puVar6)(puVar6,1);
  }
  return 1;
}

