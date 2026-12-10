// rea decompile_all
// name: FUN_822c5a20
// address: 0x822c5a20
// body: available
// range: 0x822c5a20-0x822c5c8b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 20ef01729c8cbbc0a14e64cb0ec53f800fffafbb88150e01c0ce2f9ce5313c9c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony5_probe/seeds.tsv (sha256 83ebfa96be2c29bc104f32ff3b844468f7cb08dee8703c37d99532b03614f58a: 17 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 16 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_822c5a20(undefined4 param_1,undefined4 param_2,short *param_3)

{
  byte bVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  undefined8 uVar7;
  
  uVar7 = FUN_82efc900();
  iVar2 = (int)((ulonglong)uVar7 >> 0x20);
  piVar3 = (int *)uVar7;
  *piVar3 = -1;
  piVar3[3] = 0;
  piVar3[6] = 0;
  piVar3[7] = 0;
  piVar3[1] = -1;
  piVar4 = piVar3 + 7;
  iVar6 = 10;
  piVar3[2] = -1;
  piVar3[4] = -1;
  piVar3[5] = -1;
  do {
    piVar4 = piVar4 + 1;
    *piVar4 = 0;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  piVar3[0x12] = 0;
  *(undefined1 *)(piVar3 + 0x13) = 0;
  piVar3[0x14] = 0;
  piVar3[0x15] = 0;
  piVar3[0x16] = 0;
  piVar3[0x17] = 0;
  piVar3[0x18] = 0;
  piVar3[0x19] = 0;
  piVar3[0x1a] = 0;
  piVar3[0x1b] = 0;
  piVar3[0x1c] = -1;
  piVar3[0x1d] = 0;
  piVar3[0x1e] = 0;
  piVar3[0x1f] = -1;
  piVar3[0x20] = 0;
  piVar3[0x21] = -1;
  iVar6 = (int)*param_3;
  if (iVar6 == 0x1b9) {
    if (*(int *)(iVar2 + 0x15c) == 0) {
      iVar6 = 0x1c3;
    }
  }
  else if (iVar6 == 0x1b8) {
    if (*(int *)(iVar2 + 0x15c) == 0) {
      iVar6 = 0x1c2;
    }
  }
  else if ((iVar6 == 0x988) && (*(int *)(iVar2 + 0x15c) == 0)) {
    iVar6 = 0x989;
  }
  *piVar3 = iVar6;
  iVar6 = FUN_822c5050(iVar2,param_3[1]);
  piVar3[1] = iVar6;
  piVar3[2] = -1;
  uVar5 = *(uint *)(param_3 + 6);
  piVar3[4] = -1;
  piVar3[5] = -1;
  piVar3[3] = (uVar5 >> 0x1b & 2 | uVar5 >> 0x1e & 1) << 1 | uVar5 >> 0x1d & 1;
  iVar6 = FUN_822c4720(iVar2,*(undefined1 *)(param_3 + 4));
  piVar3[6] = iVar6;
  piVar3[7] = (int)*(char *)(param_3 + 5);
  iVar6 = 0;
  bVar1 = *(byte *)((int)param_3 + 9);
  if (bVar1 < 5) {
    if ((((bVar1 == 1) || (bVar1 == 2)) || (bVar1 == 3)) || (bVar1 != 0)) {
      iVar6 = 1;
    }
    else {
      iVar6 = 0;
    }
  }
  piVar3[0x12] = iVar6;
  *(undefined1 *)(piVar3 + 0x13) = *(undefined1 *)((int)param_3 + 9);
  piVar3[0x14] = *(uint *)(param_3 + 6) >> 0x1b & 1;
  piVar3[0x15] = *(uint *)(param_3 + 6) >> 0x1a & 1;
  piVar3[0x16] = *(uint *)(param_3 + 6) >> 0x1f;
  piVar3[0x17] = 0;
  piVar3[0x1c] = -1;
  iVar6 = FUN_822c4800(iVar2,*(undefined1 *)(param_3 + 3));
  piVar3[0x1d] = iVar6;
  iVar2 = func_0x822c2798(iVar2,*(undefined1 *)((int)param_3 + 7));
  piVar3[0x1e] = iVar2;
  piVar3[0x1f] = -1;
  piVar3[0x21] = -1;
  piVar3[0x18] = (int)param_3[8];
  piVar3[0x19] = (int)param_3[9];
  piVar3[0x1a] = (int)param_3[10];
  piVar3[0x1b] = (int)param_3[0xb];
  piVar3[8] = *(int *)(param_3 + 0xc);
  piVar3[9] = *(int *)(param_3 + 0xe);
  piVar3[10] = *(int *)(param_3 + 0x10);
  piVar3[0xb] = *(int *)(param_3 + 0x12);
  piVar3[0xc] = *(int *)(param_3 + 0x14);
  piVar3[0xd] = *(int *)(param_3 + 0x16);
  piVar3[0xe] = *(int *)(param_3 + 0x18);
  piVar3[0xf] = *(int *)(param_3 + 0x1a);
  piVar3[0x10] = *(int *)(param_3 + 0x1c);
  piVar3[0x11] = *(int *)(param_3 + 0x1e);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

