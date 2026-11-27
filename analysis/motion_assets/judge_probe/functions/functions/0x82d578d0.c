// rea decompile_all
// name: FUN_82d578d0
// address: 0x82d578d0
// body: available
// range: 0x82d578d0-0x82d57bfb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d578d0(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint *puVar4;
  uint uVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar9;
  longlong lVar8;
  int iVar10;
  int *piVar11;
  
  iVar3 = FUN_82efc8f8();
  uVar5 = *(uint *)(iVar3 + 0xf0);
  if (((uVar5 & 0xffff) < (uint)(*(int *)(DAT_833c82fc + 0x10) - *(int *)(DAT_833c82fc + 8) >> 3))
     && (puVar4 = (uint *)((uVar5 & 0xffff) * 8 + *(int *)(DAT_833c82fc + 8)), *puVar4 == uVar5)) {
    uVar5 = puVar4[1];
  }
  else {
    uVar5 = 0;
  }
  *(uint *)(iVar3 + 0xf4) = uVar5;
  if (uVar5 != 0) {
    (**(code **)(**(int **)(iVar3 + 0xf4) + 0x10))(*(int **)(iVar3 + 0xf4),0,0,0);
  }
  func_0x8225f3c0(iVar3 + 0xf0);
  if (*(int *)(iVar3 + 0x114) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0x114),2);
  }
  *(undefined4 *)(iVar3 + 0x114) = 0;
  if (*(int *)(iVar3 + 0x1c) != 0) {
    iVar6 = 0;
    if (0 < *(int *)(iVar3 + 4)) {
      do {
        iVar6 = iVar6 + 1;
      } while (iVar6 < *(int *)(iVar3 + 4));
    }
    func_0x8279dfd0(*(int *)(iVar3 + 0x1c),2);
    *(undefined4 *)(iVar3 + 0x1c) = 0;
  }
  puVar7 = *(undefined4 **)(iVar3 + 0xf8);
  if (puVar7 != (undefined4 *)0x0) {
    (**(code **)*puVar7)(puVar7,1);
  }
  *(undefined4 *)(iVar3 + 0xf8) = 0;
  uVar2 = DAT_833c8104;
  if (*(int *)(iVar3 + 0x38) != 0) {
    iVar6 = 0;
    if (0 < *(int *)(iVar3 + 4)) {
      iVar9 = 0;
      do {
        if (*(int *)(iVar9 + *(int *)(iVar3 + 0x38)) != 0) {
          uVar5 = 0;
          if (*(int *)(iVar3 + 0xc) != 0) {
            iVar10 = 0;
            do {
              iVar1 = *(int *)(*(int *)(iVar9 + *(int *)(iVar3 + 0x38)) + iVar10);
              if (iVar1 != 0) {
                func_0x82749130(uVar2,iVar1,0);
                *(undefined4 *)(*(int *)(iVar9 + *(int *)(iVar3 + 0x38)) + iVar10) = 0;
              }
              uVar5 = uVar5 + 1;
              iVar10 = iVar10 + 4;
            } while (uVar5 < *(uint *)(iVar3 + 0xc));
          }
          iVar10 = *(int *)(iVar9 + *(int *)(iVar3 + 0x38));
          if (iVar10 != 0) {
            func_0x8279dfd0(iVar10,2);
          }
          *(undefined4 *)(iVar9 + *(int *)(iVar3 + 0x38)) = 0;
        }
        iVar6 = iVar6 + 1;
        iVar9 = iVar9 + 4;
      } while (iVar6 < *(int *)(iVar3 + 4));
    }
    if (*(int *)(iVar3 + 0x38) != 0) {
      func_0x8279dfd0(*(int *)(iVar3 + 0x38),2);
    }
    *(undefined4 *)(iVar3 + 0x38) = 0;
  }
  if (*(int *)(iVar3 + 0x3c) != 0) {
    iVar6 = 0;
    if (0 < *(int *)(iVar3 + 4)) {
      iVar9 = 0;
      do {
        iVar10 = *(int *)(iVar9 + *(int *)(iVar3 + 0x3c));
        if (iVar10 != 0) {
          func_0x82749130(uVar2,iVar10,0);
          *(undefined4 *)(iVar9 + *(int *)(iVar3 + 0x3c)) = 0;
        }
        iVar6 = iVar6 + 1;
        iVar9 = iVar9 + 4;
      } while (iVar6 < *(int *)(iVar3 + 4));
    }
    if (*(int *)(iVar3 + 0x3c) != 0) {
      func_0x8279dfd0(*(int *)(iVar3 + 0x3c),2);
    }
    *(undefined4 *)(iVar3 + 0x3c) = 0;
  }
  if (*(int *)(iVar3 + 0x54) != 0) {
    func_0x82749130(uVar2,*(int *)(iVar3 + 0x54),0);
    *(undefined4 *)(iVar3 + 0x54) = 0;
  }
  if (*(int *)(iVar3 + 0x5c) == 0) {
    *(undefined4 *)(iVar3 + 0xe4) = 0;
    *(undefined4 *)(iVar3 + 0xe0) = 0;
    puVar7 = (undefined4 *)(iVar3 + 0x5c);
    lVar8 = 0x20;
    do {
      puVar7 = puVar7 + 1;
      *puVar7 = 0;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
  }
  else {
    if (*(int *)(iVar3 + 0xe4) != 0) {
      func_0x82749130(DAT_833c8104,*(int *)(iVar3 + 0xe4),0);
      *(undefined4 *)(iVar3 + 0xe4) = 0;
    }
    if (*(int *)(iVar3 + 0xe0) != 0) {
      func_0x82749130(DAT_833c8104,*(int *)(iVar3 + 0xe0),0);
      *(undefined4 *)(iVar3 + 0xe0) = 0;
    }
    piVar11 = (int *)(iVar3 + 0x60);
    lVar8 = 0x20;
    do {
      if (*piVar11 != 0) {
        func_0x82749130(DAT_833c8104,*piVar11,0);
        *piVar11 = 0;
      }
      lVar8 = lVar8 + -1;
      piVar11 = piVar11 + 1;
    } while (lVar8 != 0);
    *(undefined4 *)(iVar3 + 0x5c) = 0;
  }
  return;
}

