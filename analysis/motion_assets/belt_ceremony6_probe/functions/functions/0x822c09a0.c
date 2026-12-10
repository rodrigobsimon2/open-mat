// rea decompile_all
// name: entry
// address: 0x822c09a0
// body: available
// range: 0x822c09a0-0x822c0b5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6d72d855cd4293c21836daa270cbe807907e5e873e81f890e5cc9e8156048c83
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony6_probe/seeds.tsv (sha256 7e7896bb7aeb9a98731b49ec2149e5ea2b3f4dbd9ebab2e1fe0bef52c58baaa3: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void entry(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined4 *puVar7;
  
  iVar2 = FUN_82efc904();
  if (*(int *)(iVar2 + 0x4e4) != 0) {
    iVar4 = 0;
    if (0 < *(int *)(iVar2 + 0xc)) {
      iVar6 = 0;
      do {
        func_0x827a8068(*(undefined4 *)(iVar6 + *(int *)(iVar2 + 0x4e4)));
        iVar4 = iVar4 + 1;
        iVar6 = iVar6 + 4;
      } while (iVar4 < *(int *)(iVar2 + 0xc));
    }
    if (*(int *)(iVar2 + 0x4e4) != 0) {
      func_0x8279dfd0(*(int *)(iVar2 + 0x4e4),2);
    }
    *(undefined4 *)(iVar2 + 0x4e4) = 0;
  }
  iVar4 = *(int *)(iVar2 + 0x444);
  if (iVar4 != 0) {
    iVar6 = *(int *)(iVar4 + -4) + -1;
    if (-1 < iVar6) {
      piVar5 = (int *)(*(int *)(iVar4 + -4) * 8 + iVar4 + 4);
      do {
        piVar5 = piVar5 + -2;
        if (*piVar5 != 0) {
          func_0x8279dfd0(*piVar5,2);
        }
        iVar6 = iVar6 + -1;
        *piVar5 = 0;
      } while (-1 < iVar6);
    }
    func_0x8279dfd0(iVar4 + -4,2);
  }
  *(undefined4 *)(iVar2 + 0x444) = 0;
  *(undefined4 *)(iVar2 + 0x4c8) = 0;
  *(undefined4 *)(iVar2 + 0xc) = 0;
  if (*(int *)(iVar2 + 0x18) != 0) {
    func_0x8279dfd0(*(int *)(iVar2 + 0x18),2);
  }
  iVar6 = iVar2 + 0x448;
  *(undefined4 *)(iVar2 + 0x18) = 0;
  iVar4 = 10;
  do {
    puVar1 = *(undefined4 **)(iVar6 + 4);
    while (puVar1 != (undefined4 *)0x0) {
      puVar7 = (undefined4 *)puVar1[1];
      (**(code **)*puVar1)(puVar1,1);
      puVar1 = puVar7;
    }
    func_0x828d33f0(iVar6);
    iVar4 = iVar4 + -1;
    iVar6 = iVar6 + 0xc;
  } while (iVar4 != 0);
  if (*(int *)(iVar2 + 0x438) != 0) {
    func_0x8279dfd0(*(int *)(iVar2 + 0x438),2);
  }
  iVar4 = 0;
  *(undefined4 *)(iVar2 + 0x438) = 0;
  if (0 < *(int *)(iVar2 + 0x43c)) {
    iVar6 = 0;
    do {
      iVar3 = *(int *)(*(int *)(iVar2 + 0x440) + iVar6 + 8);
      if (iVar3 != 0) {
        func_0x8279dfd0(iVar3,2);
      }
      iVar4 = iVar4 + 1;
      iVar3 = *(int *)(iVar2 + 0x440) + iVar6;
      iVar6 = iVar6 + 0xc;
      *(undefined4 *)(iVar3 + 8) = 0;
    } while (iVar4 < *(int *)(iVar2 + 0x43c));
  }
  if (*(int *)(iVar2 + 0x440) != 0) {
    func_0x8279dfd0(*(int *)(iVar2 + 0x440),2);
  }
  *(undefined4 *)(iVar2 + 0x440) = 0;
  *(undefined4 *)(iVar2 + 0x434) = 0;
  *(undefined4 *)(iVar2 + 0x43c) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

