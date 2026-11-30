// rea decompile_all
// name: FUN_82d76e68
// address: 0x82d76e68
// body: available
// range: 0x82d76e68-0x82d7709b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d77098 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d76e68(undefined8 param_1,ulonglong param_2)

{
  short sVar1;
  int iVar2;
  bool bVar3;
  bool bVar4;
  int *piVar6;
  int iVar7;
  undefined4 uVar8;
  undefined8 uVar5;
  int iVar9;
  int iVar10;
  uint uVar11;
  
  piVar6 = (int *)FUN_82efc904();
  bVar3 = true;
  bVar4 = true;
  iVar7 = func_0x822c2840();
  if ((((param_2 & 0xffffffff) == (ulonglong)(uint)piVar6[0x1bb9]) && (iVar7 != 0)) &&
     ((sVar1 = *(short *)(iVar7 + 2), sVar1 == 6 || (((sVar1 == 7 || (sVar1 == 8)) || (sVar1 == 9)))
      ))) {
    iVar7 = func_0x82ba4bd8(piVar6);
    bVar3 = true;
    if (iVar7 != 0) {
      iVar7 = func_0x82ba4bd8(piVar6);
      bVar3 = *(int *)(iVar7 + 0x4c4) != 10;
    }
    if (iRam83574a08 != 0) {
      iVar7 = (**(code **)(*piVar6 + 0xbc))(piVar6);
      if ((-1 < iVar7) && (iVar7 < 10)) {
        if (*(int *)((iVar7 + 0x5f) * 4 + iRam83574a08) != 0) {
          iVar7 = (**(code **)(*piVar6 + 0xbc))(piVar6);
          if ((iVar7 < 0) || (9 < iVar7)) {
            uVar8 = 0;
          }
          else {
            uVar8 = *(undefined4 *)((iVar7 + 0x5f) * 4 + iRam83574a08);
          }
          iVar7 = func_0x82ba4bd8(uVar8);
          if (iVar7 != 0) {
            iVar7 = (**(code **)(*piVar6 + 0xbc))(piVar6);
            if ((iVar7 < 0) || (9 < iVar7)) {
              uVar8 = 0;
            }
            else {
              uVar8 = *(undefined4 *)((iVar7 + 0x5f) * 4 + iRam83574a08);
            }
            iVar7 = func_0x82ba4bd8(uVar8);
            bVar4 = *(int *)(iVar7 + 0x4c4) != 10;
          }
        }
      }
    }
  }
  uVar11 = 0x80;
  if (!bVar3) {
    uVar11 = 0x40088;
  }
  if (!bVar4) {
    uVar11 = uVar11 | 0x80000;
  }
  iVar7 = piVar6[0x1c8a];
  iVar10 = 0;
  if (0 < *(int *)(iVar7 + 0x60)) {
    iVar9 = 0;
    do {
      iVar10 = iVar10 + 1;
      iVar2 = *(int *)(iVar9 + *(int *)(iVar7 + 100));
      iVar9 = iVar9 + 4;
      *(uint *)(iVar2 + 0x74) = *(uint *)(iVar2 + 0x74) & uVar11;
    } while (iVar10 < *(int *)(iVar7 + 0x60));
  }
  iVar7 = (**(code **)(*piVar6 + 0x128))(piVar6);
  if (iVar7 != 0) {
    uVar5 = (**(code **)(*piVar6 + 0x128))(piVar6);
    func_0x82d62970(uVar5,uVar11,0);
  }
  if (bVar3) {
    piVar6[0x14b1] = 0;
    piVar6[0x14b2] = 0;
    piVar6[0xc8d] = 0;
    piVar6[0xc98] = 0;
    piVar6[0xc9e] = 0;
  }
  FUN_82efc954();
  return;
}

