// rea decompile_all
// name: FUN_822c49a8
// address: 0x822c49a8
// body: available
// range: 0x822c49a8-0x822c4af7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 20ef01729c8cbbc0a14e64cb0ec53f800fffafbb88150e01c0ce2f9ce5313c9c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony5_probe/seeds.tsv (sha256 83ebfa96be2c29bc104f32ff3b844468f7cb08dee8703c37d99532b03614f58a: 17 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 16 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_822c49a8(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = FUN_82efc904();
  if (((*(int *)(iVar1 + 4) == 0) && (DAT_83575e84 != 0)) &&
     (*(int *)(iVar1 + 4) = DAT_83575e84, *(int *)(*(int *)(iVar1 + 4) + 4) != 0x10000)) {
    *(undefined4 *)(iVar1 + 4) = 0;
  }
  func_0x822c1b60(iVar1);
  iVar6 = iVar1 + 8;
  iVar5 = 2;
  piVar4 = (int *)(iVar1 + 0xb0);
  do {
    if (*piVar4 == 2) {
      func_0x822c1d18(iVar1,iVar6);
    }
    iVar5 = iVar5 + -1;
    piVar4 = piVar4 + 1;
    iVar6 = iVar6 + 0x3c;
  } while (iVar5 != 0);
  func_0x822c2ca8(iVar1);
  uVar2 = func_0x82ecf7e8(0,10);
  *(uint *)(iVar1 + 0xac) = uVar2 % 3;
  if ((*(int *)(iVar1 + 0xd8) != 10) && (*(int *)(iVar1 + 0xb0) == 2)) {
    uVar2 = func_0x82ecf7e8(0,10);
    if ((~uVar2 & 1) != 0) {
      uVar3 = *(undefined4 *)(iVar1 + 0x188);
      *(undefined4 *)(iVar1 + 0x188) = *(undefined4 *)(iVar1 + 0x18c);
      *(undefined4 *)(iVar1 + 0x18c) = uVar3;
    }
  }
  if (((*(int *)(iVar1 + 0xd8) != 10) && (*(int *)(iVar1 + 0xb4) == 2)) &&
     (uVar2 = func_0x82ecf7e8(0,10), (~uVar2 & 1) != 0)) {
    uVar3 = *(undefined4 *)(iVar1 + 0x194);
    *(undefined4 *)(iVar1 + 0x194) = *(undefined4 *)(iVar1 + 0x198);
    *(undefined4 *)(iVar1 + 0x198) = uVar3;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

