// rea decompile_all
// name: entry
// address: 0x8223d2b8
// body: available
// range: 0x8223d2b8-0x8223d423 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cb09a7b6ca18cab77f522e465fb84b8fff331e64d64777d91c399f0ab4b2901d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_player_transform_probe/seeds.tsv (sha256 e1e569c5f61999cd45e2776c351f24417eb5fa2e00834272af8ecd92f1817e27: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(double param_1,double param_2,int param_3,int param_4,undefined8 param_5,
          undefined8 param_6,int param_7,int param_8)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  longlong lVar8;
  double dVar9;
  
  *(float *)(param_3 + 0x1d0) = (float)param_1;
  *(float *)(param_3 + 0x1cc) = (float)param_2;
  if (param_7 != -1) {
    *(int *)(param_3 + 0x118) = param_7;
  }
  if (param_8 != 0) {
    puVar7 = (undefined8 *)(param_3 + 0x128);
    puVar6 = (undefined8 *)(param_8 + -8);
    lVar8 = 6;
    do {
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
      *puVar7 = *puVar6;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
  }
  dVar9 = (double)func_0x8223a920(param_3);
  *(float *)(param_3 + 0x1c0) = (float)dVar9;
  if (*(int *)(param_3 + 0x214) == 0) {
    iVar2 = 0;
    if (0 < *(int *)(param_3 + 0x78)) {
      iVar3 = 0;
      iVar4 = 0;
      do {
        if (*(char *)(*(int *)(param_3 + 0x54) + iVar2) == '\0') {
          puVar7 = (undefined8 *)(*(int *)(param_4 + 0x50) + iVar4);
          puVar6 = (undefined8 *)(*(int *)(param_3 + 0x100) + iVar3);
          *puVar6 = *puVar7;
          puVar6[1] = puVar7[1];
        }
        iVar2 = iVar2 + 1;
        iVar4 = iVar4 + 0x50;
        iVar3 = iVar3 + 0x10;
      } while (iVar2 < *(int *)(param_3 + 0x78));
    }
  }
  if (*(int *)(param_3 + 0x1e4) != 0) {
    iVar2 = 0;
    if (0 < *(int *)(param_3 + 0x78)) {
      iVar3 = 0;
      iVar4 = 0;
      do {
        if (*(char *)(*(int *)(param_3 + 0x54) + iVar2) == '\0') {
          iVar1 = *(int *)(param_3 + 0x104);
          iVar5 = *(int *)(param_4 + 0x50) + iVar4;
          *(undefined8 *)(iVar1 + iVar3) = *(undefined8 *)(iVar5 + 0x10);
          *(undefined8 *)(iVar1 + iVar3 + 8) = *(undefined8 *)(iVar5 + 0x18);
        }
        iVar2 = iVar2 + 1;
        iVar4 = iVar4 + 0x50;
        iVar3 = iVar3 + 0x10;
      } while (iVar2 < *(int *)(param_3 + 0x78));
    }
  }
  *(undefined8 *)(param_3 + 0x200) = *(undefined8 *)(param_4 + 0xb0);
  *(undefined8 *)(param_3 + 0x208) = *(undefined8 *)(param_4 + 0xb8);
  return;
}

