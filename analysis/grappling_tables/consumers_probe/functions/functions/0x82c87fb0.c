// rea decompile_all
// name: FUN_82c87fb0
// address: 0x82c87fb0
// body: available
// range: 0x82c87fb0-0x82c881c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c87fb0(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar7;
  undefined8 uVar5;
  int iVar8;
  undefined8 uVar6;
  longlong lVar9;
  undefined4 *puVar11;
  longlong lVar10;
  undefined4 *puVar12;
  uint *puVar13;
  undefined1 auStack_70 [16];
  undefined4 auStack_60 [24];
  
  iVar7 = FUN_82efc8f8();
  uVar5 = func_0x8279c6c8();
  func_0x8279d358(param_3);
  FUN_82efcac0(auStack_70,param_2,0x20);
  param_2 = param_2 + 0x20;
  puVar11 = auStack_60;
  puVar12 = (undefined4 *)(iVar7 + 0x38);
  lVar9 = 2;
  do {
    if (puVar12[-5] != 0) {
      func_0x8279dfd0(puVar12[-5],2);
    }
    uVar1 = puVar11[-3];
    lVar9 = lVar9 + -1;
    uVar2 = puVar11[-1];
    puVar11 = puVar11 + 1;
    uVar4 = *puVar11;
    puVar12[-5] = 0;
    puVar12[-7] = uVar1;
    puVar12[-3] = uVar2;
    puVar12 = puVar12 + 1;
    *puVar12 = uVar4;
  } while (lVar9 != 0);
  puVar13 = (uint *)(iVar7 + 0x1c);
  lVar9 = 2;
  do {
    uVar3 = *puVar13;
    if (uVar3 != 0) {
      lVar10 = ((ulonglong)uVar3 & 0xfffffff) << 4;
      if (0xfffffff < uVar3) {
        lVar10 = -1;
      }
      iVar8 = func_0x8279d3b0();
      if (iVar8 == 0) {
        uVar6 = func_0x8279dd90((lVar10 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        uVar6 = func_0x8279cf88(lVar10);
      }
      puVar13[2] = (uint)uVar6;
      FUN_82efcac0(uVar6,param_2,*puVar13 << 4);
      param_2 = ((ulonglong)*puVar13 & 0xfffffff) * 0x10 + param_2;
    }
    lVar9 = lVar9 + -1;
    puVar13 = puVar13 + 1;
  } while (lVar9 != 0);
  puVar13 = (uint *)(iVar7 + 0x2c);
  lVar9 = 2;
  do {
    uVar3 = *puVar13;
    if (uVar3 != 0) {
      lVar10 = ((ulonglong)uVar3 & 0x1fffffff) << 3;
      if (0x1fffffff < uVar3) {
        lVar10 = -1;
      }
      iVar8 = func_0x8279d3b0();
      if (iVar8 == 0) {
        uVar6 = func_0x8279dd90((lVar10 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        uVar6 = func_0x8279cf88(lVar10);
      }
      puVar13[2] = (uint)uVar6;
      FUN_82efcac0(uVar6,param_2,*puVar13 << 3);
      param_2 = ((ulonglong)*puVar13 & 0x1fffffff) * 8 + param_2;
    }
    lVar9 = lVar9 + -1;
    puVar13 = puVar13 + 1;
  } while (lVar9 != 0);
  puVar13 = (uint *)(iVar7 + 0x3c);
  lVar9 = 2;
  do {
    uVar3 = *puVar13;
    if (uVar3 != 0) {
      lVar10 = ((ulonglong)uVar3 & 0x3fffffff) << 2;
      if (0x3fffffff < uVar3) {
        lVar10 = -1;
      }
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        uVar6 = func_0x8279dd90((lVar10 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        uVar6 = func_0x8279cf88(lVar10);
      }
      puVar13[2] = (uint)uVar6;
      FUN_82efcac0(uVar6,param_2,*puVar13 << 2);
      param_2 = ((ulonglong)*puVar13 & 0x3fffffff) * 4 + param_2;
    }
    lVar9 = lVar9 + -1;
    puVar13 = puVar13 + 1;
  } while (lVar9 != 0);
  func_0x8279d358(uVar5);
  return;
}

