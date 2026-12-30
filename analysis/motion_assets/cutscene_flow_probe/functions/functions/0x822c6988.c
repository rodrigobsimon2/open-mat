// rea decompile_all
// name: FUN_822c6988
// address: 0x822c6988
// body: available
// range: 0x822c6988-0x822c6aef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c6988(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  longlong lVar5;
  
  piVar2 = (int *)FUN_82efc904();
  iVar3 = func_0x82bcca60(DAT_83574a0c);
  piVar1 = DAT_83574a0c;
  if (iVar3 == 0) {
    lVar5 = 0;
    piVar2 = piVar2 + 9;
    do {
      iVar3 = func_0x82bccc20(DAT_83574a0c,lVar5);
      if (iVar3 != 0) {
        func_0x827a9038(DAT_83574a0c);
        *piVar2 = 9999;
      }
      lVar5 = lVar5 + 1;
      piVar2 = piVar2 + 1;
    } while ((int)lVar5 < 10);
  }
  else if ((piVar2[2] & 0x400000U) == 0) {
    lVar5 = 0;
    piVar4 = piVar2 + 9;
    do {
      iVar3 = func_0x822281d0(piVar1,lVar5);
      if (((iVar3 == -1) || (piVar1[iVar3 + 6] == 0)) && (*piVar4 != 9999)) {
        iVar3 = piVar1[0x12];
        piVar1[0x12] = 2;
        (**(code **)(*DAT_83574a0c + 0x18))
                  (DAT_83574a0c,lVar5,
                   (ulonglong)*(uint *)((int)((lVar5 + 9U & 0xffffffff) << 2) + (int)piVar2) * 100,
                   *(undefined4 *)((int)((lVar5 + 0x1dU & 0xffffffff) << 2) + (int)piVar2),
                   0xffffffffffffffff,0x2f69,0xffffffffffffffff);
        DAT_83574a0c[0x12] = iVar3;
        *(ushort *)(piVar2 + 5) = (ushort)(1 << ((uint)lVar5 & 0x3f)) | *(ushort *)(piVar2 + 5);
        return;
      }
      lVar5 = lVar5 + 1;
      piVar4 = piVar4 + 1;
    } while ((int)lVar5 < 10);
    *piVar2 = *piVar2 + 1;
  }
  else {
    *piVar2 = 0x18;
    piVar2[2] = piVar2[2] & 0xffafffff;
  }
  return;
}

