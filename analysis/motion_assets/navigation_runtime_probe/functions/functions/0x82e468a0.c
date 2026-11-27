// rea decompile_all
// name: FUN_82e468a0
// address: 0x82e468a0
// body: available
// range: 0x82e468a0-0x82e46abf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 3d2a0d7233e677dc49d9cf982aa48c59eaeeabaace37fbebddfada22e50a90af
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_runtime_probe/seeds.tsv (sha256 564a442fc0a35df905c68bcee2c9b85110b43ca8b2c23f5d263658d80300ba49: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e468a0(void)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  int *piVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  longlong lVar10;
  int iVar12;
  ulonglong uVar11;
  longlong lVar13;
  undefined1 local_d0 [32];
  undefined1 auStack_b0 [176];
  
  iVar3 = FUN_82efc8f0();
  iVar1 = *(int *)(*(int *)(iVar3 + 4) + 0x426c);
  iVar8 = iVar1 + 0x304;
  if ((iVar8 != 0) && (*(int *)(iVar1 + 0x308) == 0)) {
    iVar9 = *(int *)(*(int *)(iVar3 + 4) + 0x6ee4);
    bVar2 = false;
    if (*(int *)(iVar9 + 0x334) == 2) {
      iVar9 = *(int *)(iVar9 + 0x330);
    }
    else {
      iVar9 = -1;
    }
    lVar10 = 0;
    do {
      iVar12 = (int)lVar10;
      if (((iVar12 != 0) && (iVar12 != 1)) && (iVar12 != 7)) {
        piVar4 = (int *)FUN_82e3c7c0(auStack_b0,0,lVar10);
        if (piVar4[1] == 2) {
          iVar12 = *piVar4;
        }
        else {
          iVar12 = -1;
        }
        if (iVar9 == iVar12) {
          bVar2 = true;
        }
      }
      lVar10 = lVar10 + 1;
    } while ((int)lVar10 < 8);
    lVar10 = 1;
    puVar5 = local_d0 + 8;
    do {
      func_0x82ef1160(puVar5 + -8);
      *puVar5 = 0;
      puVar6 = puVar5 + -9;
      puVar5[1] = 0;
      puVar7 = &UNK_8213b0c7;
      *(undefined2 *)(puVar5 + 2) = 0;
      lVar13 = 6;
      do {
        puVar7 = puVar7 + 1;
        puVar6 = puVar6 + 1;
        *puVar6 = *puVar7;
        lVar13 = lVar13 + -1;
      } while (lVar13 != 0);
      *puVar5 = 1;
      lVar10 = lVar10 + -1;
      puVar5[1] = 0;
      *(undefined2 *)(puVar5 + 2) = 0;
      puVar5 = puVar5 + 0xc;
    } while (-1 < lVar10);
    if (bVar2) {
      local_d0[0] = 0x30;
      local_d0[1] = 0x30;
      local_d0[2] = 0x30;
      local_d0[3] = 0x30;
      local_d0[4] = 0x30;
      local_d0[5] = 0x30;
      local_d0[8] = 0x1e;
      local_d0[9] = 0;
    }
    iVar9 = (uint)bVar2 * 0xc;
    local_d0[iVar9] = 0x30;
    local_d0[iVar9 + 1] = 0x30;
    local_d0[iVar9 + 3] = 0x30;
    local_d0[iVar9 + 4] = 0x30;
    local_d0[iVar9 + 2] = 0x4c;
    local_d0[iVar9 + 5] = 0x30;
    local_d0[iVar9 + 8] = 0x78;
    local_d0[iVar9 + 9] = 0;
    func_0x82c8ffe0(iVar8);
    puVar5 = local_d0;
    if (bVar2) {
      func_0x82c900e8(iVar8,puVar5);
      puVar5 = local_d0 + 0xc;
    }
    func_0x82c900e8(iVar8,puVar5);
    *(undefined4 *)(iVar1 + 0x310) = 1;
    func_0x82c90048(iVar8,1,1);
    uVar11 = (ulonglong)*(uint *)(iVar3 + 4);
    func_0x82c1cbc0(uVar11 + 0x5220);
    func_0x82c1cbc0(uVar11 + 0x524c);
    func_0x82c1cbc0(uVar11 + 0x5278);
    (**(code **)(**(int **)(*(int *)(iVar3 + 4) + 0x426c) + 0xc))();
    func_0x82baa568(*(undefined4 *)(iVar3 + 4),10,0);
  }
  return;
}

