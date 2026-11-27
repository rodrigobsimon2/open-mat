// rea decompile_all
// name: FUN_82bad940
// address: 0x82bad940
// body: available
// range: 0x82bad940-0x82badcf7 inclusive
// range: 0x82badd58-0x82bade9f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82bad940(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar5;
  ulonglong uVar4;
  longlong lVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  undefined8 local_60;
  undefined4 local_58;
  
  iVar5 = FUN_82efc8fc();
  *(undefined4 *)(iVar5 + 0x31f0) = 0xffffffff;
  *(undefined4 *)(iVar5 + 0x3200) = 0xffffffff;
  *(undefined4 *)(iVar5 + 0x31fc) = 0xffffffff;
  *(undefined4 *)(iVar5 + 0x3208) = 0xffffffff;
  *(undefined4 *)(iVar5 + 0x3204) = 0xffffffff;
  *(undefined4 *)(iVar5 + 0x3210) = 0xffffffff;
  *(undefined4 *)(iVar5 + 0x320c) = 0xffffffff;
  if (*(int *)(iVar5 + 0x7c4) == 0) {
LAB_82bad998:
    *(int *)(iVar5 + 0x3278) = *(int *)(iVar5 + 0x3278) + 1;
    return 0xffffffffffffffff;
  }
  uVar4 = func_0x82da9d18(0x48,*(int *)(iVar5 + 0x7c4),0);
  iVar8 = (int)uVar4;
  if (iVar8 == -1) goto LAB_82bad998;
  dVar12 = 0.0;
  if (iVar8 == 0x33) {
    *(undefined4 *)(iVar5 + 0x31f0) = 2;
  }
  else if (iVar8 == 0x34) {
    *(undefined4 *)(iVar5 + 0x31f0) = 2;
  }
  else if (0 < iVar8) {
    lVar6 = uVar4 + ((longlong)(iVar8 >> 1) + (ulonglong)(iVar8 < 0 && (uVar4 & 1) != 0) &
                    0x7fffffff) * -2;
    iVar9 = (int)lVar6;
    if (((lVar6 == 0) &&
        (uVar2 = *(uint *)(iVar5 + 0x31f4),
        uVar2 == (((int)uVar2 >> 1) + (uint)((int)uVar2 < 0 && (uVar2 & 1) != 0)) * 2)) &&
       (uVar2 = *(uint *)(iVar5 + 0x31f8),
       uVar2 == (((int)uVar2 >> 1) + (uint)((int)uVar2 < 0 && (uVar2 & 1) != 0)) * 2)) {
      local_60 = 0;
      local_58 = 0;
      dVar10 = (double)func_0x8279e090(iVar5 + 0xe50,&local_60);
      if (dVar10 < 250.0) {
        iVar3 = *(int *)(iVar5 + 0x2f0c);
        if ((iVar3 < 0) || (1 < iVar3)) {
          uVar4 = 0;
        }
        else {
          uVar4 = (ulonglong)*(uint *)((iVar3 + 1) * 4 + DAT_83574a68);
        }
        dVar10 = (double)func_0x8279e090(uVar4 + 0xe50,&local_60);
        if (dVar10 < 150.0) {
          *(undefined4 *)(iVar5 + 0x2ff0) = 0xffffffff;
        }
      }
    }
    else if (((iVar9 == 1) &&
             (uVar2 = *(uint *)(iVar5 + 0x31f4),
             uVar2 + (((int)uVar2 >> 1) + (uint)((int)uVar2 < 0 && (uVar2 & 1) != 0)) * -2 == 1)) &&
            (uVar2 = *(uint *)(iVar5 + 0x31f8),
            uVar2 + (((int)uVar2 >> 1) + (uint)((int)uVar2 < 0 && (uVar2 & 1) != 0)) * -2 == 1)) {
      local_60 = 0;
      local_58 = 0;
      dVar10 = (double)func_0x8279e090(iVar5 + 0xe50,&local_60);
      if (dVar10 < 250.0) {
        iVar3 = *(int *)(iVar5 + 0x2f0c);
        if ((iVar3 < 0) || (1 < iVar3)) {
          uVar4 = 0;
        }
        else {
          uVar4 = (ulonglong)*(uint *)((iVar3 + 1) * 4 + DAT_83574a68);
        }
        dVar10 = (double)func_0x8279e090(uVar4 + 0xe50,&local_60);
        if (dVar10 < 150.0) {
          *(undefined4 *)(iVar5 + 0x2ff0) = 1;
        }
      }
    }
    if (iVar8 < 0x2f) {
      uVar7 = 0x1a1;
    }
    else {
      uVar7 = 0x1a2;
      if (0x30 < iVar8) {
        uVar7 = 0x1a3;
      }
    }
    *(undefined4 *)(iVar5 + 0x3204) = uVar7;
    if (iVar9 == 0) {
      *(undefined4 *)(iVar5 + 0x31fc) = 0;
    }
    else if (iVar9 == 1) {
      *(undefined4 *)(iVar5 + 0x31fc) = 1;
    }
    iVar9 = iVar5 + 0xe88;
    if (iVar8 < 0x2f) {
      *(undefined4 *)(iVar5 + 0x31f0) = 0;
      iVar8 = func_0x82b7ac40(iVar9);
      if (iVar8 == 0) {
        if (iVar9 != 0) {
          sVar1 = *(short *)(iVar5 + 0xe8a);
          if ((sVar1 == 6) || (sVar1 == 7)) {
            *(undefined4 *)(iVar5 + 0x2f7c) = 0;
            *(undefined4 *)(iVar5 + 0x2f80) = 0xffffffff;
          }
          else if ((sVar1 == 8) || (sVar1 == 9)) {
            *(undefined4 *)(iVar5 + 0x2f94) = 0;
            *(undefined4 *)(iVar5 + 0x2f98) = 0xffffffff;
          }
        }
      }
      else {
        *(undefined4 *)(iVar5 + 0x2f64) = 0;
        *(undefined4 *)(iVar5 + 0x2f68) = 0xffffffff;
      }
    }
    else {
      *(undefined4 *)(iVar5 + 0x31f0) = 1;
      iVar8 = func_0x82b7ac40(iVar9);
      if (iVar8 == 0) {
        if (iVar9 != 0) {
          sVar1 = *(short *)(iVar5 + 0xe8a);
          if ((sVar1 == 6) || (sVar1 == 7)) {
            *(undefined4 *)(iVar5 + 0x2f84) = 0;
            *(undefined4 *)(iVar5 + 0x2f88) = 0xffffffff;
          }
          else if ((sVar1 == 8) || (sVar1 == 9)) {
            *(undefined4 *)(iVar5 + 0x2f9c) = 0;
            *(undefined4 *)(iVar5 + 0x2fa0) = 0xffffffff;
          }
        }
      }
      else {
        *(undefined4 *)(iVar5 + 0x2f6c) = 0;
        *(undefined4 *)(iVar5 + 0x2f70) = 0xffffffff;
      }
    }
  }
  sVar1 = *(short *)(iVar5 + 0xdee);
  if (sVar1 < 100) {
    if (*(int *)(DAT_83574a68 + 0x10c) == 0) {
      iVar8 = 0;
    }
    else {
      iVar8 = ((uint)LZCOUNT(*(int *)(DAT_83574a68 + 0x10c) + -1) >> 5 ^ 1) + 1;
    }
    goto LAB_82badd84;
  }
  if (sVar1 < 0xca) {
    switch(sVar1) {
    case 100:
    case 0x65:
      iVar8 = 3;
      break;
    case 0x66:
    case 0x67:
      iVar8 = 4;
      break;
    default:
      goto switchD_82badcf4_caseD_68;
    case 0x6a:
    case 0x6b:
      iVar8 = 5;
      break;
    case 0x6c:
    case 0x6d:
      iVar8 = 6;
      break;
    case 0x7a:
    case 0x7b:
      iVar8 = 7;
    }
  }
  else {
switchD_82badcf4_caseD_68:
    iVar8 = -1;
  }
