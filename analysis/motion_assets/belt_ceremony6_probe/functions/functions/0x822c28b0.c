// rea decompile_all
// name: FUN_822c28b0
// address: 0x822c28b0
// body: available
// range: 0x822c28b0-0x822c2a0f inclusive
// range: 0x822c2a40-0x822c2a57 inclusive
// range: 0x822c2a88-0x822c2a9b inclusive
// range: 0x822c2ad0-0x822c2ae7 inclusive
// range: 0x822c2b18-0x822c2b2f inclusive
// range: 0x822c2b60-0x822c2b8b inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6d72d855cd4293c21836daa270cbe807907e5e873e81f890e5cc9e8156048c83
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony6_probe/seeds.tsv (sha256 7e7896bb7aeb9a98731b49ec2149e5ea2b3f4dbd9ebab2e1fe0bef52c58baaa3: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_822c28b0(void)

{
  float fVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  undefined4 *puVar9;
  int *piVar10;
  int iVar11;
  undefined8 uVar12;
  
  uVar12 = FUN_82efc8fc();
  iVar7 = (int)((ulonglong)uVar12 >> 0x20);
  piVar8 = (int *)uVar12;
  puVar9 = (undefined4 *)(iVar7 + 0x130);
  piVar10 = (int *)(iVar7 + 0x114);
  iVar7 = 2;
  do {
    iVar11 = *piVar8;
    if (iVar11 != 0) {
      if (*(int *)(*(int *)(iVar11 + 0x6ee4) + 0x334) == 3) {
        uVar2 = func_0x82b9c7e8(iVar11,*(int *)(iVar11 + 0x6ee4) + 0x330);
        iVar11 = func_0x82b97330(iVar11,uVar2);
      }
      else {
        uVar2 = func_0x82b994e8();
        iVar11 = func_0x82b99578(iVar11,uVar2);
      }
      if (iVar11 == 0) {
        piVar10[-2] = 0;
      }
      else if ((*(short *)(iVar11 + 2) == 8) || (*(short *)(iVar11 + 2) == 9)) {
        piVar10[-2] = 1;
      }
      else {
        piVar10[-2] = 0;
      }
      iVar11 = *(int *)(*piVar8 + 0xeec);
      if (iVar11 == 0) {
        *piVar10 = -1;
      }
      else {
        iVar3 = -1;
        if (iVar11 != -4) {
          iVar5 = 0;
          iVar6 = 0;
          piVar4 = (int *)(iVar11 + 0x110);
          iVar11 = 0xb;
          do {
            if (iVar5 < *piVar4) {
              iVar3 = iVar6;
              iVar5 = *piVar4;
            }
            iVar6 = iVar6 + 1;
            piVar4 = piVar4 + 1;
            iVar11 = iVar11 + -1;
          } while (iVar11 != 0);
        }
        *piVar10 = iVar3;
      }
      iVar11 = *piVar8;
      if (iVar11 != -0xef0) {
        piVar10[2] = *(int *)(iVar11 + 0xf1c);
        fVar1 = 100.0;
        if (0.0 < *(float *)(iVar11 + 0xf10)) {
          fVar1 = *(float *)(iVar11 + 0xf1c) / *(float *)(iVar11 + 0xf10);
        }
        piVar10[4] = (int)fVar1;
        if (0 < *(int *)(iVar11 + 0xf24)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
          halt_baddata();
        }
        puVar9[-1] = 0x42c80000;
        if (0 < *(int *)(iVar11 + 0xf28)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
          halt_baddata();
        }
        *puVar9 = 0x42c80000;
        if (0 < *(int *)(iVar11 + 0xf2c)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
          halt_baddata();
        }
        puVar9[1] = 0x42c80000;
        if (0 < *(int *)(iVar11 + 0xf38)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
          halt_baddata();
        }
        puVar9[2] = 0x42c80000;
        if (0 < *(int *)(iVar11 + 0xf3c)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
          halt_baddata();
        }
        puVar9[3] = 0x42c80000;
      }
    }
    iVar7 = iVar7 + -1;
    piVar10 = piVar10 + 1;
    piVar8 = piVar8 + 1;
    puVar9 = puVar9 + 5;
    if (iVar7 == 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  } while( true );
}

