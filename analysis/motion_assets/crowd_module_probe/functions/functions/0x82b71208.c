// rea decompile_all
// name: FUN_82b71208
// address: 0x82b71208
// body: available
// range: 0x82b71208-0x82b713eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b71208(void)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  int *piVar4;
  
  iVar2 = FUN_82efc90c();
  lVar3 = 0x14;
  piVar4 = (int *)(iVar2 + 0x364f8);
  do {
    piVar1 = (int *)piVar4[-0x14];
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0xc0))(piVar1,*(undefined4 *)(iVar2 + 0x1658));
      (**(code **)(*(int *)piVar4[-0x14] + 0xc4))
                ((int *)piVar4[-0x14],*(undefined4 *)(iVar2 + 0x1660));
    }
    piVar1 = (int *)*piVar4;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0xc0))(piVar1,*(undefined4 *)(iVar2 + 0x1658));
      (**(code **)(*(int *)*piVar4 + 0xc4))((int *)*piVar4,*(undefined4 *)(iVar2 + 0x1660));
    }
    lVar3 = lVar3 + -1;
    piVar4 = piVar4 + 1;
  } while (lVar3 != 0);
  lVar3 = 0x14;
  piVar4 = (int *)(iVar2 + 0x3668c);
  do {
    piVar1 = (int *)piVar4[-0x14];
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0xc0))(piVar1,*(undefined4 *)(iVar2 + 0x1658));
      (**(code **)(*(int *)piVar4[-0x14] + 0xc4))
                ((int *)piVar4[-0x14],*(undefined4 *)(iVar2 + 0x1660));
    }
    piVar1 = (int *)*piVar4;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0xc0))(piVar1,*(undefined4 *)(iVar2 + 0x1658));
      (**(code **)(*(int *)*piVar4 + 0xc4))((int *)*piVar4,*(undefined4 *)(iVar2 + 0x1660));
    }
    lVar3 = lVar3 + -1;
    piVar4 = piVar4 + 1;
  } while (lVar3 != 0);
  lVar3 = 0x14;
  piVar4 = (int *)(iVar2 + 0x367d0);
  do {
    piVar1 = (int *)*piVar4;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0xc0))(piVar1,*(undefined4 *)(iVar2 + 0x1658));
      (**(code **)(*(int *)*piVar4 + 0xc4))((int *)*piVar4,*(undefined4 *)(iVar2 + 0x1660));
    }
    lVar3 = lVar3 + -1;
    piVar4 = piVar4 + 1;
  } while (lVar3 != 0);
  piVar4 = *(int **)(*(int *)(iVar2 + 0x43934) + 0x22c);
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 0x18))(piVar4,*(undefined4 *)(iVar2 + 0x1658));
  }
  piVar4 = *(int **)(*(int *)(iVar2 + 0x43934) + 0x22c);
  if (piVar4 != (int *)0x0) {
    (**(code **)(*piVar4 + 0x1c))(piVar4,*(undefined4 *)(iVar2 + 0x1660));
  }
  return;
}

