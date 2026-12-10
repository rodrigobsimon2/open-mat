// rea decompile_all
// name: FUN_822c2b90
// address: 0x822c2b90
// body: available
// range: 0x822c2b90-0x822c2ca3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6d72d855cd4293c21836daa270cbe807907e5e873e81f890e5cc9e8156048c83
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony6_probe/seeds.tsv (sha256 7e7896bb7aeb9a98731b49ec2149e5ea2b3f4dbd9ebab2e1fe0bef52c58baaa3: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_822c2b90(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = FUN_82efc904();
  iVar5 = 2;
  *(undefined4 *)(iVar1 + 0x1ac) = 0;
  *(undefined4 *)(iVar1 + 0x15c) = 2;
  iVar6 = iVar1 + 8;
  *(undefined4 *)(iVar1 + 0x160) = 0;
  piVar4 = (int *)(iVar1 + 0xb0);
  do {
    if (*piVar4 == 2) {
      func_0x822c1d18(iVar1,iVar6);
    }
    iVar5 = iVar5 + -1;
    piVar4 = piVar4 + 1;
    iVar6 = iVar6 + 0x3c;
  } while (iVar5 != 0);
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

