// rea decompile_all
// name: FUN_82b70b00
// address: 0x82b70b00
// body: available
// range: 0x82b70b00-0x82b70f4f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b70b00(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *piVar6;
  int iVar7;
  
  piVar2 = (int *)(param_1 + 0x36e88);
  if (0 < *piVar2) {
    iVar3 = 0;
    piVar6 = (int *)(param_1 + 0x36e8c);
    iVar7 = 0;
    puVar5 = (undefined4 *)(param_1 + 0x12fc0);
    piVar4 = (int *)(param_1 + 0x1670);
    do {
      iVar1 = *(int *)(iVar7 + *piVar6 + 4);
      if (iVar1 != -1) {
        puVar5[9] = iVar1;
        *puVar5 = *(undefined4 *)(iVar7 + *piVar6 + 8);
        puVar5[1] = *(undefined4 *)(iVar7 + *piVar6 + 0xc);
        puVar5[2] = *(undefined4 *)(iVar7 + *piVar6 + 0x10);
        puVar5[4] = *(undefined4 *)(iVar7 + *piVar6 + 0x14);
        puVar5[5] = *(undefined4 *)(iVar7 + *piVar6 + 0x18);
        puVar5[6] = *(undefined4 *)(iVar7 + *piVar6 + 0x1c);
        iVar1 = piVar4[-1];
        *(undefined4 *)(iVar1 + 0x30) = *(undefined4 *)(iVar7 + *piVar6 + 8);
        *(undefined4 *)(iVar1 + 0x34) = *(undefined4 *)(iVar7 + *piVar6 + 0xc);
        *(undefined4 *)(iVar1 + 0x38) = *(undefined4 *)(iVar7 + *piVar6 + 0x10);
        *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar7 + *piVar6 + 0x14);
        *(float *)(iVar1 + 0x44) = -*(float *)(iVar7 + *piVar6 + 0x18);
        *(float *)(iVar1 + 0x48) = *(float *)(iVar7 + *piVar6 + 0x1c) + 3.1415927;
        *(short *)(iVar1 + 0x94) = (short)*(undefined4 *)(iVar7 + *piVar6 + 4);
        *(short *)(iVar1 + 0x96) = (short)*(undefined4 *)(iVar7 + *piVar6);
        iVar1 = *piVar4;
        *(undefined4 *)(iVar1 + 0x30) = *(undefined4 *)(iVar7 + *piVar6 + 8);
        *(undefined4 *)(iVar1 + 0x34) = *(undefined4 *)(iVar7 + *piVar6 + 0xc);
        *(undefined4 *)(iVar1 + 0x38) = *(undefined4 *)(iVar7 + *piVar6 + 0x10);
        *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar7 + *piVar6 + 0x14);
        *(float *)(iVar1 + 0x44) = -*(float *)(iVar7 + *piVar6 + 0x18);
        *(float *)(iVar1 + 0x48) = *(float *)(iVar7 + *piVar6 + 0x1c) + 3.1415927;
        *(short *)(iVar1 + 0x94) = (short)*(undefined4 *)(iVar7 + *piVar6 + 4);
        *(short *)(iVar1 + 0x96) = (short)*(undefined4 *)(iVar7 + *piVar6);
      }
      iVar3 = iVar3 + 1;
      puVar5 = puVar5 + 0x14;
      piVar4 = piVar4 + 0xc;
      iVar7 = iVar7 + 0x20;
    } while (iVar3 < *piVar2);
    *piVar2 = 0;
    *(undefined4 *)(param_1 + 0x43924) = *(undefined4 *)(param_1 + 0x36e80);
    *(undefined4 *)(param_1 + 0x43928) = *(undefined4 *)(param_1 + 0x36e84);
  }
  piVar2 = (int *)(param_1 + 0x36e98);
  if (0 < *piVar2) {
    iVar3 = 0;
    piVar6 = (int *)(param_1 + 0x36e9c);
    iVar7 = 0;
    puVar5 = (undefined4 *)(param_1 + 0x33be0);
    piVar4 = (int *)(param_1 + 0x31bf4);
    do {
      iVar1 = *(int *)(iVar7 + *piVar6 + 4);
      if (iVar1 != -1) {
        puVar5[9] = iVar1;
        *puVar5 = *(undefined4 *)(iVar7 + *piVar6 + 8);
        puVar5[1] = *(undefined4 *)(iVar7 + *piVar6 + 0xc);
        puVar5[2] = *(undefined4 *)(iVar7 + *piVar6 + 0x10);
        puVar5[4] = *(undefined4 *)(iVar7 + *piVar6 + 0x14);
        puVar5[5] = *(undefined4 *)(iVar7 + *piVar6 + 0x18);
        puVar5[6] = *(undefined4 *)(iVar7 + *piVar6 + 0x1c);
        iVar1 = piVar4[-1];
        *(undefined4 *)(iVar1 + 0x30) = *(undefined4 *)(iVar7 + *piVar6 + 8);
        *(undefined4 *)(iVar1 + 0x34) = *(undefined4 *)(iVar7 + *piVar6 + 0xc);
        *(undefined4 *)(iVar1 + 0x38) = *(undefined4 *)(iVar7 + *piVar6 + 0x10);
        *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar7 + *piVar6 + 0x14);
        *(float *)(iVar1 + 0x44) = -*(float *)(iVar7 + *piVar6 + 0x18);
        *(float *)(iVar1 + 0x48) = *(float *)(iVar7 + *piVar6 + 0x1c) + 3.1415927;
        *(short *)(iVar1 + 0x94) = (short)*(undefined4 *)(iVar7 + *piVar6 + 4);
        *(short *)(iVar1 + 0x96) = (short)*(undefined4 *)(iVar7 + *piVar6);
        iVar1 = *piVar4;
        *(undefined4 *)(iVar1 + 0x30) = *(undefined4 *)(iVar7 + *piVar6 + 8);
        *(undefined4 *)(iVar1 + 0x34) = *(undefined4 *)(iVar7 + *piVar6 + 0xc);
        *(undefined4 *)(iVar1 + 0x38) = *(undefined4 *)(iVar7 + *piVar6 + 0x10);
        *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar7 + *piVar6 + 0x14);
        *(float *)(iVar1 + 0x44) = -*(float *)(iVar7 + *piVar6 + 0x18);
        *(float *)(iVar1 + 0x48) = *(float *)(iVar7 + *piVar6 + 0x1c) + 3.1415927;
        *(short *)(iVar1 + 0x94) = (short)*(undefined4 *)(iVar7 + *piVar6 + 4);
        *(short *)(iVar1 + 0x96) = (short)*(undefined4 *)(iVar7 + *piVar6);
      }
      iVar3 = iVar3 + 1;
      puVar5 = puVar5 + 0x14;
      piVar4 = piVar4 + 0x11;
      iVar7 = iVar7 + 0x20;
    } while (iVar3 < *piVar2);
    *piVar2 = 0;
    *(undefined4 *)(param_1 + 0x4392c) = *(undefined4 *)(param_1 + 0x36e90);
    *(undefined4 *)(param_1 + 0x43930) = *(undefined4 *)(param_1 + 0x36e94);
  }
  iVar3 = *(int *)(param_1 + 0x43920);
  if (iVar3 != 0) {
    *(int *)(param_1 + 0x43920) = 0;
    *(int *)(param_1 + 0x43934) = iVar3;
  }
  return;
}

