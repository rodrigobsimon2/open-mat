// rea decompile_all
// name: FUN_82cec338
// address: 0x82cec338
// body: available
// range: 0x82cec338-0x82cec6ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cec338(undefined8 param_1,ulonglong param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  undefined4 uVar5;
  uint *puVar6;
  int iVar7;
  longlong lVar8;
  double dVar9;
  double dVar10;
  
  puVar4 = (uint *)FUN_82efc908();
  uVar2 = *puVar4;
  if (uVar2 == 0) {
    return 0;
  }
  uVar3 = *(uint *)(uVar2 + 0x3d70);
  uVar5 = *(undefined4 *)(uVar2 + 0x3d20);
  uVar1 = *(undefined4 *)(uVar2 + 0x3d24);
  *(uint *)(uVar2 + 0x3d70) = uVar3 & 0xfffdffff;
  dVar10 = 0.0;
  dVar9 = 1.0;
  *(uint *)(*puVar4 + 0x3d70) = *(uint *)(*puVar4 + 0x3d70) & 0xfffeffff;
  *(uint *)(*puVar4 + 0x3d70) = *(uint *)(*puVar4 + 0x3d70) & 0xffff7fff;
  uVar2 = *puVar4;
  *(undefined4 *)(uVar2 + 0x3d1c) = 0;
  *(undefined4 *)(uVar2 + 0x3d18) = 0;
  *(undefined4 *)(uVar2 + 0x3d10) = 0xffffffff;
  *(undefined4 *)(uVar2 + 0x3d14) = 0;
  *(undefined4 *)(uVar2 + 0x3d44) = 0xffffffff;
  *(undefined4 *)(uVar2 + 0x3d20) = 0;
  *(undefined4 *)(uVar2 + 0x3d40) = 0xffffffff;
  *(undefined4 *)(uVar2 + 0x3d24) = 0;
  *(undefined4 *)(uVar2 + 0x3d34) = 0;
  *(undefined4 *)(uVar2 + 0x3d38) = 0;
  *(undefined4 *)(uVar2 + 0x3d30) = 0;
  *(undefined4 *)(uVar2 + 0x3d3c) = 0x43340000;
  *(undefined4 *)(uVar2 + 0x3d2c) = 0;
  *(undefined4 *)(uVar2 + 0x3d28) = 0;
  *(undefined4 *)(uVar2 + 0x3d58) = 0;
  *(undefined4 *)(uVar2 + 0x3d54) = 0;
  *(undefined4 *)(uVar2 + 0x3d50) = 0;
  *(undefined4 *)(uVar2 + 0x3d5c) = 0x3f800000;
  *(undefined4 *)(uVar2 + 0x3d68) = 0;
  *(undefined4 *)(uVar2 + 0x3d64) = 0;
  *(undefined4 *)(uVar2 + 0x3d60) = 0;
  *(undefined4 *)(uVar2 + 0x3d6c) = 0x3f800000;
  *(uint *)(uVar2 + 0x3d70) = *(uint *)(uVar2 + 0x3d70) & 0x7ff;
  *(undefined4 *)(*puVar4 + 0x3d20) = uVar5;
  *(undefined4 *)(*puVar4 + 0x3d24) = uVar1;
  *(uint *)(*puVar4 + 0x3d70) =
       (uint)((-(((param_2 & 0xffffffff) >> 0x1f) + (ulonglong)(param_2 < 10000)) &
              (ulonglong)(uVar3 >> 0xe) & 1) << 0xe) | *(uint *)(*puVar4 + 0x3d70) & 0xffffbfff;
  *(undefined4 *)(*puVar4 + 0x3d80) = 0;
  *(undefined4 *)(*puVar4 + 0x3d84) = 0;
  func_0x82b45908(0x404e000000000000,*puVar4);
  puVar4[6] = 0xffffffff;
  puVar4[7] = 0;
  puVar4[8] = 0;
  puVar4[9] = 0;
  lVar8 = 10;
  puVar6 = puVar4 + 9;
  do {
    puVar6 = puVar6 + 1;
    *puVar6 = 0xffffffff;
    lVar8 = lVar8 + -1;
  } while (lVar8 != 0);
  puVar4[0x15] = 0;
  puVar4[3] = 0;
  puVar4[4] = 0;
  puVar4[5] = 0;
  if (DAT_83574a00 != 0) {
    func_0x82eea638();
  }
  if (*(int **)(*puVar4 + 0x3e28) != (int *)0x0) {
    (**(code **)(**(int **)(*puVar4 + 0x3e28) + 0x24))();
  }
  if (*puVar4 != 0) {
    func_0x82b45908(dVar10);
  }
  if ((((*(int *)(*puVar4 + 0x17c) != 0) && (*(int *)(*(int *)(*puVar4 + 0x17c) + 17000) == 1)) &&
      (DAT_83574a68 != 0)) && (*(int *)(DAT_83574a68 + 4) != 0)) {
    *(undefined4 *)(*(int *)(*(int *)(DAT_83574a68 + 4) + 0x3284) + 0xc) = 1;
  }
  if (((*(int *)(*puVar4 + 0x180) != 0) && (*(int *)(*(int *)(*puVar4 + 0x180) + 17000) == 1)) &&
     ((DAT_83574a68 != 0 && (*(int *)(DAT_83574a68 + 8) != 0)))) {
    *(undefined4 *)(*(int *)(*(int *)(DAT_83574a68 + 8) + 0x3284) + 0xc) = 1;
  }
  iVar7 = (int)param_2;
  if (iVar7 < 10000) {
    puVar4[7] = 1;
  }
  FUN_82efcf48((ulonglong)*puVar4 + 0x3bc4,(ulonglong)*puVar4 + 0x3ab0,0x114);
  if (iVar7 < 0x1f5) {
    if (iVar7 == 500) {
      uVar5 = 0x1f5;
    }
    else if (iVar7 == 100) {
      uVar5 = 0x65;
    }
    else {
      if (iVar7 == 200) {
        uVar2 = *puVar4;
        *(float *)(uVar2 + 0x3d14) = (float)dVar10;
        *(undefined4 *)(uVar2 + 0x3d10) = 0xc9;
        if (DAT_8333a560 == 0) {
          return 0;
        }
        *(float *)(*puVar4 + 0x3d1c) = (float)(longlong)DAT_8333a568;
        if ((DAT_8333a564 != 0) && ((double)*(float *)(*puVar4 + 0x3d1c) <= dVar10)) {
          *(float *)(*puVar4 + 0x3d1c) = (float)dVar9;
        }
        uVar2 = *puVar4;
        if ((double)*(float *)(uVar2 + 0x3d1c) <= dVar10) {
          return 0;
        }
        *(uint *)(uVar2 + 0x3d70) = *(uint *)(uVar2 + 0x3d70) | 0x40000;
        return 0;
      }
      if (iVar7 != 300) {
        return 0;
      }
      uVar5 = 0x12d;
    }
  }
  else if (iVar7 == 10000) {
    uVar5 = 0x2711;
  }
  else {
    if (iVar7 != 0x2774) {
      return 0;
    }
    uVar5 = 0x2775;
  }
  uVar2 = *puVar4;
  *(undefined4 *)(uVar2 + 0x3d10) = uVar5;
  *(float *)(uVar2 + 0x3d14) = (float)dVar10;
  return 0;
}

