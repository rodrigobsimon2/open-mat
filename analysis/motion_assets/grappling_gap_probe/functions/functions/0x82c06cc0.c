// rea decompile_all
// name: FUN_82c06cc0
// address: 0x82c06cc0
// body: available
// range: 0x82c06cc0-0x82c06e23 inclusive
// range: 0x82c06e4c-0x82c0704f inclusive
// range: 0x82c07078-0x82c074eb inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c06cc0(undefined8 param_1,undefined8 param_2,int param_3,int param_4,int param_5,
                 int param_6)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  ulonglong uVar6;
  uint uVar7;
  double extraout_f1;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  
  piVar4 = (int *)FUN_82efc8e0();
  dVar11 = extraout_f1;
  if (param_5 != -1) {
    func_0x82c00b38(piVar4,1);
  }
  if (param_3 == 0) {
    iVar5 = *piVar4;
    if ((*(int *)(iVar5 + 0x3994) != 0) &&
       ((iVar5 = entry(iVar5,(ulonglong)*(uint *)(iVar5 + 0x6ee4) + 0x330), iVar5 == 0 ||
        (param_3 = 4, *(short *)(iVar5 + 2) != 5)))) {
      param_3 = 3;
    }
    if ((*(int *)(*piVar4 + 0x53a4) != 0) && (*(int *)(*piVar4 + 0x539c) == 2)) {
      param_3 = 3;
    }
  }
  if ((piVar4[0x54] == 0) || (iVar5 = 1, piVar4[0x55] == 0)) {
    iVar5 = 0;
  }
  piVar4[0x56] = iVar5;
  dVar10 = 1.0;
  dVar9 = 0.0;
  if (iVar5 == 0) {
    piVar4[0x57] = 0;
  }
  else {
    func_0x82c00b38(piVar4,0);
    dVar8 = (double)func_0x82bff3d0();
    piVar4[0x57] = (int)(float)dVar8;
    if (0.5 < dVar8) {
      piVar4[0x57] = (int)(float)(dVar10 - dVar8);
    }
  }
  piVar4[8] = 0;
  piVar4[7] = param_3;
  piVar4[0xb] = param_4;
  piVar4[10] = -1;
  switch(param_3) {
  case 0:
  case 9:
    uVar7 = *(uint *)(*piVar4 + 0x395c);
    if (uVar7 != 0) {
      if (uVar7 == 1) {
LAB_82c06e78:
        piVar4[0xc] = 1;
        goto LAB_82c06f78;
      }
      if (2 < uVar7) {
        piVar4[0xc] = 3;
        goto LAB_82c06f78;
      }
LAB_82c06e70:
      piVar4[0xc] = 2;
      goto LAB_82c06f78;
    }
    break;
  case 3:
  case 5:
    if (*(int *)(*piVar4 + 0x399c) != 0) {
      piVar4[0xc] = 5;
      goto LAB_82c06f78;
    }
LAB_82c06e98:
    piVar4[0xc] = 4;
    goto LAB_82c06f78;
  case 4:
    if (*(int *)(*piVar4 + 0x399c) != 0) {
      piVar4[0xc] = 7;
      goto LAB_82c06f78;
    }
LAB_82c06eb8:
    piVar4[0xc] = 6;
    goto LAB_82c06f78;
  case 6:
    iVar5 = *piVar4;
    if ((*(int *)(iVar5 + 0x3994) != 0) &&
       ((iVar5 = entry(iVar5,(ulonglong)*(uint *)(iVar5 + 0x6ee4) + 0x330), iVar5 == 0 ||
        (param_3 = 4, *(short *)(iVar5 + 2) != 5)))) {
      param_3 = 3;
    }
    iVar5 = *piVar4;
    if (((*(int *)(iVar5 + 0x53a4) != 0) && (*(int *)(iVar5 + 0x539c) == 2)) || (param_3 == 3)) {
      if (*(int *)(iVar5 + 0x399c) != 0) {
        piVar4[0xc] = 5;
        goto LAB_82c06f78;
      }
      goto LAB_82c06e98;
    }
    if (param_3 == 4) {
      if (*(int *)(iVar5 + 0x399c) != 0) {
        piVar4[0xc] = 7;
        goto LAB_82c06f78;
      }
      goto LAB_82c06eb8;
    }
    if (param_3 != 6) goto LAB_82c06f78;
    uVar7 = *(uint *)(iVar5 + 0x395c);
    if (uVar7 != 0) {
      if (uVar7 == 1) goto LAB_82c06e78;
      if (2 < uVar7) {
        piVar4[0xc] = 3;
        goto LAB_82c06f78;
      }
      goto LAB_82c06e70;
    }
  }
  piVar4[0xc] = 0;
