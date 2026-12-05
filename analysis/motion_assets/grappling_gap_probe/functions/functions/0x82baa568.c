// rea decompile_all
// name: FUN_82baa568
// address: 0x82baa568
// body: available
// range: 0x82baa568-0x82baa7ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82baa568(undefined8 param_1,ulonglong param_2,int param_3)

{
  int iVar1;
  int iVar2;
  char cVar4;
  int iVar3;
  int iVar5;
  float *pfVar6;
  undefined4 *puVar7;
  longlong lVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  undefined1 auStack_c8 [24];
  float local_b0;
  float local_ac [3];
  undefined1 auStack_a0 [160];
  
  iVar2 = FUN_82efc8fc();
  dVar11 = 0.0;
  *(undefined4 *)((int)((param_2 + 0x176d & 0xffffffff) << 2) + iVar2) = 1;
  iVar5 = (int)param_2;
  if (iVar5 == 9) {
    cVar4 = func_0x82904660(iVar2 + 0x6084);
    if (cVar4 != '\0') {
      func_0x82baa4c8(0x3fd99999a0000000,iVar2,iVar2 + 0x6084);
      *(undefined4 *)(iVar2 + 0x6088) = 0;
      *(undefined4 *)(iVar2 + 0x6090) = 0xffffffff;
    }
  }
  else if (iVar5 == 10) {
    FUN_82efcac0(auStack_c8,iVar2 + 0x606c,0x18);
    cVar4 = func_0x82b7be60((ulonglong)*(uint *)(iVar2 + 0x6ee4) + 0x330,
                            *(undefined8 *)(iVar2 + 0x6034),*(undefined8 *)(iVar2 + 0x603c),
                            *(undefined8 *)(iVar2 + 0x6044),*(undefined8 *)(iVar2 + 0x604c),
                            *(undefined8 *)(iVar2 + 0x6054),*(undefined8 *)(iVar2 + 0x605c),
                            *(undefined8 *)(iVar2 + 0x6064));
    if (cVar4 != '\0') {
      *(undefined4 *)(iVar2 + 0x6038) = 0;
      *(undefined4 *)(iVar2 + 0x6040) = 0xffffffff;
    }
    if (*(int *)(iVar2 + 0x7230) != 0) {
      func_0x82d51730();
    }
    iVar1 = *(int *)(iVar2 + 0x6f14);
    FUN_82efcac0(auStack_a0,iVar1 + 0x330,0x50);
    entry(iVar2,auStack_a0);
    iVar3 = func_0x82b6dfa8();
    if ((iVar3 != 0) && (dVar9 = (double)*(float *)(iVar1 + 0xbb0), dVar11 <= dVar9)) {
      dVar10 = dVar11;
      if (dVar9 != dVar11) {
        dVar10 = (double)(float)(1.0 / dVar9);
      }
      local_ac[0] = (float)dVar10;
      local_b0 = (float)dVar11;
      pfVar6 = &local_b0;
      if (dVar11 <= dVar10) {
        pfVar6 = local_ac;
      }
      *(float *)(iVar2 + 0x5cdc) = *pfVar6;
    }
  }
  iVar1 = (int)((param_2 + 0x1bbb & 0x3fffffff) << 2);
  *(undefined4 *)(*(int *)(iVar1 + iVar2) + 0x550) = 0;
  *(undefined4 *)(*(int *)(iVar1 + iVar2) + 0xb64) = 3;
  if (iVar5 == 10) {
    cVar4 = func_0x82904660(iVar2 + 0x59d4);
    if (cVar4 != '\0') {
      entry(iVar2,iVar2 + 0x59d4);
      iVar3 = func_0x82b6dfa8();
      if (iVar3 != 0) {
        func_0x82c259b0(*(undefined4 *)(iVar2 + 0x6f14));
      }
    }
  }
  iVar3 = *(int *)(iVar2 + 0x6ecc);
  if ((*(int *)(iVar3 + 0x150) == 1) && (*(int *)(iVar3 + 8) == iVar5)) {
    func_0x82c00b38(iVar3,0);
  }
  puVar7 = (undefined4 *)(*(int *)(iVar1 + iVar2) + 0x598);
  lVar8 = 0x57;
  do {
    puVar7 = puVar7 + 1;
    *puVar7 = 0;
    lVar8 = lVar8 + -1;
  } while (lVar8 != 0);
  iVar5 = *(int *)(iVar1 + iVar2);
  *(undefined4 *)(iVar5 + 0x16d0) = 0xffffffff;
  *(undefined4 *)(iVar5 + 0x16d4) = 0xffffffff;
  if (param_3 != 0) {
    func_0x82b9d1e0(dVar11,iVar2,param_2);
    iVar2 = (int)((param_2 + (param_2 & 0x3fffffff) * 4 & 0xffffffff) << 4) + iVar2;
    *(undefined4 *)(iVar2 + 0x56b8) = 0;
    *(undefined4 *)(iVar2 + 0x56c0) = 0xffffffff;
  }
  return;
}

