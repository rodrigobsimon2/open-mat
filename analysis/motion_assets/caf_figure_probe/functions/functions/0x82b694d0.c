// rea decompile_all
// name: FUN_82b694d0
// address: 0x82b694d0
// body: available
// range: 0x82b694d0-0x82b6971f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b694d0(undefined8 param_1,int param_2)

{
  int iVar3;
  int iVar4;
  ulonglong uVar1;
  undefined4 *puVar5;
  longlong lVar2;
  undefined4 uVar6;
  char *pcVar7;
  undefined1 *puVar8;
  char *pcVar9;
  uint uVar10;
  int iVar11;
  double dVar12;
  double dVar13;
  
  iVar3 = FUN_82efc900();
  iVar11 = *(int *)(param_2 + 0x260);
  uVar6 = *(undefined4 *)(param_2 + 0x25c);
  if (iVar11 < 1) {
    return 0;
  }
  iVar4 = func_0x8279d3b0();
  func_0x8279c6c8();
  func_0x8279c748(1);
  uVar1 = func_0x82220188(0x224);
  if ((uVar1 & 0xffffffff) == 0) {
    puVar5 = (undefined4 *)0x0;
  }
  else {
    puVar5 = (undefined4 *)func_0x827a5c18(uVar1,uVar6,iVar11,7);
  }
  func_0x8279c748(iVar4 == 0);
  uVar1 = func_0x827a5a58(puVar5);
  if ((int)uVar1 < 0) {
    if (puVar5 != (undefined4 *)0x0) {
      (**(code **)*puVar5)(puVar5,1);
    }
    return 0;
  }
  *(int *)(iVar3 + 0xc) = (int)uVar1;
  lVar2 = uVar1 * 0x38;
  if (0x4924924 < (uVar1 & 0xffffffff)) {
    lVar2 = -1;
  }
  uVar6 = func_0x827a9df0(lVar2);
  *(undefined4 *)(iVar3 + 0x14) = uVar6;
  uVar10 = 0;
  if (*(int *)(iVar3 + 0xc) != 0) {
    iVar11 = 0;
    dVar13 = 0.0;
    do {
      puVar8 = (undefined1 *)(iVar11 + *(int *)(iVar3 + 0x14));
      *(float *)(puVar8 + 0x34) = (float)dVar13;
      *puVar8 = 0;
      *(float *)(puVar8 + 0x30) = (float)dVar13;
      *(float *)(puVar8 + 0x2c) = (float)dVar13;
      *(float *)(puVar8 + 0x28) = (float)dVar13;
      *(float *)(puVar8 + 0x24) = (float)dVar13;
      *(float *)(puVar8 + 0x20) = (float)dVar13;
      iVar4 = func_0x827a5cf0(puVar5);
      if (iVar4 == -1) break;
      iVar4 = 0x1f;
      pcVar7 = (char *)func_0x827a61a0(puVar5,0);
      pcVar9 = (char *)(iVar11 + *(int *)(iVar3 + 0x14));
      do {
        iVar4 = iVar4 + -1;
        if (*pcVar7 == '\0') break;
        *pcVar9 = *pcVar7;
        pcVar9 = pcVar9 + 1;
        pcVar7 = pcVar7 + 1;
      } while (0 < iVar4);
      *pcVar9 = '\0';
      dVar12 = (double)func_0x827a6120(puVar5,1);
      *(float *)(iVar11 + *(int *)(iVar3 + 0x14) + 0x20) = (float)dVar12;
      dVar12 = (double)func_0x827a6120(puVar5,2);
      *(float *)(iVar11 + *(int *)(iVar3 + 0x14) + 0x24) = (float)dVar12;
      dVar12 = (double)func_0x827a6120(puVar5,3);
      *(float *)(iVar11 + *(int *)(iVar3 + 0x14) + 0x28) = (float)dVar12;
      dVar12 = (double)func_0x827a6120(puVar5,4);
      *(float *)(iVar11 + *(int *)(iVar3 + 0x14) + 0x2c) = (float)dVar12;
      dVar12 = (double)func_0x827a6120(puVar5,5);
      *(float *)(iVar11 + *(int *)(iVar3 + 0x14) + 0x30) = (float)dVar12;
      dVar12 = (double)func_0x827a6120(puVar5,6);
      uVar10 = uVar10 + 1;
      iVar4 = iVar11 + *(int *)(iVar3 + 0x14);
      iVar11 = iVar11 + 0x38;
      *(float *)(iVar4 + 0x34) = (float)dVar12;
    } while (uVar10 < *(uint *)(iVar3 + 0xc));
  }
  if (puVar5 != (undefined4 *)0x0) {
    (**(code **)*puVar5)(puVar5,1);
  }
  return 1;
}

