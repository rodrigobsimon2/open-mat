// rea decompile_all
// name: FUN_82be7810
// address: 0x82be7810
// body: available
// range: 0x82be7810-0x82be7937 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 994a85c3fa77164c093267486bb7af61bb52cbfa66f84fcc97b6afa21728e0e1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure9_probe/seeds.tsv (sha256 d88fe49ddf4f7f0b98870f82aa8d96e80b86abbe1745e22b450116158502c622: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be7810(undefined8 param_1,int param_2)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  int iVar9;
  char *pcVar10;
  
  iVar4 = FUN_82efc900();
  iVar5 = 0x114;
  do {
    iVar6 = 0;
    *(undefined4 *)(*(int *)(iVar4 + 0x60) + iVar5) = 0xffffffff;
    iVar3 = *(int *)(*(int *)(iVar4 + 0x60) + 0xc);
    if (0 < *(int *)(*(int *)(iVar3 + 0x2c) + 0x1c)) {
      iVar7 = 0;
      do {
        iVar9 = *(int *)(*(int *)(iVar3 + 0x20) + iVar7);
        if (iVar9 < 0) {
          iVar9 = 0;
        }
        else {
          iVar9 = *(int *)(iVar9 * 4 + *(int *)(iVar3 + 8));
        }
        pcVar10 = (char *)(*(uint *)(iVar9 + 0x78) & 0xfffffffe);
        pcVar8 = *(char **)(iVar5 + -0x7cccc1fc);
        do {
          cVar1 = *pcVar10;
          cVar2 = *pcVar8;
          if (cVar1 == '\0') break;
          pcVar10 = pcVar10 + 1;
          pcVar8 = pcVar8 + 1;
        } while (cVar1 == cVar2);
        if (cVar1 == cVar2) {
          *(int *)(iVar5 + *(int *)(iVar4 + 0x60)) = iVar6;
          break;
        }
        iVar6 = iVar6 + 1;
        iVar7 = iVar7 + 4;
      } while (iVar6 < *(int *)(*(int *)(*(int *)(*(int *)(iVar4 + 0x60) + 0xc) + 0x2c) + 0x1c));
    }
    iVar5 = iVar5 + 4;
    if (0x17f < iVar5) {
      if (param_2 != 0) {
        func_0x8324bda4(iVar4 + 8);
        *(undefined4 *)(iVar4 + 0x24) = 1;
      }
      *(undefined4 *)(iVar4 + 0x2c) = 0;
      *(undefined4 *)(iVar4 + 0x3c) = 6;
      if (param_2 != 0) {
        *(undefined4 *)(iVar4 + 0x24) = 0;
        func_0x8324bdb4(iVar4 + 8);
      }
      return;
    }
  } while( true );
}

