// rea decompile_all
// name: FUN_82cb7f58
// address: 0x82cb7f58
// body: available
// range: 0x82cb7f58-0x82cb82b3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb7f58(void)

{
  uint uVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  short sVar6;
  short sVar7;
  int iVar5;
  bool bVar8;
  ulonglong uVar9;
  
  iVar3 = FUN_82efc900();
  iVar4 = func_0x822c2840();
  if (iVar4 != 0) {
    if (*(short *)(iVar4 + 10) == 3) {
      return;
    }
    if (*(short *)(iVar4 + 10) == 4) {
      return;
    }
  }
  iVar4 = *(int *)(iVar3 + 0x7518);
  iVar5 = *(int *)(iVar3 + 0x751c);
  sVar6 = func_0x82c5d490(iVar4);
  sVar7 = func_0x82c5d490(iVar5);
  bVar8 = false;
  if ((((*(int *)(iVar4 + 0x2c94) != 0) || (*(int *)(iVar4 + 0x2c98) != 0)) ||
      (*(int *)(iVar5 + 0x2c94) != 0)) || (bVar2 = false, *(int *)(iVar5 + 0x2c98) != 0)) {
    bVar2 = true;
  }
  if (*(int *)(iVar3 + 0x7754) == 1) {
    if (((iVar4 != -0x563e) && (*(short *)(iVar4 + 0x5640) == 0xe)) ||
       ((iVar5 != -0x563e && (*(short *)(iVar5 + 0x5640) == 0xe)))) {
      uVar9 = (ulonglong)*(uint *)(iVar4 + 0x5638) - 0x53323500;
      if ((uVar9 == 0) || ((uVar9 & 0xffffffff) == 0x100)) {
        *(undefined4 *)(iVar3 + 0x775c) = 0;
      }
      else {
        *(undefined4 *)(iVar3 + 0x775c) = 2;
      }
      if (*(int *)(iVar4 + 0x6c60) != -1) {
        iVar4 = iVar5;
      }
      func_0x82c8be68(iVar4);
      iVar5 = func_0x82cf3490();
      if (iVar5 == 0) {
        return;
      }
      iVar4 = func_0x82c8be68(iVar4);
      if ((float)(longlong)*(int *)(iVar4 + 0x94) < *(float *)(iVar3 + 0x776c)) {
        return;
      }
      goto LAB_82cb8064;
    }
    *(undefined4 *)(iVar3 + 0x775c) = 1;
    iVar4 = *(int *)(*(int *)(iVar3 + 0x7728) + 4);
    if (((-1 < iVar4) && (iVar4 < 7)) &&
       ((iVar4 = *(int *)((iVar4 + 3) * 4 + *(int *)(iVar3 + 0x7728)), iVar4 != 0 &&
        (*(float *)(iVar3 + 0x7768) <= *(float *)(iVar4 + 0x20))))) {
      *(undefined4 *)(iVar3 + 0x775c) = 1;
    }
    bVar8 = !bVar2;
  }
  else if (*(int *)(iVar3 + 0x7754) == 2) {
    if (((iVar4 == -0x563e) || (*(short *)(iVar4 + 0x5640) != 7)) &&
       ((iVar5 == -0x563e || (*(short *)(iVar5 + 0x5640) != 7)))) {
      *(undefined4 *)(iVar3 + 0x775c) = 0;
      iVar4 = *(int *)(*(int *)(iVar3 + 0x7728) + 4);
      if ((((-1 < iVar4) && (iVar4 < 7)) &&
          (iVar4 = *(int *)((iVar4 + 3) * 4 + *(int *)(iVar3 + 0x7728)), iVar4 != 0)) &&
         (*(float *)(iVar3 + 0x7768) <= *(float *)(iVar4 + 0x20))) goto LAB_82cb80f4;
    }
    else {
LAB_82cb80f4:
      *(undefined4 *)(iVar3 + 0x775c) = 1;
    }
    if (((sVar6 < 0x7c) && ((0x79 < sVar6 || ((99 < sVar6 && (sVar6 < 0x66)))))) ||
       ((sVar7 < 0x7c && ((0x79 < sVar7 || ((99 < sVar7 && (sVar7 < 0x66)))))))) {
      bVar8 = true;
    }
    else {
      bVar8 = false;
    }
    if (*(int *)(*(int *)(iVar3 + 0x7728) + 4) != 1) {
      return;
    }
    if (*(int *)(*(int *)(iVar3 + 0x7728) + 0x10) == 0) {
      return;
    }
    if (!bVar8) {
      return;
    }
    iVar4 = func_0x82e7c9d0();
    bVar8 = iVar4 == 0;
  }
  else {
    *(undefined4 *)(iVar3 + 0x775c) = 0;
    if ((((*(int *)(*(int *)(iVar3 + 0x7728) + 4) == 1) &&
         (*(int *)(*(int *)(iVar3 + 0x7728) + 0x10) != 0)) && (bVar2)) &&
       (iVar4 = func_0x82e7c9d0(), iVar4 != 0)) {
      bVar8 = true;
    }
    if ((*(int *)(iVar3 + 0x76e0) != 0) && (*(int *)(iVar3 + 0x76c0) != 0)) {
      *(undefined4 *)(iVar3 + 0x775c) = 1;
    }
    bVar8 = !bVar8;
  }
  if (bVar8) {
    return;
  }
LAB_82cb8064:
  uVar1 = *(uint *)(iVar3 + 0x775c);
  if (uVar1 < 5) {
    if (uVar1 == 0) {
      *(undefined4 *)(iVar3 + 0x775c) = 5;
    }
    else if (uVar1 == 1) {
      *(undefined4 *)(iVar3 + 0x775c) = 6;
    }
    else if (uVar1 == 2) {
      *(undefined4 *)(iVar3 + 0x775c) = 7;
    }
    else if (uVar1 == 3) {
      *(undefined4 *)(iVar3 + 0x775c) = 8;
    }
    else {
      *(undefined4 *)(iVar3 + 0x775c) = 9;
    }
  }
  return;
}

