// rea decompile_all
// name: FUN_82b6f180
// address: 0x82b6f180
// body: available
// range: 0x82b6f180-0x82b6f5d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f00c8933f4a00bf039576b61e6423535bd41d90e8e538f889efbd09a8eb1aaee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/transition_stats_probe/seeds.tsv (sha256 b54bd36194a38a6debfbb03e481d5f5cd5795d4b17806a6f268cce3e9f5578e6: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82b6f2dc) */
/* WARNING: Removing unreachable block (ram,0x82b6f2e4) */
/* WARNING: Removing unreachable block (ram,0x82b6f2f0) */
/* WARNING: Removing unreachable block (ram,0x82b6f2f8) */
/* WARNING: Removing unreachable block (ram,0x82b6f280) */
/* WARNING: Removing unreachable block (ram,0x82b6f288) */
/* WARNING: Removing unreachable block (ram,0x82b6f294) */
/* WARNING: Removing unreachable block (ram,0x82b6f29c) */
/* WARNING: Removing unreachable block (ram,0x82b6f330) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined8 FUN_82b6f180(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  ulonglong uVar6;
  int iVar7;
  undefined4 *puVar8;
  longlong lVar9;
  int iVar10;
  longlong lVar11;
  ulonglong uVar12;
  int iStack_200;
  int iStack_1fc;
  undefined4 auStack_1f8 [2];
  undefined4 uStack_1f0;
  undefined1 auStack_1e0 [480];
  
  iVar3 = FUN_82efc900();
  iVar4 = *(int *)(iVar3 + 4);
  if (2 < iVar4) {
    auStack_1f8[0] = 0;
    iVar5 = *(int *)(iVar3 + 8);
    iVar7 = 0;
    puVar8 = auStack_1f8;
    uStack_1f0 = 0;
    lVar11 = 3;
    do {
      iVar10 = iVar7 + iVar5;
      lVar9 = (ulonglong)*(uint *)(iVar10 + 400) - (ulonglong)*(uint *)(iVar10 + 0x194);
      if (lVar9 < 0) {
        *puVar8 = 0;
      }
      else if ((int)lVar9 < 1) {
        *puVar8 = 2;
      }
      else {
        *puVar8 = 1;
      }
      iVar7 = iVar7 + 0x19c;
      puVar8 = puVar8 + 1;
      lVar11 = lVar11 + -1;
    } while (lVar11 != 0);
    if ((1 < iVar4) && (2 < iVar4)) {
      func_0x82b6e048(auStack_1e0);
      uVar1 = *(uint *)(iVar3 + 8);
      lVar11 = (ulonglong)uVar1 + 0x338;
      FUN_82efcac0(auStack_1e0,lVar11,0x19c);
      FUN_82efcac0(lVar11,(ulonglong)uVar1 + 0x19c,0x19c);
      FUN_82efcac0((ulonglong)*(uint *)(iVar3 + 8) + 0x19c,auStack_1e0,0x19c);
    }
  }
  func_0x827a4848(&iStack_200,0,8);
  uVar1 = *(uint *)(iVar3 + 4);
  uVar6 = (ulonglong)uVar1;
  if (0 < (int)uVar1) {
    iVar4 = 0;
    uVar12 = uVar6;
    do {
      iVar5 = iVar4 + *(int *)(iVar3 + 8);
      if ((*(int *)(iVar5 + 0x198) != 5) && (*(int *)(iVar5 + 400) != *(int *)(iVar5 + 0x194))) {
        if (*(int *)(iVar5 + 0x194) < *(int *)(iVar5 + 400)) {
          iStack_200 = iStack_200 + 1;
        }
        else {
          iStack_1fc = iStack_1fc + 1;
        }
      }
      iVar4 = iVar4 + 0x19c;
      uVar12 = uVar12 - 1;
    } while (uVar12 != 0);
  }
  if ((bRam83574905 == 0) ||
     ((uint)LZCOUNT((*(int *)(iVar3 + 0xc) + 1) - ((uint)bRam83574904 + (uint)bRam83574905)) >> 5 ==
      0)) {
    if (iStack_200 == 3) {
      if (iStack_1fc == 0) {
        return 0;
      }
    }
    else if (iStack_200 == 2) {
      if (iStack_1fc == 0) {
        return 1;
      }
      if (iStack_1fc == 1) {
        return 2;
      }
    }
    else if (iStack_200 == 0) {
      if (iStack_1fc == 3) {
        return 3;
      }
      if (iStack_1fc == 2) {
        return 4;
      }
      if (iStack_1fc == 0) {
        return 6;
      }
      if (iStack_1fc == 1) {
        return 8;
      }
    }
    else if (iStack_200 == 1) {
      if (iStack_1fc == 2) {
        return 5;
      }
      if (iStack_1fc == 0) {
        return 7;
      }
      if (iStack_1fc == 1) {
        return 9;
      }
    }
  }
  else {
    iVar5 = 0;
    iVar4 = 0;
    if (0 < (int)uVar1) {
      iVar7 = 0;
      do {
        iVar10 = iVar7 + *(int *)(iVar3 + 8);
        if ((*(int *)(iVar10 + 0x198) != 5) &&
           (iVar2 = *(int *)((*(int *)(iVar3 + 0xc) + 0x28) * 8 + iVar10),
           iVar10 = *(int *)(*(int *)(iVar3 + 0xc) * 8 + iVar10 + 0x144), iVar2 != iVar10)) {
          if (iVar10 < iVar2) {
            iVar5 = iVar5 + 1;
          }
          else {
            iVar4 = iVar4 + 1;
          }
        }
        iVar7 = iVar7 + 0x19c;
        uVar6 = uVar6 - 1;
      } while (uVar6 != 0);
      if (iVar5 == 3) {
        if (iVar4 == 0) {
          return 0;
        }
      }
      else if (iVar5 == 2) {
        if (iVar4 == 0) {
          return 1;
        }
        if (iVar4 == 1) {
          return 2;
        }
      }
      else if (iVar5 == 0) {
        if (iVar4 == 3) {
          return 3;
        }
        if (iVar4 == 2) {
          return 4;
        }
      }
      else if ((iVar5 == 1) && (iVar4 == 2)) {
        return 5;
      }
    }
  }
  return 10;
}

