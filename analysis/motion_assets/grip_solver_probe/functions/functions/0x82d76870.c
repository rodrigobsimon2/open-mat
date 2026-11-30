// rea decompile_all
// name: FUN_82d76870
// address: 0x82d76870
// body: available
// range: 0x82d76870-0x82d7698f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d76870(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  undefined8 extraout_f1;
  undefined8 in_f31;
  undefined8 uVar6;
  undefined4 auStack_80 [12];
  undefined8 uStack_50;
  
  iVar1 = FUN_82efc8f8();
  uStack_50 = in_f31;
  if (*(int *)(iVar1 + 0x6ee0) != 0) {
    auStack_80[5] = 6;
    auStack_80[1] = 5;
    auStack_80[3] = 5;
    auStack_80[7] = 6;
    auStack_80[9] = 6;
    auStack_80[0xb] = 6;
    auStack_80[4] = 3;
    iVar4 = 0;
    auStack_80[0] = 2;
    piVar3 = (int *)(iVar1 + 0x40f4);
    auStack_80[6] = 4;
    auStack_80[2] = 1;
    auStack_80[8] = 3;
    auStack_80[10] = 4;
    uVar6 = extraout_f1;
    do {
      uVar5 = 0;
      do {
        iVar2 = func_0x82ba5760(iVar1,auStack_80[iVar4 * 2 + uVar5]);
        if (iVar2 != 0) goto LAB_82d76960;
        uVar5 = uVar5 + 1;
      } while (uVar5 < 2);
      if (*piVar3 != 0) {
        if (piVar3[2] == 2) {
          func_0x82e71e78();
        }
        else {
          func_0x82e71fc0((double)fRam8333a81c,*(undefined4 *)(iVar1 + 0x6ee0),iVar4);
          piVar3[2] = 2;
        }
        *piVar3 = 0;
      }
LAB_82d76960:
      iVar4 = iVar4 + 1;
      piVar3 = piVar3 + 4;
    } while (iVar4 < 6);
    if (*(int *)(iVar1 + 0x6ee0) != 0) {
      func_0x82e72078(uVar6);
    }
  }
  return;
}

