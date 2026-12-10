// rea decompile_all
// name: FUN_82b64b90
// address: 0x82b64b90
// body: available
// range: 0x82b64b90-0x82b6522f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2ccd0fd19ba23515b96764295a833cdf4d06fa2b18313812175df08ee803f29e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony_probe/seeds.tsv (sha256 deba3ed3c2dbfb4da001c7df174b4fd8d4d31873044c3b997cb89273927cf519: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82b64b90(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int local_190;
  int local_180 [96];
  
  iVar1 = FUN_82efc8d0();
  func_0x82b5adb8();
  uVar2 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  local_180[6] = 2;
  local_180[7] = 2;
  local_180[10] = 2;
  local_180[1] = 6;
  local_180[0xe] = 3;
  local_180[0xf] = 3;
  local_180[2] = 1;
  local_180[0x11] = 10;
  local_180[0x14] = 10;
  local_180[0] = 5;
  local_180[0x15] = 0xb;
  local_180[0x18] = 0xb;
  local_180[3] = 1;
  local_180[0x19] = 0xc;
  local_180[0x1c] = 0xc;
  local_180[4] = 6;
  local_180[5] = 7;
  local_180[8] = 7;
  local_180[9] = 8;
  local_180[0xb] = 1;
  local_180[0xc] = 8;
  local_180[0xd] = 9;
  local_180[0x10] = 9;
  local_180[0x12] = 0;
  local_180[0x13] = 0;
  local_180[0x16] = 0;
  local_180[0x17] = 0;
  local_180[0x1a] = 0;
  local_180[0x1b] = 0;
  local_180[0x1d] = 0xd;
  local_180[0x1e] = 4;
  local_180[0x1f] = 4;
  local_180[0x20] = 0xd;
  local_180[0x21] = 0xe;
  local_180[0x22] = 5;
  local_180[0x23] = 5;
  local_180[0x24] = 0xe;
  local_180[0x25] = 0xf;
  local_180[0x26] = 6;
  local_180[0x27] = 6;
  local_180[0x28] = 0xf;
  local_180[0x29] = 0x10;
  local_180[0x2a] = 0;
  local_180[0x2b] = 0;
  local_180[0x2c] = 0x10;
  local_180[0x2d] = 0x11;
  local_180[0x2e] = 0;
  local_180[0x2f] = 0;
  local_180[0x30] = 0x11;
  local_180[0x31] = 0x12;
  local_180[0x32] = 7;
  local_180[0x33] = 7;
  local_180[0x34] = 0x12;
  local_180[0x35] = 0x13;
  local_180[0x36] = 8;
  local_180[0x37] = 8;
  local_190 = 0xe;
  piVar7 = local_180 + 1;
  do {
    iVar5 = *(int *)(iVar1 + 0x68c);
    iVar8 = (*piVar7 + 0x25e) * 4;
    if (*(int *)(iVar5 + iVar8) != 0) {
      iVar6 = piVar7[-1];
      iVar9 = *(int *)((piVar7[1] + 0x251) * 4 + iVar5);
      if (iVar9 == 0) {
        iVar9 = *(int *)((piVar7[2] + 0x251) * 4 + iVar5);
        if (iVar9 == 0) {
          iVar9 = *(int *)(iVar5 + 0x944);
        }
      }
      if (iVar6 < 5) {
LAB_82b64e20:
        iVar5 = func_0x8279d3b0();
        if (iVar5 == 0) {
          iVar5 = func_0x8279dd90(0x71,1);
        }
        else {
          iVar5 = func_0x8279cf88(0x710);
        }
        if (iVar5 == 0) {
LAB_82b64e68:
          uVar4 = 0;
        }
        else {
          uVar4 = func_0x82b5f2d8((double)*(float *)(iVar1 + 0x378),iVar5,iVar1,
                                  *(undefined4 *)(*(int *)(iVar1 + 0x68c) + iVar8),iVar9);
        }
      }
      else {
        if (7 < iVar6) {
          if (iVar6 == 0x12) {
            puVar3 = (undefined4 *)func_0x82220188(0x730);
            if (puVar3 == (undefined4 *)0x0) {
              *(undefined4 *)(iVar1 + 0x6dc) = 0;
            }
            else {
              func_0x82b5f2d8((double)*(float *)(iVar1 + 0x378),puVar3,iVar1,
                              *(undefined4 *)(*(int *)(iVar1 + 0x68c) + iVar8),iVar9);
              *puVar3 = &DAT_82134938;
              func_0x82b5a130(puVar3);
              *(undefined4 **)(iVar1 + 0x6dc) = puVar3;
            }
            goto LAB_82b64e78;
          }
          goto LAB_82b64e20;
        }
        iVar5 = func_0x8279d3b0();
        if (iVar5 == 0) {
          iVar5 = func_0x8279dd90(0x76,1);
        }
        else {
          iVar5 = func_0x8279cf88(0x760);
        }
        if (iVar5 == 0) goto LAB_82b64e68;
        uVar4 = func_0x82b5f570((double)*(float *)(iVar1 + 0x378),iVar5,iVar1,"shirt",
                                *(undefined4 *)(*(int *)(iVar1 + 0x68c) + iVar8),iVar9);
      }
      *(undefined4 *)((iVar6 + 0x1a5) * 4 + iVar1) = uVar4;
    }
LAB_82b64e78:
    piVar7 = piVar7 + 4;
    local_190 = local_190 + -1;
    if (local_190 == 0) {
      local_180[0] = 5;
      local_180[1] = 6;
      local_180[2] = 6;
      local_180[3] = 6;
      local_180[4] = 7;
      local_180[5] = 7;
      piVar7 = local_180;
      local_180[6] = 7;
      iVar8 = 0xe;
      local_180[7] = 7;
      local_180[8] = 6;
      local_180[9] = 8;
      local_180[10] = 9;
      local_180[0xb] = 9;
      local_180[0xc] = 9;
      local_180[0xd] = 0;
      local_180[0xe] = 0;
      local_180[0xf] = 10;
      local_180[0x10] = 1;
      local_180[0x11] = 1;
      local_180[0x12] = 0xb;
      local_180[0x13] = 0;
      local_180[0x14] = 0;
      local_180[0x15] = 0xc;
      local_180[0x16] = 0xd;
      local_180[0x17] = 0xd;
      local_180[0x18] = 0xd;
      local_180[0x19] = 0xe;
      local_180[0x1a] = 0xe;
      local_180[0x1b] = 0xe;
      local_180[0x1c] = 0xf;
      local_180[0x1d] = 0xf;
      local_180[0x1e] = 0xf;
      local_180[0x1f] = 0;
      local_180[0x20] = 0;
      local_180[0x21] = 0x10;
      local_180[0x22] = 1;
      local_180[0x23] = 1;
      local_180[0x24] = 0x11;
      local_180[0x25] = 0x12;
      local_180[0x26] = 0x12;
      local_180[0x27] = 0x12;
      local_180[0x28] = 0x13;
      local_180[0x29] = 0x13;
      do {
        iVar5 = piVar7[1];
        if (((iVar5 < 0) || (0x13 < iVar5)) ||
           (iVar5 = *(int *)((iVar5 + 0x230) * 4 + *(int *)(iVar1 + 0x68c)), iVar5 == 0)) {
          iVar5 = piVar7[2];
          if ((iVar5 < 0) || (0x13 < iVar5)) {
            iVar5 = 0;
          }
          else {
            iVar5 = *(int *)((iVar5 + 0x230) * 4 + *(int *)(iVar1 + 0x68c));
          }
        }
        iVar6 = *(int *)((*piVar7 + 0x1a5) * 4 + iVar1);
        if ((iVar6 != 0) && (iVar5 != 0)) {
          func_0x8310d328(iVar5,iVar6);
        }
        iVar8 = iVar8 + -1;
        piVar7 = piVar7 + 3;
      } while (iVar8 != 0);
      func_0x82b5ac40(iVar1);
      func_0x82b63bf0(iVar1);
      if (*(int *)(iVar1 + 0xecc) != 0) {
        func_0x82c7eaa8(*(int *)(iVar1 + 0xecc),*(undefined4 *)(iVar1 + 0x6b8));
      }
      uVar10 = *(uint *)(*(int *)(iVar1 + 0x68c) + 0x974);
      if ((uVar10 & 0x100) != 0) {
        *(undefined4 *)(iVar1 + 0xc5c) = 1;
        func_0x82b5d370(iVar1);
      }
      if ((uVar10 & 1) != 0) {
        *(undefined4 *)(iVar1 + 0xc68) = 1;
        func_0x82b5d370(iVar1);
      }
      if ((uVar10 & 2) != 0) {
        *(undefined4 *)(iVar1 + 0xc6c) = 1;
        func_0x82b5d370(iVar1);
        *(undefined4 *)(iVar1 + 0xc74) = 1;
        func_0x82b5d370(iVar1);
      }
      if ((uVar10 & 4) != 0) {
        *(undefined4 *)(iVar1 + 0xc70) = 1;
        func_0x82b5d370(iVar1);
        *(undefined4 *)(iVar1 + 0xc88) = 1;
        func_0x82b5d370(iVar1);
      }
      if ((uVar10 & 0x10) != 0) {
        *(undefined4 *)(iVar1 + 0xc80) = 1;
        func_0x82b5d370(iVar1);
      }
      if ((uVar10 & 0x20) != 0) {
        *(undefined4 *)(iVar1 + 0xc7c) = 1;
        func_0x82b5d370(iVar1);
      }
      if ((uVar10 & 0x40) != 0) {
        *(undefined4 *)(iVar1 + 0xc78) = 1;
        func_0x82b5d370(iVar1);
      }
      if ((uVar10 & 0x80) != 0) {
        *(undefined4 *)(iVar1 + 0xc84) = 1;
        func_0x82b5d370(iVar1);
      }
      if ((((uVar10 & 0x200) != 0) && (*(int *)(iVar1 + 0x68c) != 0)) &&
         (*(int *)(iVar1 + 0x6a4) != 0)) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6a4) + 0x710) = 1;
        func_0x82b58fc0();
      }
      if ((((uVar10 & 0x400) != 0) && (*(int *)(iVar1 + 0x68c) != 0)) &&
         (*(int *)(iVar1 + 0x6a4) != 0)) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6a4) + 0x714) = 3;
        func_0x82b58fc0();
      }
      if ((((uVar10 & 0x800) != 0) && (*(int *)(iVar1 + 0x68c) != 0)) &&
         (*(int *)(iVar1 + 0x6a4) != 0)) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6a4) + 0x714) = 0;
        func_0x82b58fc0();
      }
      if (*(int *)(iVar1 + 0x6b4) != 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6b4) + 0x48c) = 1;
      }
      if (*(int *)(iVar1 + 0x6b8) != 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6b8) + 0x48c) = 1;
      }
      if (*(int *)(iVar1 + 0x6bc) != 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6bc) + 0x48c) = 1;
      }
      if (*(int *)(iVar1 + 0x6c0) != 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6c0) + 0x48c) = 1;
      }
      if (*(int *)(iVar1 + 0x6c4) != 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6c4) + 0x48c) = 1;
      }
      if (*(int *)(iVar1 + 0x6c8) != 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6c8) + 0x48c) = 1;
      }
      if (*(int *)(iVar1 + 0x6cc) != 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6cc) + 0x48c) = 1;
      }
      if (*(int *)(iVar1 + 0x6d0) != 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6d0) + 0x48c) = 1;
      }
      if (*(int *)(iVar1 + 0x6d4) != 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6d4) + 0x48c) = 1;
      }
      if (*(int *)(iVar1 + 0x6d8) != 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6d8) + 0x48c) = 1;
      }
      if (*(int *)(iVar1 + 0x6dc) != 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x6dc) + 0x48c) = 1;
      }
      func_0x82b5d370(iVar1);
      func_0x8279d358(uVar2);
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  } while( true );
}

