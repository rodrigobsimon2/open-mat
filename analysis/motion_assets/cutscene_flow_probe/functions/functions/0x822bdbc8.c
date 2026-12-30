// rea decompile_all
// name: FUN_822bdbc8
// address: 0x822bdbc8
// body: available
// range: 0x822bdbc8-0x822bde8b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bdbc8(undefined8 param_1,int *param_2,int param_3)

{
  int iVar1;
  longlong lVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  ulonglong uVar7;
  
  FUN_82efc90c();
  if (param_3 != 0) {
    uVar7 = (ulonglong)*(ushort *)(param_3 + 2);
    lVar2 = uVar7 << 6;
    if (0x3ffffff < uVar7) {
      lVar2 = -1;
    }
    piVar3 = (int *)func_0x827a9df0(lVar2);
    if (piVar3 == (int *)0x0) {
      piVar3 = (int *)0x0;
    }
    else if (-1 < (longlong)(uVar7 - 1)) {
      piVar5 = piVar3 + -1;
      do {
        piVar5[1] = 0;
        piVar5[2] = 0;
        piVar5[3] = 0;
        piVar5[4] = 0;
        piVar5[5] = 0;
        piVar5[6] = 0;
        piVar5[7] = 0;
        piVar5[8] = 0;
        piVar5[9] = 0;
        piVar5[10] = 0;
        piVar5[0xb] = 0;
        piVar5[0xc] = 0;
        piVar5[0xd] = 0;
        piVar5[0xe] = 0;
        piVar5[0xf] = 0;
        piVar5 = piVar5 + 0x10;
        *piVar5 = 0;
        uVar7 = uVar7 - 1;
      } while (uVar7 != 0);
    }
    param_2[1] = (int)piVar3;
    if (piVar3 != (int *)0x0) {
      *param_2 = param_3;
      iVar6 = param_3 + 4;
      iVar4 = 0;
      if (*(short *)(param_3 + 2) != 0) {
        do {
          *piVar3 = iVar6;
          piVar3[1] = iVar6 + 0x10;
          iVar6 = iVar6 + 0x30;
          iVar1 = *piVar3;
          if (((ulonglong)*(byte *)(iVar1 + 1) & 1) + (ulonglong)*(byte *)(iVar1 + 1) != 0) {
            piVar3[2] = iVar6;
            iVar6 = ((*(byte *)(iVar1 + 1) & 1) + (uint)*(byte *)(iVar1 + 1)) * 2 + iVar6;
          }
          if (*(char *)(iVar1 + 2) != '\0') {
            piVar3[3] = iVar6;
            iVar6 = (uint)*(byte *)(iVar1 + 2) * 0x10 + iVar6;
          }
          if (((ulonglong)*(byte *)(iVar1 + 3) & 1) + (ulonglong)*(byte *)(iVar1 + 3) != 0) {
            piVar3[4] = iVar6;
            iVar6 = ((*(byte *)(iVar1 + 3) & 1) + (uint)*(byte *)(iVar1 + 3)) * 2 + iVar6;
          }
          if (*(char *)(iVar1 + 4) != '\0') {
            piVar3[5] = iVar6;
            iVar6 = (uint)*(byte *)(iVar1 + 4) * 8 + iVar6;
          }
          if (*(char *)(iVar1 + 5) != '\0') {
            piVar3[6] = iVar6;
            iVar6 = (uint)*(byte *)(iVar1 + 5) * 8 + iVar6;
          }
          if (*(char *)(iVar1 + 6) != '\0') {
            piVar3[7] = iVar6;
            iVar6 = (uint)*(byte *)(iVar1 + 6) * 4 + iVar6;
          }
          if (*(char *)(iVar1 + 7) != '\0') {
            piVar3[8] = iVar6;
            iVar6 = (uint)*(byte *)(iVar1 + 7) * 8 + iVar6;
          }
          if (*(char *)(iVar1 + 8) != '\0') {
            piVar3[9] = iVar6;
            iVar6 = (uint)*(byte *)(iVar1 + 8) * 8 + iVar6;
          }
          if (*(char *)(iVar1 + 9) != '\0') {
            piVar3[10] = iVar6;
            iVar6 = (uint)*(byte *)(iVar1 + 9) * 8 + iVar6;
          }
          if (*(char *)(iVar1 + 10) != '\0') {
            piVar3[0xb] = iVar6;
            iVar6 = (uint)*(byte *)(iVar1 + 10) * 4 + iVar6;
          }
          if (*(char *)(iVar1 + 0xb) != '\0') {
            piVar3[0xc] = iVar6;
            iVar6 = (uint)*(byte *)(iVar1 + 0xb) * 8 + iVar6;
          }
          if (*(char *)(iVar1 + 0xc) != '\0') {
            piVar3[0xd] = iVar6;
            iVar6 = (uint)*(byte *)(iVar1 + 0xc) * 4 + iVar6;
          }
          if (*(char *)(iVar1 + 0xd) != '\0') {
            piVar3[0xe] = iVar6;
            iVar6 = (uint)*(byte *)(iVar1 + 0xd) * 4 + iVar6;
          }
          iVar4 = iVar4 + 1;
          piVar3 = piVar3 + 0x10;
        } while (iVar4 < (int)(uint)*(ushort *)(*param_2 + 2));
      }
    }
  }
  return;
}

