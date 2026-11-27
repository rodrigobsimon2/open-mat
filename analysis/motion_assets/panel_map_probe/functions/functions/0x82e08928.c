// rea decompile_all
// name: entry
// address: 0x82e08928
// body: available
// range: 0x82e08928-0x82e089f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a85ffcf264fe39e6c10b908c5d906c327a23117b8ae8fbf2e025072c84f20854
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/panel_map_probe/seeds.tsv (sha256 e1d06a9490c1a17c48f5bac2b49e2d658a8e03d536ece74ae5fdaf36512ad3aa: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong entry(int param_1,short param_2,int param_3)

{
  bool bVar1;
  short sVar2;
  int iVar3;
  longlong lVar4;
  int *piVar5;
  
  if ((param_1 != 0) &&
     ((sVar2 = *(short *)(param_1 + 2), sVar2 == 5 ||
      ((((sVar2 != 6 && (sVar2 != 7)) && (sVar2 != 8)) &&
       (((sVar2 != 9 && (sVar2 != 5)) && ((sVar2 != 0xe && (sVar2 != 0xf)))))))))) {
    return 0x40;
  }
  lVar4 = 0;
  piVar5 = (int *)&DAT_821561c8;
  do {
    if (param_2 == *(short *)(piVar5 + -2)) {
      iVar3 = *piVar5;
      if (iVar3 == -1) {
        return lVar4;
      }
      if (iVar3 == 0) {
        bVar1 = param_3 == 0;
      }
      else {
        if (iVar3 != 1) goto LAB_82e089d0;
        bVar1 = param_3 == 1;
      }
      if (bVar1) {
        return lVar4;
      }
    }
LAB_82e089d0:
    piVar5 = piVar5 + 4;
    lVar4 = lVar4 + 1;
    if (-0x7dea9a29 < (int)piVar5) {
      return -1;
    }
  } while( true );
}

