// rea decompile_all
// name: FUN_82d574d0
// address: 0x82d574d0
// body: available
// range: 0x82d574d0-0x82d578cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d574d0(void)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  uint uVar11;
  ulonglong uVar10;
  longlong lVar12;
  longlong lVar13;
  undefined1 auStack_50 [80];
  
  iVar2 = FUN_82efc8f8();
  uVar9 = DAT_833c8bdc;
  puVar3 = (uint *)func_0x8277ddb8(auStack_50,DAT_833c8bdc,0xffffffff8214f580);
  uVar11 = *puVar3;
  *(uint *)(iVar2 + 0x28) = uVar11;
  *(uint *)(iVar2 + 0x2c) = puVar3[1];
  if ((uVar11 & 0xffff) < (uint)(*(int *)(DAT_833c9878 + 0x10) - *(int *)(DAT_833c9878 + 8) >> 3)) {
    puVar3 = (uint *)((uVar11 & 0xffff) * 8 + *(int *)(DAT_833c9878 + 8));
    if (*puVar3 == uVar11) {
      uVar11 = puVar3[1];
      goto LAB_82d57564;
    }
  }
  uVar11 = 0;
LAB_82d57564:
  *(uint *)(iVar2 + 0x2c) = uVar11;
  if (uVar11 == 0) {
    func_0x8277e540(uVar9,0xffffffff8214f580);
    puVar4 = (undefined4 *)func_0x8277ddb8(auStack_50,uVar9,0xffffffff8214f580);
    *(undefined4 *)(iVar2 + 0x28) = *puVar4;
    *(undefined4 *)(iVar2 + 0x2c) = puVar4[1];
  }
  if ((DAT_83532a00 & 1) == 0) {
    DAT_83532a00 = DAT_83532a00 | 1;
    func_0x827a0568(0xffffffff835329f0,0xffffffff820ea8c8);
  }
  puVar4 = (undefined4 *)func_0x8277dc80(auStack_50,DAT_833c8bdc,0xffffffff835329f0);
  uVar11 = DAT_83532a00;
  uVar1 = DAT_83532a00 & 2;
  *(undefined4 *)(iVar2 + 0x30) = *puVar4;
  *(undefined4 *)(iVar2 + 0x34) = puVar4[1];
  if (uVar1 == 0) {
    DAT_83532a00 = uVar11 | 2;
    func_0x827a0568(0xffffffff835329e0,0xffffffff820e7b18);
    uVar11 = DAT_83532a00;
  }
  if ((uVar11 & 4) == 0) {
    DAT_83532a00 = uVar11 | 4;
    func_0x827a0568(0xffffffff835329d0,0xffffffff820e7b08);
    uVar11 = DAT_83532a00;
  }
  if ((uVar11 & 8) == 0) {
    DAT_83532a00 = uVar11 | 8;
    func_0x827a0568(0xffffffff835329c0,0xffffffff820e7d18);
    uVar11 = DAT_83532a00;
  }
  if ((uVar11 & 0x10) == 0) {
    DAT_83532a00 = uVar11 | 0x10;
    func_0x827a0568(0xffffffff835329b0,0xffffffff820e7d08);
  }
  iVar5 = func_0x8277b078(*(undefined4 *)(iVar2 + 0x34),0xffffffff835329e0);
  iVar6 = func_0x8277b078(*(undefined4 *)(iVar2 + 0x34),0xffffffff835329d0);
  iVar7 = func_0x8277b078(*(undefined4 *)(iVar2 + 0x34),0xffffffff835329c0);
  iVar8 = func_0x8277b078(*(undefined4 *)(iVar2 + 0x34),0xffffffff835329b0);
  lVar13 = -1;
  lVar12 = ((ulonglong)*(uint *)(iVar2 + 4) & 0x3fffffff) << 2;
  *(undefined2 *)(iVar2 + 0x42) = *(undefined2 *)(iVar5 + 0x10);
  *(undefined2 *)(iVar2 + 0x44) = *(undefined2 *)(iVar6 + 0x10);
  *(undefined2 *)(iVar2 + 0x46) = *(undefined2 *)(iVar7 + 0x10);
  *(undefined2 *)(iVar2 + 0x48) = *(undefined2 *)(iVar8 + 0x10);
  *(undefined2 *)(iVar2 + 0x4c) = *(undefined2 *)(iVar5 + 0x12);
  *(undefined2 *)(iVar2 + 0x4e) = *(undefined2 *)(iVar6 + 0x12);
  *(undefined2 *)(iVar2 + 0x50) = *(undefined2 *)(iVar7 + 0x12);
  *(undefined2 *)(iVar2 + 0x52) = *(undefined2 *)(iVar8 + 0x12);
  if (0x3fffffff < *(uint *)(iVar2 + 4)) {
    lVar12 = -1;
  }
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    uVar9 = func_0x8279dd90((lVar12 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar9 = func_0x8279cf88(lVar12);
  }
  iVar5 = 0;
  *(undefined4 *)(iVar2 + 0x38) = uVar9;
  if (0 < *(int *)(iVar2 + 4)) {
    iVar6 = 0;
    do {
      iVar5 = iVar5 + 1;
      *(undefined4 *)(iVar6 + *(int *)(iVar2 + 0x38)) = 0;
      iVar6 = iVar6 + 4;
    } while (iVar5 < *(int *)(iVar2 + 4));
  }
  lVar12 = ((ulonglong)*(uint *)(iVar2 + 4) & 0x3fffffff) << 2;
  if (0x3fffffff < *(uint *)(iVar2 + 4)) {
    lVar12 = -1;
  }
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    uVar9 = func_0x8279dd90((lVar12 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar9 = func_0x8279cf88(lVar12);
  }
  iVar5 = 0;
  *(undefined4 *)(iVar2 + 0x3c) = uVar9;
  if (0 < *(int *)(iVar2 + 4)) {
    iVar6 = 0;
    do {
      iVar5 = iVar5 + 1;
      *(undefined4 *)(iVar6 + *(int *)(iVar2 + 0x3c)) = 0;
      iVar6 = iVar6 + 4;
    } while (iVar5 < *(int *)(iVar2 + 4));
  }
  FUN_82d56f40(iVar2);
  FUN_82d57158(iVar2);
  uVar10 = (ulonglong)*(uint *)(iVar2 + 0xc);
  if (uVar10 != 0) {
    *(undefined4 *)(iVar2 + 0x110) = 0;
    if (uVar10 < 0x15555556) {
      lVar13 = (uVar10 + ((ulonglong)*(uint *)(iVar2 + 0xc) & 0x7fffffff) * 2 & 0x3fffffff) << 2;
    }
    iVar5 = func_0x8279d3b0();
    if (iVar5 == 0) {
      uVar9 = func_0x8279dd90((lVar13 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar9 = func_0x8279cf88(lVar13);
    }
    uVar11 = 0;
    *(undefined4 *)(iVar2 + 0x114) = uVar9;
    if (*(int *)(iVar2 + 0xc) != 0) {
      iVar5 = 0;
      do {
        uVar11 = uVar11 + 1;
        puVar4 = (undefined4 *)(iVar5 + *(int *)(iVar2 + 0x114));
        iVar5 = iVar5 + 0xc;
        puVar4[2] = 0;
        puVar4[1] = 0;
        *puVar4 = 0;
      } while (uVar11 < *(uint *)(iVar2 + 0xc));
    }
  }
  return;
}

