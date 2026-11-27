// rea decompile_all
// name: FUN_82b98628
// address: 0x82b98628
// body: available
// range: 0x82b98628-0x82b98747 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82b98628(void)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  int **ppiVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  int *piStack_50;
  int iStack_4c;
  
  piVar2 = (int *)FUN_82efc900();
  dVar7 = (double)fRam8333a8ac;
  iVar3 = (**(code **)(*piVar2 + 0xbc))();
  if ((-1 < iVar3) && (iVar3 < 10)) {
    iStack_4c = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08);
    if (iStack_4c != 0) {
      piStack_50 = piVar2;
      bVar1 = false;
      ppiVar5 = &piStack_50;
      lVar4 = 2;
      dVar8 = 0.0;
      do {
        piVar2 = *ppiVar5;
        iVar3 = func_0x82b6dfa8((int)piVar2 + 0x563e);
        if (iVar3 != 0) {
          if ((piVar2 == (int *)0xffffa9c2) || (*(short *)((int)piVar2 + 0x5642) != 0x23)) {
            if ((piVar2[0x1bb3] != 0) && (*(int *)(piVar2[0x1bb3] + 0x150) != 0)) {
              piVar2 = (int *)piVar2[0x1bb9];
              dVar6 = (double)(**(code **)(*piVar2 + 0x30))(piVar2,0xf4);
              if ((dVar8 <= dVar6) && ((double)(float)piVar2[0xc] < dVar6)) goto LAB_82b98718;
            }
          }
          else {
LAB_82b98718:
            bVar1 = true;
          }
        }
        lVar4 = lVar4 + -1;
        ppiVar5 = ppiVar5 + 1;
      } while (lVar4 != 0);
      if (bVar1) {
        dVar7 = (double)fRam8333a8b0;
      }
    }
  }
  return dVar7;
}

