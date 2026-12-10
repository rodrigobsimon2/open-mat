// rea decompile_all
// name: FUN_82c3e890
// address: 0x82c3e890
// body: available
// range: 0x82c3e890-0x82c3edcf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d96417d041fed310064b541ca8c9c697e997a374d8ebd56aaa0fce1d6257860
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony4_probe/seeds.tsv (sha256 8d423f1eca6cef5afd0bb88bebdeff6dcf02e5aaa9c457ad2ab8ec8b87718fb9: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82c3e890(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  int extraout_r4;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  char cVar11;
  int *piVar10;
  undefined4 local_90 [36];
  
  FUN_82efc8f4();
  uVar9 = 0;
  if ((DAT_83574960 & 0x20000) != 0) {
    cVar11 = -1;
    func_0x82302e28(*(undefined4 *)(DAT_8335d4a0 + 0x18));
    iVar3 = func_0x822ff138();
    if (iVar3 != 0) {
      if (*(short *)(iVar3 + 2) == 1000) {
        cVar11 = '\0';
      }
      else if (*(short *)(iVar3 + 4) == 1000) {
        cVar11 = '\x01';
      }
      if (cVar11 == extraout_r4) {
        iVar3 = func_0x82304878(*(undefined4 *)(DAT_8335d4a0 + 0x18));
        uVar9 = (uint)(iVar3 != 0);
        piVar10 = *(int **)(*(int *)(DAT_8335d4a0 + 0x14) + 4);
        if (piVar10 != (int *)0x0) {
          iVar3 = func_0x822f5920(piVar10);
          if (iVar3 != 0) {
            uVar9 = uVar9 | 2;
          }
          iVar3 = *(int *)(*(int *)(DAT_8335d4a0 + 8) + 0xb4);
          if (((*(byte *)(iVar3 + 8) & 1) != 0) || ((*(byte *)(iVar3 + 10) & 0x10) != 0)) {
            if (*(ushort *)(piVar10 + 0x17f0) < *(ushort *)(piVar10 + 0xe)) {
              uVar9 = uVar9 | 0x80;
            }
            else {
              uVar9 = uVar9 | 0x100;
            }
          }
          iVar3 = func_0x822f5728(piVar10);
          if (iVar3 != 0) {
            uVar9 = uVar9 | 0x800;
          }
          iVar3 = func_0x822f5748(piVar10);
          if (iVar3 != 0) {
            uVar9 = uVar9 | 0x400;
          }
          iVar3 = func_0x822f5768(piVar10);
          if (iVar3 != 0) {
            uVar9 = uVar9 | 0x200;
          }
          iVar3 = (**(code **)(*piVar10 + 0x70))(piVar10);
          if (iVar3 != 0) {
            uVar9 = uVar9 | 0x1000;
          }
        }
        iVar3 = *(int *)(*(int *)(DAT_8335d4a0 + 8) + 0xb4);
        if ((*(byte *)(iVar3 + 0xb) & 4) != 0) {
          uVar9 = uVar9 | 4;
        }
        iVar7 = *(int *)(*(int *)(*(int *)(DAT_8335d4a0 + 0x14) + 4) + 0x80);
        uVar5 = (uint)*(byte *)(iVar7 + 8);
        if ((((uVar5 != 0) && (iVar7 = uVar5 * 0x1c + *(int *)(iVar7 + 4), iVar7 != 0x1c)) &&
            (*(char *)(iVar7 + -0x14) == '\x02')) && (*(short *)(iVar7 + -0x10) == 2)) {
          uVar9 = uVar9 | 0x20;
        }
        if ((*(byte *)(iVar3 + 10) & 1) != 0) {
          uVar9 = uVar9 | 0x40;
        }
      }
      else {
        iVar3 = *(int *)(*(int *)(DAT_8335d4a0 + 0x14) + 4);
        if (iVar3 != 0) {
          iVar7 = func_0x822f5748(iVar3);
          if (iVar7 != 0) {
            uVar9 = 0x200;
          }
          iVar3 = func_0x822f5768(iVar3);
          if (iVar3 != 0) {
            uVar9 = uVar9 | 0x400;
          }
        }
      }
    }
  }
  if (((DAT_8335d5b0 != 0) && (*(int *)(DAT_8335d5b0 + 4) == 0)) &&
     (*(int *)(DAT_8335d5b0 + 0x13b4) != 0)) {
    uVar9 = uVar9 | 0x40;
  }
  if (((DAT_8357490c & 0x400) != 0) && (iVar3 = func_0x82eda4e8(&DAT_83574900), iVar3 == 0)) {
    uVar5 = 0;
    if (DAT_83574903 < 7) {
      if (DAT_83574903 == 1) {
        uVar5 = 2;
      }
      else if (DAT_83574903 == 2) {
        uVar5 = 3;
      }
      else if (DAT_83574903 == 3) {
        uVar5 = 4;
      }
      else if (((DAT_83574903 == 4) || (DAT_83574903 == 5)) || (DAT_83574903 != 0)) {
        uVar5 = 5;
      }
      else {
        uVar5 = 1;
      }
    }
    bVar1 = false;
    if ((DAT_8335d5b0 != 0) &&
       ((*(int *)(DAT_8335d5b0 + 4) == 0 || (*(int *)(DAT_8335d5b0 + 4) == 1)))) {
      bVar1 = true;
    }
    bVar2 = false;
    uVar6 = DAT_83574960 >> 0x11 & 1;
    if ((uVar6 == 0) && (DAT_8335e8ac != 0)) {
      bVar2 = true;
    }
    uVar8 = DAT_835420cc >> 0xb & 0xf;
    if (extraout_r4 == 0) {
      if (((uVar8 == uVar5) || (uVar6 != 0)) || ((bVar1 || (bVar2)))) {
        uVar9 = uVar9 | 0x10;
      }
    }
    else if ((((uVar8 == uVar5) || (uVar6 != 0)) || (bVar1)) || (bVar2)) {
      uVar9 = uVar9 | 8;
    }
  }
  iVar3 = func_0x82eda370(&DAT_83574900);
  if ((iVar3 != 0) && ((*(uint *)(&DAT_83542184 + extraout_r4 * 0x50e8) & 0x80000000) != 0)) {
    uVar9 = uVar9 | 0x1000;
  }
  if (((uVar9 & 0x1000) == 0) &&
     (iVar3 = func_0x82c34e88((int)(*(uint *)(&DAT_835420d0 + extraout_r4 * 0x50e8) << 0x15 |
                                   *(uint *)(&DAT_835420d0 + extraout_r4 * 0x50e8) >> 0xb) >> 0x18),
     iVar3 == 4)) {
    uVar9 = uVar9 | 0x2000;
  }
  local_90[4] = 0x3cadd253;
  local_90[0] = 0x705e8fb4;
  local_90[0xc] = 0x93c96a00;
  local_90[1] = 0xcc7748bc;
  local_90[2] = 0x80b3b94c;
  local_90[5] = 0x2f34d1f8;
  local_90[3] = 0x12e47f22;
  local_90[7] = 0x6ca818ef;
  local_90[6] = 0x66cc7dc1;
  local_90[10] = 0x1c96d1c0;
  local_90[8] = 0x6b8bc6d8;
  local_90[9] = 0x1749d772;
  local_90[0xb] = 0xdbc3ed75;
  uVar4 = 0;
  local_90[0xd] = 0xd486b84c;
  uVar5 = 0;
  do {
    uVar6 = 1 << (uVar5 + (((int)uVar5 >> 5) + (uint)((int)uVar5 < 0 && (uVar5 & 0x1f) != 0)) *
                          -0x20 & 0x3f) & uVar9;
    if (uVar6 != 0) {
      if ((uVar5 == 4) && ((uVar9 & 0x1000) != 0)) {
        uVar9 = func_0x827a87d0(0x1749d772,uVar6,0);
        uVar4 = 0x3cadd253;
        if (0x4a < uVar9 % 100) {
          uVar4 = 0x93c96a00;
        }
      }
      else {
        uVar4 = local_90[uVar5];
      }
      break;
    }
    uVar5 = uVar5 + 1;
  } while ((int)uVar5 < 0xe);
  func_0x827d6f10(*(undefined4 *)(DAT_833dfa84 + 0x48),0xa9,uVar4);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

