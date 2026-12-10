// rea decompile_all
// name: FUN_822c2620
// address: 0x822c2620
// body: available
// range: 0x822c2620-0x822c2793 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6d72d855cd4293c21836daa270cbe807907e5e873e81f890e5cc9e8156048c83
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony6_probe/seeds.tsv (sha256 7e7896bb7aeb9a98731b49ec2149e5ea2b3f4dbd9ebab2e1fe0bef52c58baaa3: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_822c2620(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  int extraout_r4;
  bool bVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  int iVar11;
  
  FUN_82efc8ec();
  if (extraout_r4 != 0) {
    bVar2 = false;
    bVar3 = false;
    iVar8 = 0;
    iVar9 = 0;
    if (0 < param_3) {
      iVar7 = 0x18;
      piVar10 = (int *)(extraout_r4 + 0x58);
      do {
        bVar4 = false;
        if (piVar10[-0x15] < 0) {
          if (*piVar10 != 0) {
            bVar3 = true;
          }
          if (piVar10[-4] == 0) {
            bVar4 = true;
            iVar8 = iVar8 + 1;
          }
        }
        else if (*piVar10 == 0) {
          if (bVar2) {
            piVar10[-0x13] = 0;
          }
        }
        else {
          bVar2 = true;
          piVar10[1] = 1;
        }
        if (((bVar3) && (!bVar4)) ||
           (((piVar10[-0x16] == 500 || (piVar10[-0x16] == 0x9c4)) && (!bVar4)))) {
          piVar10[1] = 1;
          bVar3 = false;
        }
        iVar5 = 0;
        iVar11 = 4;
        do {
          iVar1 = (iVar7 + iVar5) * 4;
          iVar6 = *(int *)(iVar1 + extraout_r4);
          if (iVar6 < 0) {
            if (iVar9 < iVar6) goto LAB_822c2738;
          }
          else if (iVar9 < iVar6) {
LAB_822c2738:
            *(int *)(iVar1 + extraout_r4) = iVar6 - iVar8;
          }
          else {
            *(undefined4 *)(iVar1 + extraout_r4) = 0xffffffff;
          }
          iVar5 = iVar5 + 1;
          iVar11 = iVar11 + -1;
        } while (iVar11 != 0);
        if (((0 < iVar8) && (!bVar4)) && (-1 < iVar9 - iVar8)) {
          FUN_82efcac0((iVar9 - iVar8) * 0x88 + extraout_r4,piVar10 + -0x16,0x88);
        }
        iVar9 = iVar9 + 1;
        iVar7 = iVar7 + 0x22;
        piVar10 = piVar10 + 0x22;
      } while (iVar9 < param_3);
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

