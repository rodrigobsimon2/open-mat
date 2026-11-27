// rea decompile_all
// name: FUN_82e95650
// address: 0x82e95650
// body: available
// range: 0x82e95650-0x82e95977 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e95650(undefined8 param_1,undefined8 param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  undefined4 *puVar5;
  int iVar6;
  char cVar9;
  int iVar7;
  undefined8 uVar3;
  undefined4 uVar8;
  longlong lVar4;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  undefined1 auStack_110 [80];
  undefined1 auStack_c0 [192];
  
  FUN_82efc8fc();
  puVar5 = (undefined4 *)FUN_82efd1b4();
  iVar2 = (int)param_2;
  iVar6 = func_0x822c2840(*(undefined4 *)(iVar2 + 0x5c));
  entry(auStack_110,*(undefined4 *)(iVar2 + 0x5c),0);
  puVar5[2] = 0;
  *puVar5 = 0xffffffff;
  dVar14 = 0.0;
  puVar5[4] = 0;
  puVar5[1] = 2;
  puVar5[7] = 0;
  puVar5[3] = 0xffffffff;
  puVar5[5] = 0;
  puVar5[6] = 0;
  puVar5[8] = 8;
  puVar5[9] = 1;
  puVar5[10] = 0;
  puVar5[0xb] = 0xffffffff;
  puVar5[0xc] = 0;
  puVar5[0xd] = 0;
  puVar5[0xe] = 0;
  puVar5[0xf] = 0xffffffff;
  puVar5[0x10] = 0xffffffff;
  puVar5[0x11] = 0xffffffff;
  puVar5[0x12] = 0;
  puVar5[0x13] = 0;
  cVar9 = func_0x82904660(auStack_110);
  if (cVar9 == '\0') {
    if ((iVar6 == 0) ||
       (((*(short *)(iVar6 + 2) != 2 && (*(short *)(iVar6 + 2) != 3)) &&
        (*(short *)(iVar6 + 10) != 4)))) {
      uVar1 = *(uint *)(param_3 + 0x2b8);
      iVar7 = FUN_82e8f9b8(param_2);
      if ((iVar7 == 0) || ((iVar6 != 0 && (*(short *)(iVar6 + 10) == 3)))) {
        uVar3 = FUN_82e93720(auStack_c0,param_2,*(undefined4 *)(*(int *)(iVar2 + 0x5c) + 0x7570),
                             uVar1);
        FUN_82efcac0(puVar5,uVar3,0x50);
      }
      else {
        uVar3 = func_0x82e91a48(auStack_c0,*(undefined4 *)(*(int *)(iVar2 + 0x5c) + 0x7570),uVar1);
        FUN_82efcac0(puVar5,uVar3,0x50);
        if (((int)uVar1 < 3) || (5 < (int)uVar1)) {
          iVar6 = (*(int **)(iVar2 + 0x5c))[0x1bb9];
          lVar4 = (**(code **)(**(int **)(iVar2 + 0x5c) + 0x17c))();
          *(uint *)(iVar6 + 0x564) = (uint)(lVar4 != 0);
          *(undefined4 *)(*(int *)(*(int *)(iVar2 + 0x5c) + 0x6ee4) + 0x1f0) = 0;
          *(undefined4 *)(*(int *)(iVar2 + 0x5c) + 0x3f4c) = 1;
        }
        else {
          iVar6 = (*(int **)(iVar2 + 0x5c))[0x1bb9];
          uVar8 = (**(code **)(**(int **)(iVar2 + 0x5c) + 0x17c))();
          *(uint *)(iVar6 + 0x564) = (uint)LZCOUNT(uVar8) >> 5;
        }
        iVar6 = 0;
        if ((uVar1 < 8) &&
           ((uVar1 == 1 || ((((uVar1 != 2 && (uVar1 != 3)) && (uVar1 != 4)) && (uVar1 != 5)))))) {
          iVar6 = 1;
        }
        uVar8 = *(undefined4 *)
                 (&DAT_82159480 +
                 ((uint)(*(int *)(*(int *)(iVar2 + 0x5c) + 0x7570) == 1) * 2 + iVar6) * 4);
        puVar5[10] = 0;
        puVar5[7] = uVar8;
      }
      cVar9 = func_0x82904660(puVar5);
      if (cVar9 != '\0') {
        puVar5[9] = 1;
        puVar5[8] = 0x10;
        iVar6 = (*(int **)(iVar2 + 4))[0x109b];
        dVar12 = (double)(*(float *)(iVar6 + 0xa8) - *(float *)(iVar6 + 0x418));
        dVar10 = (double)(**(code **)(**(int **)(iVar2 + 4) + 200))();
        uVar3 = func_0x827a47f8((double)(float)(dVar12 - dVar10));
        dVar13 = (double)*(float *)(param_3 + 0xac);
        dVar12 = 1.0;
        dVar10 = dVar14;
        if ((dVar14 <= dVar13) && (dVar10 = dVar13, 1.0 < dVar13)) {
          dVar10 = dVar12;
        }
        dVar13 = (double)FUN_82efdc58();
        dVar11 = (double)(float)dVar13;
        dVar13 = (double)FUN_82efdb78(uVar3);
        iVar2 = *(int *)(iVar2 + 0x5c);
        *(float *)(iVar2 + 0x2c64) = (float)(dVar11 * dVar10);
        *(float *)(iVar2 + 0x2c68) = (float)dVar14;
        *(float *)(iVar2 + 0x2c6c) = (float)dVar12;
        *(float *)(iVar2 + 0x2c60) = (float)((double)(float)dVar13 * dVar10);
        *(float *)(iVar2 + 0x2c78) = (float)dVar14;
        *(float *)(iVar2 + 0x2c74) = (float)dVar14;
        *(float *)(iVar2 + 0x2c70) = (float)dVar14;
        *(float *)(iVar2 + 0x2c7c) = (float)dVar12;
      }
    }
    FUN_82efd200(puVar5);
  }
  else {
    FUN_82efcac0(puVar5,auStack_110,0x50);
    FUN_82efd200(puVar5);
  }
  return;
}

