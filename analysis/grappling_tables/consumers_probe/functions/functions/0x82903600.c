// rea decompile_all
// name: FUN_82903600
// address: 0x82903600
// body: available
// range: 0x82903600-0x829036d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82903600(undefined8 param_1,longlong param_2,longlong param_3,longlong param_4,
                 longlong param_5)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  ulonglong uVar8;
  int iVar9;
  longlong lVar10;
  longlong lVar11;
  undefined1 auStack_70 [112];
  
  FUN_82efc8ec();
  uVar8 = param_2 - 1;
  lVar6 = 0;
  iVar9 = (int)uVar8;
  if (0 < iVar9) {
    if (iVar9 < 1) goto LAB_829036c4;
    do {
      lVar5 = (uVar8 & 0x3fffffff) * 4;
      lVar10 = lVar5 + param_5;
      lVar11 = uVar8 + (uVar8 & 0x3fffffff) * 4 + param_4;
      iVar4 = (int)param_5 - (int)param_3;
      lVar7 = uVar8 - lVar6;
      lVar5 = lVar5 + param_3;
      do {
        piVar3 = (int *)(lVar5 + -4);
        iVar1 = *piVar3;
        if (piVar3[1] < iVar1) {
          *piVar3 = piVar3[1];
          *(int *)lVar5 = iVar1;
          func_0x8279fe68(auStack_70,5,lVar11 + -5);
          func_0x8279fe68(lVar11 + -5,5,lVar11);
          func_0x8279fe68(lVar11,5,auStack_70);
          uVar2 = *(undefined4 *)lVar10;
          *(undefined4 *)lVar10 = *(undefined4 *)(iVar4 + (int)piVar3);
          *(undefined4 *)(iVar4 + (int)piVar3) = uVar2;
        }
        lVar7 = lVar7 + -1;
        lVar11 = lVar11 + -5;
        lVar10 = lVar10 + -4;
        lVar5 = lVar5 + -4;
      } while (lVar7 != 0);
LAB_829036c4:
      lVar6 = lVar6 + 1;
    } while ((int)lVar6 < iVar9);
  }
  return;
}

