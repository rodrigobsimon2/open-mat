// rea decompile_all
// name: FUN_82d86b00
// address: 0x82d86b00
// body: available
// range: 0x82d86b00-0x82d86e33 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d86b00(undefined8 param_1,undefined8 param_2)

{
  int *piVar2;
  char cVar6;
  int iVar3;
  int iVar4;
  longlong lVar1;
  uint uVar5;
  ulonglong uVar7;
  uint *puVar8;
  int iVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  uint local_c0;
  uint local_bc;
  undefined1 auStack_b8 [6];
  char local_b2;
  int local_b0 [44];
  
  piVar2 = (int *)FUN_82efc8f0();
  cVar6 = func_0x82904660(param_2);
  if (cVar6 != '\0') {
    uVar5 = ((uint *)param_2)[1];
    if (uVar5 == 2) {
      uVar7 = (ulonglong)*(uint *)param_2;
    }
    else {
      if (uVar5 != 3) {
        return;
      }
      uVar7 = 0xffffffffffffffff;
    }
    iVar3 = func_0x82efad68(*(undefined4 *)(*piVar2 + 0x6644),uVar7);
    if (iVar3 != 0) {
      iVar12 = 0;
      local_b0[0] = 0;
      local_b0[1] = 0;
      iVar9 = 0;
      uVar7 = 0;
      local_b0[2] = 0;
      local_b0[3] = 0;
      local_b0[4] = 0;
      local_b0[5] = 0;
      local_b0[6] = 0;
      local_b0[7] = 0;
      local_b0[8] = 0;
      local_b0[9] = 0;
      local_b0[10] = 0;
      local_b0[0xb] = 0;
      local_b0[0xc] = 0;
      local_b0[0xd] = 0;
      local_b0[0xe] = 0;
      local_b0[0xf] = 0;
      local_b0[0x10] = 0;
      local_b0[0x11] = 0;
      local_b0[0x12] = 0;
      local_b0[0x13] = 0;
      func_0x82ef13d8(DAT_8357776c,**(undefined4 **)(iVar3 + 0x14),auStack_b8,1);
      iVar11 = *(int *)(iVar3 + 0x14);
      if (*(int *)(iVar11 + 8) == 1) {
        if ((*(uint *)(iVar11 + 0x88) & 0x80000000) == 0) {
          return;
        }
        cVar6 = *(char *)(iVar11 + 0x89);
        iVar11 = 0;
        piVar10 = local_b0 + 1;
        do {
          local_b2 = (char)iVar11 + '0';
          iVar4 = FUN_82ef2aa8(DAT_8357776c,auStack_b8,1);
          if ((iVar4 != 0) && ((*(uint *)(iVar4 + 0x88) & 0x80000000) != 0)) {
            local_bc = *(uint *)(iVar4 + 0x88) >> 0x18 & 0x7f;
            local_c0 = 100;
            puVar8 = &local_c0;
            if (local_bc < 0x65) {
              puVar8 = &local_bc;
            }
            uVar5 = *puVar8;
            iVar9 = iVar9 + 1;
            piVar10[-1] = iVar11;
            uVar7 = uVar5 + uVar7;
            *piVar10 = (int)uVar7;
          }
          iVar11 = iVar11 + 1;
          piVar10 = piVar10 + 2;
        } while (iVar11 < 10);
      }
      else {
        if (*(int *)(iVar11 + 8) != 2) {
          return;
        }
        if ((*(uint *)(iVar11 + 0x5c) & 0x80000000) == 0) {
          return;
        }
        cVar6 = *(char *)(iVar11 + 0x5d);
        iVar11 = 0;
        piVar10 = local_b0 + 1;
        do {
          local_b2 = (char)iVar11 + '0';
          iVar4 = FUN_82ef2aa8(DAT_8357776c,auStack_b8,1);
          if ((iVar4 != 0) && ((*(uint *)(iVar4 + 0x5c) & 0x80000000) != 0)) {
            local_c0 = *(uint *)(iVar4 + 0x5c) >> 0x18 & 0x7f;
            local_bc = 100;
            puVar8 = &local_bc;
            if (local_c0 < 0x65) {
              puVar8 = &local_c0;
            }
            uVar5 = *puVar8;
            iVar9 = iVar9 + 1;
            piVar10[-1] = iVar11;
            uVar7 = uVar5 + uVar7;
            *piVar10 = (int)uVar7;
          }
          iVar11 = iVar11 + 1;
          piVar10 = piVar10 + 2;
        } while (iVar11 < 10);
      }
      if ((cVar6 == '\0') || (DAT_83574906 != '\x01')) {
        if ((0 < (int)uVar7) && (1 < iVar9)) {
          uVar5 = func_0x82ecf7e8(0,0);
          trapWord(6,uVar7,0);
          iVar11 = 0;
          if (0 < iVar9) {
            piVar2 = local_b0 + 1;
            do {
              iVar11 = iVar12;
              if ((int)(uVar5 - (int)((ulonglong)uVar5 / (uVar7 & 0xffffffff)) * (int)uVar7) <
                  *piVar2) break;
              iVar12 = iVar12 + 1;
              piVar2 = piVar2 + 2;
              iVar11 = 0;
            } while (iVar12 < iVar9);
          }
          local_b2 = (char)local_b0[iVar11 * 2] + '0';
          uVar7 = FUN_82ef2aa8(DAT_8357776c,auStack_b8,1);
          if ((uVar7 & 0xffffffff) != 0) {
LAB_82d86e24:
            func_0x82ef0e48(iVar3,uVar7);
          }
        }
      }
      else if ((1 < iVar9) && (lVar1 = func_0x82ee1720(*piVar2,cVar6), (int)lVar1 < 0)) {
        do {
          local_b2 = (char)lVar1 + '0';
          uVar7 = FUN_82ef2aa8(DAT_8357776c,auStack_b8,1);
          if ((uVar7 & 0xffffffff) != 0) goto LAB_82d86e24;
          lVar1 = lVar1 + -1;
        } while (lVar1 < 0);
      }
    }
  }
  return;
}