LAB_82badd84:
  iVar9 = *(int *)(iVar5 + 0x31f0);
  *(int *)(iVar5 + 0x328c) = iVar8;
  if ((iVar9 < 0) || (2 < iVar9)) {
    dVar10 = 0.5;
  }
  else {
    lVar6 = (longlong)*(int *)((iVar9 + 0xc59) * 4 + iVar5);
    dVar10 = (double)((float)(longlong)*(int *)(iVar5 + 0x316c) +
                      (float)(longlong)*(int *)(iVar5 + 0x3168) +
                     (float)(longlong)*(int *)(iVar5 + 0x3164));
    if (dVar10 == dVar12) {
      dVar10 = (double)lVar6;
    }
    else {
      dVar10 = (double)(float)((double)lVar6 / dVar10);
    }
  }
  dVar11 = 1.0;
  if ((dVar10 <= 1.0) && (dVar11 = dVar10, dVar10 < dVar12)) {
    dVar11 = dVar12;
  }
  iVar8 = *(int *)(iVar5 + 0x3278);
  *(undefined4 *)(iVar5 + 0x3278) = 0;
  return (ulonglong)
         (uint)(int)((*(float *)(iVar5 + 0x31e0) - (float)(longlong)iVar8) * (float)(1.0 - dVar11));
}

