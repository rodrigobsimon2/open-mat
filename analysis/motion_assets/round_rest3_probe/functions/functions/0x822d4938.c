// rea decompile_all
// name: FUN_822d4938
// address: 0x822d4938
// body: available
// range: 0x822d4938-0x822d4c43 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822d4938(void)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar6;
  undefined8 uVar5;
  int iVar7;
  longlong lVar8;
  int iVar9;
  longlong lVar10;
  code *pcVar11;
  
  iVar6 = FUN_82efc8f0();
  if (uRam8326f29c != 1) {
    lVar8 = 0;
  }
  else {
    lVar8 = 7;
  }
  uRam8326f29c = (uint)(uRam8326f29c != 1);
  do {
    lVar10 = lVar8;
    iVar9 = (int)lVar10;
    if (uRam8326f29c == 1) {
      if (7 < iVar9) {
        return;
      }
      lVar8 = lVar10 + 1;
    }
    else {
      if (iVar9 < 0) {
        return;
      }
      lVar8 = lVar10 + -1;
    }
    iVar4 = iVar9 * 0x54 + iVar6;
    if (*(int *)(iVar4 + 0x3e0) == 4) {
      uVar1 = *(undefined4 *)(iVar4 + 0x3ec);
      uVar5 = func_0x8225d470();
      iVar7 = func_0x8225db90(uVar5,uVar1);
      if (((iVar7 == 0) && (*(int *)(iVar4 + 0x3f4) == 0)) &&
         (iVar7 = *(int *)(iVar4 + 0x3ec), -1 < iVar7)) {
        uVar5 = func_0x8225d470();
        iVar7 = func_0x8225dcb0(uVar5,iVar7);
        if (iVar7 != 0) {
          *(undefined4 *)(iVar4 + 0x400) = 0;
          *(undefined4 *)(iVar4 + 0x420) = 0;
          uVar1 = *(undefined4 *)(iVar4 + 0x3ec);
          uVar5 = func_0x8225d470();
          iVar7 = func_0x8225db28(uVar5,uVar1);
          if (iVar7 == 1) {
            iVar7 = (iVar9 + 0xc) * 0x54;
            piVar2 = *(int **)(iVar7 + iVar6);
            iVar9 = piVar2[0x23];
            if (*(int *)(iVar4 + 0x41c) == 0) {
              (**(code **)(*piVar2 + 0x5c))(piVar2,0,0);
            }
            piVar2 = *(int **)(iVar7 + iVar6);
            if (*(int *)(iVar4 + 0x42c) == 0) {
              (**(code **)(*piVar2 + 0xc))(piVar2,0,0);
              (**(code **)(**(int **)(iVar7 + iVar6) + 4))(*(int **)(iVar7 + iVar6),1,0);
              iVar3 = *(int *)((int)((lVar10 * 0x15 + (ulonglong)*(uint *)(iVar4 + 0x420) + 0xfa &
                                     0xffffffff) << 2) + iVar6);
              *(undefined4 *)(iVar3 + 0xe0) = 0;
              *(undefined4 *)(iVar3 + 0xe8) = 0xffffffff;
              piVar2 = *(int **)((int)((lVar10 * 0x15 + (ulonglong)*(uint *)(iVar4 + 0x420) + 0xfa &
                                       0xffffffff) << 2) + iVar6);
              (**(code **)(*piVar2 + 4))(piVar2,*(undefined4 *)(iVar7 + iVar6));
              piVar2 = *(int **)(iVar7 + iVar6);
              pcVar11 = *(code **)(*piVar2 + 0xc);
            }
            else {
              (**(code **)(*piVar2 + 0xc))(piVar2,0,0);
              (**(code **)(**(int **)(iVar7 + iVar6) + 4))(*(int **)(iVar7 + iVar6),1,0);
              lVar10 = lVar10 * 0x15;
              iVar3 = *(int *)((int)((lVar10 + (ulonglong)*(uint *)(iVar4 + 0x420) + 0xfa &
                                     0xffffffff) << 2) + iVar6);
              *(undefined4 *)(iVar3 + 0xe0) = 9;
              *(undefined4 *)(iVar3 + 0xe8) = 0xffffffff;
              piVar2 = *(int **)((int)((lVar10 + (ulonglong)*(uint *)(iVar4 + 0x420) + 0xfa &
                                       0xffffffff) << 2) + iVar6);
              (**(code **)(*piVar2 + 4))(piVar2,*(undefined4 *)(iVar7 + iVar6));
              (**(code **)(**(int **)(iVar7 + iVar6) + 0xc))(*(int **)(iVar7 + iVar6),1,0);
              (**(code **)(**(int **)(iVar7 + iVar6) + 0xc))(*(int **)(iVar7 + iVar6),0,0);
              (**(code **)(**(int **)(iVar4 + 0x42c) + 4))(*(int **)(iVar4 + 0x42c),1,0);
              iVar3 = *(int *)((int)((lVar10 + (ulonglong)*(uint *)(iVar4 + 0x420) + 0xfa &
                                     0xffffffff) << 2) + iVar6);
              *(undefined4 *)(iVar3 + 0xe0) = 0;
              *(undefined4 *)(iVar3 + 0xe8) = 0xffffffff;
              piVar2 = *(int **)((int)((lVar10 + (ulonglong)*(uint *)(iVar4 + 0x420) + 0xfa &
                                       0xffffffff) << 2) + iVar6);
              (**(code **)(*piVar2 + 4))(piVar2,*(undefined4 *)(iVar4 + 0x42c));
              piVar2 = *(int **)(iVar7 + iVar6);
              pcVar11 = *(code **)(*piVar2 + 0xc);
            }
            (*pcVar11)(piVar2,1,0);
            if (*(int *)(iVar4 + 0x41c) == 0) {
              (**(code **)(**(int **)(iVar7 + iVar6) + 0x5c))(*(int **)(iVar7 + iVar6),iVar9,0);
            }
          }
        }
      }
    }
  } while( true );
}

