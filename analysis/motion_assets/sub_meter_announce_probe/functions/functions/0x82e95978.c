// rea decompile_all
// name: FUN_82e95978
// address: 0x82e95978
// body: available
// range: 0x82e95978-0x82e95f9f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e95978(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  bool bVar4;
  ulonglong uVar5;
  undefined4 *puVar7;
  undefined8 uVar6;
  short *psVar8;
  int iVar9;
  char cVar11;
  int iVar10;
  longlong lVar12;
  double dVar13;
  double dVar14;
  undefined8 local_240;
  undefined8 local_238;
  undefined8 local_230;
  undefined8 local_228;
  undefined8 local_220;
  undefined8 local_218;
  undefined8 local_210;
  int local_1a0;
  int local_19c;
  
  uVar5 = ZEXT48(&stack0x00000000);
  puVar7 = (undefined4 *)FUN_82efc8f4();
  iVar2 = (int)param_2;
  iVar9 = *(int *)(iVar2 + 0x5c);
  dVar14 = 0.0;
  FUN_82efcac0(uVar5 - 0x1a0,(ulonglong)*(uint *)(iVar9 + 0x6ee4) + 0x330,0x50);
  if (local_19c == 3) {
    uVar6 = func_0x82b9c7e8(iVar9,uVar5 - 0x1a0);
    psVar8 = (short *)func_0x82b97330(iVar9,uVar6);
  }
  else {
    uVar6 = func_0x82b994e8();
    psVar8 = (short *)func_0x82b99578(iVar9,uVar6);
  }
  if (psVar8 == (short *)0x0) {
    puVar7[4] = (float)dVar14;
    *puVar7 = 0xffffffff;
    puVar7[7] = (float)dVar14;
    puVar7[1] = 2;
    puVar7[2] = 0;
    puVar7[3] = 0xffffffff;
    puVar7[5] = 0;
    puVar7[6] = 0;
    puVar7[8] = 8;
    puVar7[9] = 1;
    puVar7[10] = 0;
    puVar7[0xb] = 0xffffffff;
    puVar7[0xc] = 0;
    puVar7[0xd] = 0;
    puVar7[0xe] = 0;
    puVar7[0xf] = 0xffffffff;
    puVar7[0x10] = 0xffffffff;
    puVar7[0x11] = 0xffffffff;
    puVar7[0x12] = 0;
    puVar7[0x13] = 0;
    return puVar7;
  }
  uVar3 = (uint)LZCOUNT(*(int *)(*(int *)(iVar2 + 0x5c) + 0x7640) + -1) >> 5;
  uVar6 = func_0x82cb66d0();
  func_0x82cb6820(*(undefined4 *)(iVar2 + 0x5c));
  if ((((psVar8[1] == 2) || (psVar8[1] == 3)) || (iVar9 = func_0x82b95cf8(psVar8), iVar9 != 0)) ||
     (bVar4 = false, psVar8[5] == 3)) {
    bVar4 = true;
  }
  if (((*psVar8 == 600) && (uVar3 != 0)) || (bVar4)) {
    func_0x82cb97c0(uVar5 - 0xb0,*(undefined4 *)(iVar2 + 0x5c),0);
    cVar11 = func_0x82904660(uVar5 - 0xb0);
    if (((cVar11 == '\0') ||
        (iVar9 = func_0x82cb66b0(*(undefined4 *)(iVar2 + 0x5c),uVar6), iVar9 == 0)) ||
       ((iVar9 = *(int *)(iVar2 + 0x5c), *(int *)(*(int *)(iVar9 + 0x426c) + 0xb0) != 0 ||
        (((*(int *)(iVar9 + 0x76e0) != 0 || (*(int *)(iVar9 + 0x76a8) != 0)) || (uVar3 != 0)))))) {
      iVar9 = func_0x82cb66b0(*(undefined4 *)(iVar2 + 0x5c),uVar6);
      if (iVar9 == 0) {
        iVar9 = *(int *)(iVar2 + 0x5c);
        if (*(int *)(*(int *)(iVar9 + 0x426c) + 0xb0) == 0) {
          if ((dVar14 < (double)*(float *)(iVar2 + 0x60)) &&
             (dVar13 = -(double)(float)((double)DAT_833c80f0 * (double)DAT_8333a044 -
                                       (double)*(float *)(iVar2 + 0x60)),
             *(float *)(iVar2 + 0x60) = (float)dVar13, dVar13 < dVar14)) {
            *(float *)(iVar2 + 0x60) = (float)dVar14;
          }
          iVar10 = func_0x82b95cf8(psVar8);
          if (iVar10 == 0) {
            *(float *)(iVar2 + 0x60) = (float)dVar14;
          }
          else {
            dVar13 = (double)func_0x82c5e8f8(iVar9,1);
            dVar13 = (double)func_0x827a47f8((double)(float)(dVar13 - (double)*(float *)(*(int *)(
                                                  iVar2 + 0x5c) + 0x3dbc)));
            if (0.2617993950843811 < ABS(dVar13)) {
              *(float *)(iVar2 + 0x60) = DAT_833c80f8 * 0.5;
            }
          }
          if (*(int *)(*(int *)(iVar2 + 0x5c) + 0x7570) == 0) {
            func_0x82b975c8();
          }
          func_0x82cb92b0(uVar5 - 0x100,*(undefined4 *)(iVar2 + 0x5c),0);
          cVar11 = func_0x82904660(uVar5 - 0x100);
          if (cVar11 != '\0') {
            FUN_82efcac0(uVar5 - 0x290,uVar5 - 0x100,0x50);
            *(float *)(iVar2 + 0x60) = (float)dVar14;
          }
          if ((-1 < *(int *)(*(int *)(iVar2 + 0x5c) + 0x670)) ||
             (cVar11 = func_0x82b6f5d8(uVar5 - 0x290), cVar11 == '\0')) goto LAB_82e95ef4;
          iVar9 = *(int *)(iVar2 + 0x5c);
          FUN_82efcac0(uVar5 - 0x240,(ulonglong)*(uint *)(iVar9 + 0x6ee4) + 0x330,0x50);
          iVar9 = func_0x822c1278(iVar9,uVar5 - 0x240);
          if ((iVar9 == 0) ||
             (((*(short *)(iVar9 + 4) != 1 || (*(short *)(iVar9 + 10) == 3)) ||
              (*(short *)(iVar9 + 10) == 4)))) goto LAB_82e95ef4;
          func_0x82e8fdb0(uVar5 - 0x1f0,param_2);
          iVar10 = func_0x822c1278(*(undefined4 *)(iVar2 + 0x5c),uVar5 - 0x1f0);
          FUN_82efcac0(uVar5 - 0x2a8,uVar5 - 0x208,0x18);
          cVar11 = func_0x82b7be60(uVar5 - 0x1f0,local_240,local_238,local_230,local_228,local_220,
                                   local_218,local_210);
          if (cVar11 == '\0') goto LAB_82e95ef4;
          if ((iVar10 == 0) || (*(short *)(iVar9 + 8) != *(short *)(iVar10 + 8))) {
            if (*(short *)(iVar9 + 8) == 0x18) {
              lVar12 = func_0x82e8fca0();
            }
            else {
              lVar12 = func_0x82e8fa28(uVar5 - 0x150,param_2);
            }
          }
          else {
            lVar12 = uVar5 - 0x1f0;
          }
        }
        else {
          *(float *)(iVar2 + 0x60) = (float)dVar14;
          lVar12 = func_0x82e95650(uVar5 - 0x100,param_2,*(undefined4 *)(iVar9 + 0x426c));
        }
      }
      else {
        lVar12 = func_0x82e952c0(uVar5 - 0x100,param_2,uVar6);
      }
    }
    else {
      FUN_82efcac0(uVar5 - 0x290,uVar5 - 0xb0,0x50);
      sVar1 = psVar8[4];
      if (((sVar1 != 0x19) && (sVar1 != 0x1a)) && ((sVar1 != 0x1b && (sVar1 != 0x1c))))
      goto LAB_82e95ef4;
      func_0x82e8fa28(uVar5 - 0x1f0,param_2);
      cVar11 = func_0x82904660(uVar5 - 0x1f0);
      if (cVar11 == '\0') goto LAB_82e95ef4;
      lVar12 = uVar5 - 0x1f0;
    }
  }
  else {
    if (psVar8[2] == 8) {
      func_0x82b7fe00(uVar5 - 0x150,uVar5 - 0x290,0xffffffffffffffff);
      goto LAB_82e95ef4;
    }
    if ((((local_1a0 == 0x7a22f) || (local_1a0 == 0x7a230)) ||
        ((local_1a0 == 0x7a231 || (local_1a0 == 0x7a232)))) &&
       (*(int *)(*(int *)(iVar2 + 0x5c) + 0x76a4) != 0)) {
      func_0x82b7fe00(uVar5 - 0x150,uVar5 - 0x290,500000);
      goto LAB_82e95ef4;
    }
    lVar12 = uVar5 - 0x1a0;
  }
  FUN_82efcac0(uVar5 - 0x290,lVar12,0x50);