LAB_82c06f78:
  piVar4[2] = param_5;
  piVar4[0x55] = 0;
  piVar4[0xbd] = -1;
  piVar4[3] = param_6;
  piVar4[0xbe] = 4;
  piVar4[100] = 0;
  piVar4[0x65] = 0;
  piVar4[0x4a] = (int)(float)dVar9;
  piVar4[0x49] = (int)(float)dVar9;
  piVar4[0x48] = (int)(float)dVar9;
  piVar4[0x4b] = (int)(float)dVar10;
  *(undefined4 *)(*piVar4 + 0x3258) = 0;
  iVar5 = *piVar4;
  if (piVar4[2] == -1) {
    piVar4[4] = *(int *)(iVar5 + 0x6ee4);
  }
  else {
    piVar4[4] = *(int *)((piVar4[2] + 0x1bbb) * 4 + iVar5);
  }
  if ((piVar4[3] == -1) || (dVar11 <= dVar9)) {
    piVar4[6] = (int)(float)dVar9;
    piVar4[5] = 0;
  }
  else {
    iVar5 = *(int *)((piVar4[3] + 0x1bbb) * 4 + iVar5);
    piVar4[6] = (int)(float)dVar11;
    piVar4[5] = iVar5;
  }
  if (piVar4[7] < 6) {
    uVar7 = piVar4[0xb] - 1;
    uVar6 = (longlong)((int)uVar7 >> 1) + (ulonglong)((int)uVar7 < 0 && (uVar7 & 1) != 0);
  }
  else {
    uVar6 = 5;
  }
  switch(piVar4[7]) {
  default:
    iVar5 = 0;
    break;
  case 1:
    iVar5 = 1;
    break;
  case 2:
    iVar5 = 2;
    break;
  case 3:
  case 5:
    iVar5 = 3;
    break;
  case 4:
    iVar5 = 4;
    break;
  case 6:
    iVar5 = piVar4[0xc];
    if ((iVar5 == 6) || (iVar5 == 7)) {
      iVar5 = 9;
    }
    else if ((iVar5 == 4) || (iVar5 == 5)) {
      iVar5 = 8;
    }
    else {
      iVar5 = 5;
    }
    break;
  case 7:
    iVar5 = 6;
    break;
  case 8:
    iVar5 = 7;
  }
  uVar7 = piVar4[0xc];
  iVar2 = uVar7 * 4;
  iVar3 = (int)((((ulonglong)uVar7 + ((ulonglong)uVar7 & 0x7fffffff) * 2 & 0x7fffffff) * 2 + uVar6 &
                0xffffffff) << 2);
  piVar4[0x78] = *(int *)(&DAT_8333ad98 + iVar3);
  iVar5 = iVar5 * 0x10;
  piVar4[0x79] = *(int *)(&DAT_8333ae58 + iVar3);
  piVar4[0x7a] = *(int *)(iVar2 + -0x7ccc5288);
  piVar4[0x7b] = *(int *)(iVar2 + -0x7ccc52c8);
  piVar4[0x7c] = *(int *)(iVar2 + -0x7ccc52a8);
  piVar4[0x7d] = *(int *)(&DAT_8333ad20 + (int)((uVar6 & 0xffffffff) << 2));
  dVar11 = 0.01745329238474369;
  piVar4[0x7e] = (int)(*(float *)(&DAT_8333ac80 + iVar5) * 0.017453292);
  piVar4[0x7f] = (int)(*(float *)(iVar5 + -0x7ccc537c) * 0.017453292);
  piVar4[0x80] = (int)(*(float *)(&DAT_8333ac88 + iVar5) * 0.017453292);
  piVar4[0x81] = (int)(*(float *)(iVar5 + -0x7ccc5374) * 0.017453292);
  piVar4[0x82] = (int)(DAT_8333af54 * 0.017453292);
  iVar5 = func_0x82edde50(DAT_83576ff0);
  if (iVar5 != 0) {
    if ((piVar4[7] < 6) || (8 < piVar4[7])) {
      piVar4[0x7e] = (int)(float)((double)*(float *)(iVar5 + 4) * dVar11);
      piVar4[0x7f] = (int)(float)((double)*(float *)(iVar5 + 8) * dVar11);
      piVar4[0x80] = (int)(float)((double)*(float *)(iVar5 + 0xc) * dVar11);
      fVar1 = *(float *)(iVar5 + 0x10);
    }
    else {
      piVar4[0x7e] = (int)(float)((double)*(float *)(iVar5 + 0x14) * dVar11);
      piVar4[0x7f] = (int)(float)((double)*(float *)(iVar5 + 0x18) * dVar11);
      piVar4[0x80] = (int)(float)((double)*(float *)(iVar5 + 0x1c) * dVar11);
      fVar1 = *(float *)(iVar5 + 0x20);
    }
    piVar4[0x81] = (int)(float)((double)fVar1 * dVar11);
  }
  piVar4[0x9b] = DAT_8333a324;
  piVar4[0x9c] = DAT_8333a330;
  piVar4[0x5e] = (int)(float)dVar9;
  piVar4[0x5d] = (int)(float)dVar9;
  iVar5 = FUN_82b9c7e8(*piVar4,param_2);
  if (iVar5 != 0) {
    if (*(int *)(iVar5 + 8) == 1) {
      if (*(byte *)(iVar5 + 0x74) != 0xff) {
        piVar4[0x7e] = (int)(float)((double)*(byte *)(iVar5 + 0x74) * dVar11);
      }
      if (*(byte *)(iVar5 + 0x75) != 0xff) {
        piVar4[0x7f] = (int)(float)((double)*(byte *)(iVar5 + 0x75) * dVar11);
      }
      if (*(byte *)(iVar5 + 0x76) != 0xff) {
        piVar4[0x80] = (int)(float)((double)*(byte *)(iVar5 + 0x76) * dVar11);
      }
      if (*(byte *)(iVar5 + 0x77) != 0xff) {
        piVar4[0x81] = (int)(float)((double)*(byte *)(iVar5 + 0x77) * dVar11);
      }
      if (DAT_8333a318 == 0) {
        if (*(ushort *)(iVar5 + 0x80) != 0xffff) {
          piVar4[0x9b] = (int)(float)*(ushort *)(iVar5 + 0x80);
        }
        if (*(ushort *)(iVar5 + 0x82) != 0xffff) {
          piVar4[0x9c] = (int)((float)*(ushort *)(iVar5 + 0x82) * 0.01);
        }
      }
      piVar4[0x5d] = (int)(float)(*(uint *)(iVar5 + 0x70) >> 2 & 0x3f);
    }
    else if ((*(int *)(iVar5 + 8) == 2) && (DAT_8333a318 == 0)) {
      if (*(byte *)(iVar5 + 100) != 0xff) {
        piVar4[0x7e] = (int)(float)((double)*(byte *)(iVar5 + 100) * dVar11);
      }
      if (*(byte *)(iVar5 + 0x65) != 0xff) {
        piVar4[0x7f] = (int)(float)((double)*(byte *)(iVar5 + 0x65) * dVar11);
      }
      if (*(byte *)(iVar5 + 0x66) != 0xff) {
        piVar4[0x80] = (int)(float)((double)*(byte *)(iVar5 + 0x66) * dVar11);
      }
      if (*(byte *)(iVar5 + 0x67) != 0xff) {
        piVar4[0x81] = (int)(float)((double)*(byte *)(iVar5 + 0x67) * dVar11);
      }
      if (*(ushort *)(iVar5 + 0x54) != 0xffff) {
        piVar4[0x9b] = (int)(float)*(ushort *)(iVar5 + 0x54);
      }
      if (*(ushort *)(iVar5 + 0x56) != 0xffff) {
        piVar4[0x9c] = (int)((float)*(ushort *)(iVar5 + 0x56) * 0.01);
      }
    }
  }
  FUN_82efcac0(piVar4 + 0x83,piVar4 + 0x78,0x2c);
  if ((double)(float)piVar4[0x9b] < dVar9) {
    piVar4[0x9b] = 0x7f7fffff;
  }
  piVar4[0x54] = 1;
  piVar4[0x5f] = 0x40800000;
  return;
}

