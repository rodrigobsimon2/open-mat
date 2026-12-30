// rea decompile_all
// name: FUN_822c0b60
// address: 0x822c0b60
// body: available
// range: 0x822c0b60-0x822c0d43 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c0b60(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar6;
  int iVar7;
  ulonglong uVar5;
  uint uVar8;
  longlong lVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  undefined4 *puVar14;
  longlong lVar13;
  
  iVar6 = FUN_82efc8e4();
  if (((param_2 & 0xffffffff) != 0) && ((param_3 & 0xffffffff) != 0)) {
    lVar11 = 0;
    iVar7 = FUN_822bcb18();
    piVar3 = (int *)param_3;
    piVar3[0x617] = 1;
    lVar12 = 0;
    piVar3[0x618] = 0x7fffffff;
    piVar3[0x618] = *(int *)(iVar7 + 4);
    piVar3[0x40] = (uint)*(ushort *)**(undefined4 **)(iVar7 + 0x444);
    if (0 < *(int *)(iVar7 + 0xc)) {
      iVar7 = 0;
      lVar9 = 0;
      lVar10 = param_3 + 0x1868;
      do {
        FUN_822bccd0(iVar6,param_2,lVar12,lVar11);
        puVar14 = (undefined4 *)(iVar7 + *(int *)(iVar6 + 0x18));
        puVar4 = (undefined4 *)lVar10;
        if (puVar14[0x12] == 0) {
          uVar8 = func_0x822bb478(lVar9 + (ulonglong)*(uint *)(iVar6 + 0x444));
          uVar1 = puVar14[1];
          uVar2 = *puVar14;
          uVar8 = uVar8 & 0xffff;
          lVar13 = 0;
          puVar4[1] = uVar8;
          *puVar4 = uVar1;
          puVar4[-1] = uVar2;
          if (uVar8 != 0) {
            do {
              uVar5 = (**(code **)(*piVar3 + 0x10))(param_3);
              if ((uVar5 & 0xffffffff) == 0) break;
              FUN_822bff88(iVar6,param_2,uVar5,lVar12,lVar13);
              FUN_822bef40(iVar6,param_2,uVar5,lVar12,lVar13);
              FUN_822bf268(iVar6,param_2,uVar5,param_3,lVar12,lVar13);
              FUN_822bfa08(iVar6,param_2,uVar5);
              FUN_822bee30(iVar6,param_2,uVar5,lVar12,lVar13);
              lVar13 = lVar13 + 1;
              lVar11 = lVar11 + 1;
            } while ((int)lVar13 < (int)uVar8);
          }
        }
        else {
          uVar5 = (**(code **)(*piVar3 + 0x10))(param_3);
          if ((uVar5 & 0xffffffff) != 0) {
            FUN_822bed88(iVar6,uVar5,lVar12);
            lVar11 = lVar11 + 1;
            *(int *)(iVar6 + 0x4d8) = *(int *)(iVar6 + 0x4d8) + 1;
          }
          puVar4[-1] = 0x7fffffff;
          *puVar4 = 0x7fffffff;
          puVar4[1] = 1;
        }
        lVar12 = lVar12 + 1;
        lVar9 = lVar9 + 8;
        iVar7 = iVar7 + 0x88;
        lVar10 = lVar10 + 0x10;
      } while ((int)lVar12 < *(int *)(iVar6 + 0xc));
    }
  }
  return;
}

