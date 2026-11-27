// rea decompile_all
// name: FUN_829b16e8
// address: 0x829b16e8
// body: available
// range: 0x829b16e8-0x829b187f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_829b16e8(undefined8 param_1,int *param_2,int *param_3)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  longlong lVar8;
  undefined8 uVar9;
  int iVar10;
  int iVar11;
  uint *puVar12;
  
  piVar2 = (int *)FUN_82efc8ec();
  uVar1 = piVar2[0x7b];
  if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) || ((int)uVar1 < 0))
     || (*(int *)(DAT_8357498c + 4) <= (int)uVar1)) {
    lVar8 = 0;
  }
  else {
    lVar8 = ((ulonglong)uVar1 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
  }
  *param_2 = -1;
  uVar9 = 0;
  *param_3 = -1;
  iVar10 = 0;
  iVar3 = (**(code **)(*piVar2 + 0xc0))(piVar2);
  if (0 < iVar3) {
    iVar3 = 0;
    do {
      iVar6 = piVar2[0x7a];
      iVar4 = func_0x829b0f30(piVar2,iVar6);
      iVar5 = (**(code **)(*piVar2 + 0xe8))(piVar2);
      iVar11 = 0;
      iVar6 = piVar2[(iVar5 * 2 + iVar6 + 0x33) * 2 + iVar4] + iVar3;
      if (0 < *(int *)(iVar6 + 4)) {
        puVar12 = (uint *)(iVar6 + 8);
        do {
          uVar1 = *puVar12;
          if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
             (((int)uVar1 < 0 || (*(int *)(DAT_8357498c + 4) <= (int)uVar1)))) {
            lVar7 = 0;
          }
          else {
            lVar7 = ((ulonglong)uVar1 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
          }
          iVar4 = FUN_82906a20(lVar8,lVar7);
          if (iVar4 != 0) {
            *param_2 = iVar10;
            uVar9 = 1;
            *param_3 = iVar11;
            break;
          }
          iVar11 = iVar11 + 1;
          puVar12 = puVar12 + 1;
        } while (iVar11 < *(int *)(iVar6 + 4));
      }
      iVar10 = iVar10 + 1;
      iVar3 = iVar3 + 0x2208;
      iVar6 = (**(code **)(*piVar2 + 0xc0))(piVar2);
    } while (iVar10 < iVar6);
  }
  return uVar9;
}

