// rea decompile_all
// name: FUN_82c37368
// address: 0x82c37368
// body: available
// range: 0x82c37368-0x82c375fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c37368(undefined8 param_1,longlong param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  int iVar9;
  
  iVar4 = FUN_82efc8f8();
  iVar2 = DAT_8344ac7c;
  if (DAT_8344ac7c != 0) {
    iVar5 = FUN_82c36ca8();
    iVar9 = 0;
    iVar3 = (int)((param_2 + 2U & 0xffffffff) << 2);
    if (0 < *(int *)(iVar3 + iVar5)) {
      iVar5 = 0;
      do {
        iVar1 = *(int *)(iVar5 + *(int *)((int)((param_2 + 8U & 0xffffffff) << 2) + iVar4));
        iVar6 = func_0x82c5b868(*(undefined4 *)(iVar2 + 0x28),*(undefined4 *)(iVar1 + 4),param_2);
        if ((iVar6 != 0) && (*(int *)(iVar6 + 0x28) != 0)) {
          if ((*(uint *)(iVar1 + 0x24) & 4) == 0) {
            uVar8 = param_2 + 4;
            uVar7 = param_2 + 10;
          }
          else {
            uVar8 = param_2 + 6;
            uVar7 = param_2 + 0xc;
          }
          iVar6 = (int)((uVar8 & 0x3fffffff) << 2);
          *(int *)(*(int *)((int)((uVar7 & 0xffffffff) << 2) + iVar4) + *(int *)(iVar6 + iVar4) * 4)
               = iVar1;
          *(int *)(iVar6 + iVar4) = *(int *)(iVar6 + iVar4) + 1;
        }
        iVar9 = iVar9 + 1;
        iVar5 = iVar5 + 4;
      } while (iVar9 < *(int *)(iVar3 + iVar4));
    }
    iVar2 = (int)((param_2 + 6U & 0x3fffffff) << 2);
    if (*(int *)(iVar2 + iVar4) < 2) {
      if (*(int *)(iVar2 + iVar4) == 1) {
        *(undefined4 *)((int)((param_2 + 0xeU & 0xffffffff) << 2) + iVar4) =
             **(undefined4 **)((int)((param_2 + 0xcU & 0xffffffff) << 2) + iVar4);
      }
      else {
        *(int *)((int)((param_2 + 0xeU & 0xffffffff) << 2) + iVar4) = *(int *)(iVar4 + 4) + 0x20;
      }
    }
    else {
      iVar3 = (int)((param_2 + 0xcU & 0x3fffffff) << 2);
      FUN_82c36e30(iVar4,*(undefined4 *)(iVar3 + iVar4));
      uVar7 = 1;
      iVar5 = 1;
      if (1 < *(int *)(iVar2 + iVar4)) {
        iVar9 = 4;
        do {
          if (*(int *)(**(int **)(iVar3 + iVar4) + 0x20) !=
              *(int *)(*(int *)(iVar9 + (int)*(int **)(iVar3 + iVar4)) + 0x20)) break;
          iVar5 = iVar5 + 1;
          uVar7 = uVar7 + 1;
          iVar9 = iVar9 + 4;
        } while (iVar5 < *(int *)(iVar2 + iVar4));
      }
      uVar8 = func_0x827a87d0();
      trapWord(6,uVar7,0);
      *(undefined4 *)((int)((param_2 + 0xeU & 0xffffffff) << 2) + iVar4) =
           *(undefined4 *)
            ((int)((uVar8 - (longlong)(int)((uVar8 & 0xffffffff) / (uVar7 & 0xffffffff)) *
                            (longlong)(int)uVar7 & 0xffffffff) << 2) + *(int *)(iVar3 + iVar4));
    }
    iVar2 = (int)((param_2 + 4U & 0x3fffffff) << 2);
    if (*(int *)(iVar2 + iVar4) < 2) {
      if (*(int *)(iVar2 + iVar4) == 1) {
        *(undefined4 *)((int)((param_2 + 0x10U & 0xffffffff) << 2) + iVar4) =
             **(undefined4 **)((int)((param_2 + 10U & 0xffffffff) << 2) + iVar4);
      }
      else {
        *(int *)((int)((param_2 + 0x10U & 0xffffffff) << 2) + iVar4) = *(int *)(iVar4 + 4) + 0x20;
      }
    }
    else {
      iVar3 = (int)((param_2 + 10U & 0x3fffffff) << 2);
      FUN_82c36e30(iVar4,*(undefined4 *)(iVar3 + iVar4));
      uVar7 = 1;
      iVar5 = 1;
      if (1 < *(int *)(iVar2 + iVar4)) {
        iVar9 = 4;
        do {
          if (*(int *)(**(int **)(iVar3 + iVar4) + 0x20) !=
              *(int *)(*(int *)(iVar9 + (int)*(int **)(iVar3 + iVar4)) + 0x20)) break;
          iVar5 = iVar5 + 1;
          uVar7 = uVar7 + 1;
          iVar9 = iVar9 + 4;
        } while (iVar5 < *(int *)(iVar2 + iVar4));
      }
      uVar8 = func_0x827a87d0();
      trapWord(6,uVar7,0);
      *(undefined4 *)((int)((param_2 + 0x10U & 0xffffffff) << 2) + iVar4) =
           *(undefined4 *)
            ((int)((uVar8 - (longlong)(int)((uVar8 & 0xffffffff) / (uVar7 & 0xffffffff)) *
                            (longlong)(int)uVar7 & 0xffffffff) << 2) + *(int *)(iVar3 + iVar4));
    }
  }
  return;
}

