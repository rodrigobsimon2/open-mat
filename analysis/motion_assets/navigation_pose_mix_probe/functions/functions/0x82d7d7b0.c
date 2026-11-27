// rea decompile_all
// name: FUN_82d7d7b0
// address: 0x82d7d7b0
// body: available
// range: 0x82d7d7b0-0x82d7d8d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 232e1261e6283b4507afb924d72ce0628293b257ea37a7ad58578f3f1f3fef5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_pose_mix_probe/seeds.tsv (sha256 e0b84cfdbfcbc15831360c6986e0703fbdf7ada3a1a1cc00cb1c618ca9a7301c: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_82d7d7b0(undefined8 param_1,longlong param_2)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  int *piVar6;
  longlong lVar7;
  int *piVar8;
  double dVar9;
  double dVar10;
  
  iVar4 = FUN_82efc8f4();
  iVar3 = (int)((param_2 + 0x2e6U & 0xffffffff) << 2);
  bVar5 = *(int *)(*(int *)(iVar4 + 0x6ee4) + iVar3) == 1;
  lVar7 = 0;
  piVar6 = (int *)(iVar4 + 0x6eec);
  piVar8 = (int *)(iVar4 + 0x56b4);
  dVar10 = 0.0;
  do {
    if (piVar8[1] == 1) {
      if ((DAT_8335645c & 1) == 0) {
        DAT_83356458 = -1;
        DAT_8335645c = DAT_8335645c | 1;
      }
      if (*piVar8 == DAT_83356458) goto LAB_82d7d840;
LAB_82d7d86c:
      bVar2 = true;
    }
    else {
LAB_82d7d840:
      if (((piVar8[1] == 2) && (*piVar8 != -1)) || ((piVar8[1] == 3 && (*piVar8 != 0))))
      goto LAB_82d7d86c;
      bVar2 = false;
    }
    if (((bVar2) && (dVar9 = (double)FUN_82b98d58(iVar4,lVar7), dVar10 < dVar9)) &&
       (iVar1 = *(int *)(*piVar6 + iVar3), iVar1 != 0)) {
      bVar5 = iVar1 == 1;
    }
    lVar7 = lVar7 + 1;
    piVar6 = piVar6 + 1;
    piVar8 = piVar8 + 0x14;
    if (0xf < (int)lVar7) {
      return bVar5;
    }
  } while( true );
}

