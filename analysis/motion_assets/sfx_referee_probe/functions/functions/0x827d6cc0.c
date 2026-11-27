// rea decompile_all
// name: FUN_827d6cc0
// address: 0x827d6cc0
// body: available
// range: 0x827d6cc0-0x827d6d93 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_827d6cc0(undefined8 param_1,undefined4 param_2,longlong param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 uVar6;
  int *piVar7;
  uint uVar8;
  
  iVar1 = FUN_82efc904();
  iVar2 = func_0x827da788(iVar1 + 4);
  if ((iVar2 == 0) || (piVar3 = (int *)func_0x827da7f0(iVar1 + 4,iVar2), piVar3 == (int *)0x0)) {
    return 0;
  }
  puVar4 = (undefined4 *)param_3;
  *puVar4 = param_2;
  uVar5 = 0;
  iVar2 = *(int *)(iVar2 + 4);
  puVar4[1] = iVar2;
  if (iVar2 != 0) {
    param_3 = param_3 + 4;
    do {
      uVar6 = 0;
      uVar8 = 0;
      piVar7 = (int *)(iVar1 + 0x48);
      do {
        if (*piVar7 == *piVar3) {
          uVar6 = *(undefined4 *)(uVar8 * 8 + iVar1 + 0x4c);
          break;
        }
        uVar8 = uVar8 + 1;
        piVar7 = piVar7 + 2;
      } while (uVar8 < 0xfa);
      uVar5 = uVar5 + 1;
      param_3 = param_3 + 4;
      *(undefined4 *)param_3 = uVar6;
      piVar3 = piVar3 + 1;
    } while (uVar5 < (uint)puVar4[1]);
  }
  return 1;
}

