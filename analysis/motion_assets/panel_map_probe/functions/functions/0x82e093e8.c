// rea decompile_all
// name: FUN_82e093e8
// address: 0x82e093e8
// body: available
// range: 0x82e093e8-0x82e09513 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a85ffcf264fe39e6c10b908c5d906c327a23117b8ae8fbf2e025072c84f20854
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/panel_map_probe/seeds.tsv (sha256 e1d06a9490c1a17c48f5bac2b49e2d658a8e03d536ece74ae5fdaf36512ad3aa: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e093e8(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  longlong lVar10;
  
  iVar5 = FUN_82efc90c();
  if (iRam8344ac98 != 0) {
    piVar9 = (int *)(iVar5 + 0x74);
    piVar6 = (int *)(iRam8344ac98 + 0x42b8);
    piVar7 = (int *)(iRam8344ac98 + 0x750);
    piVar8 = (int *)(iRam8344ac98 + 0x4470);
    lVar10 = 2;
    do {
      iVar5 = *piVar9;
      iVar1 = piVar9[2];
      iVar2 = piVar9[4];
      iVar3 = piVar9[6];
      *piVar9 = piVar8[-1];
      piVar9[2] = *piVar8;
      piVar9[4] = piVar8[1];
      piVar9[6] = *piVar7;
      iVar4 = piVar9[8];
      piVar9[8] = *piVar6;
      if ((iVar5 == -1) || (iVar5 == *piVar9)) {
        piVar9[1] = 0;
      }
      else {
        piVar9[1] = 1;
      }
      if ((iVar1 == -1) || (iVar1 == piVar9[2])) {
        piVar9[3] = 0;
      }
      else {
        piVar9[3] = 1;
      }
      if ((iVar2 == -1) || (iVar2 == piVar9[4])) {
        piVar9[5] = 0;
      }
      else {
        piVar9[5] = 1;
      }
      if ((iVar3 == -1) || (iVar3 == piVar9[6])) {
        piVar9[7] = 0;
      }
      else {
        piVar9[7] = 1;
      }
      if ((iVar4 == -1) || (iVar4 == piVar9[8])) {
        piVar9[9] = 0;
      }
      else {
        piVar9[9] = 1;
      }
      piVar8 = piVar8 + 0x24;
      piVar7 = piVar7 + 5;
      piVar6 = piVar6 + 0xd;
      piVar9 = piVar9 + 10;
      lVar10 = lVar10 + -1;
    } while (lVar10 != 0);
  }
  return;
}