LAB_82e95ef4:
  if (psVar8[2] == 0xb) {
    iVar9 = *(int *)(iVar2 + 0x5c);
    FUN_82efcac0(uVar5 - 0x2a8,iVar9 + 0x6168,0x18);
    cVar11 = func_0x82b97cc0(uVar5 - 0x290,*(undefined8 *)(iVar9 + 0x6130),
                             *(undefined8 *)(iVar9 + 0x6138),*(undefined8 *)(iVar9 + 0x6140),
                             *(undefined8 *)(iVar9 + 0x6148),*(undefined8 *)(iVar9 + 0x6150),
                             *(undefined8 *)(iVar9 + 0x6158),*(undefined8 *)(iVar9 + 0x6160));
    if (cVar11 != '\0') {
      func_0x82b7fe00(uVar5 - 0x150,uVar5 - 0x290,0xffffffffffffffff);
    }
  }
  cVar11 = func_0x82b6f5d8(uVar5 - 0x290);
  if (cVar11 != '\0') {
    *(undefined4 *)(*(int *)(*(int *)(iVar2 + 0x5c) + 0x6ee4) + 0x1f0) = 0;
    *(undefined4 *)(*(int *)(iVar2 + 0x5c) + 0x3f4c) = 1;
  }
  FUN_82efcac0(puVar7,uVar5 - 0x290,0x50);
  return puVar7;
}

