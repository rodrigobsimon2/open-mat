// rea decompile_all
// name: FUN_82d18910
// address: 0x82d18910
// body: available
// range: 0x82d18910-0x82d18a7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d18910(void)

{
  int iVar1;
  int iVar2;
  int *piVar4;
  undefined8 uVar3;
  int iVar5;
  
  piVar4 = (int *)FUN_82efc908();
  iVar2 = DAT_8344ac88;
  iVar1 = DAT_8344a8ac;
  if (((DAT_8344ac88 != 0) && (0 < *(int *)(DAT_8344ac88 + 0x27c))) && (DAT_8344a8ac != 0)) {
    iVar5 = DAT_8344ac88 + 0x17c;
    uVar3 = func_0x82c87570(iVar5);
    if ((int)uVar3 != -1) {
      func_0x82b29b88(iVar1,uVar3);
    }
    func_0x82b29c10(iVar1,0xffffffffffffffff);
    if (2 < *(int *)(iVar2 + 0x27c)) {
      *(int *)(iVar2 + 0x27c) = *(int *)(iVar2 + 0x27c) + -2;
    }
    if (*(int *)(iVar2 + 0x27c) == 1) {
      uVar3 = func_0x82b29fe8(iVar1,iVar5,0);
      (**(code **)(*piVar4 + 0xd8))(piVar4,4,uVar3);
    }
    else if (*(int *)(iVar2 + 0x27c) == 2) {
      uVar3 = func_0x82b29fe8(iVar1,iVar5,0);
      (**(code **)(*piVar4 + 0xd8))(piVar4,1,uVar3);
      uVar3 = func_0x82b29fe8(iVar1,iVar2 + 0x1fc,0);
      (**(code **)(*piVar4 + 0xd8))(piVar4,4,uVar3);
      func_0x82b29b88(iVar1,1);
      func_0x82b29c10(iVar1,0x687720ac);
      uVar3 = func_0x82b29cb0(iVar1,0x4c1a1042,0);
      (**(code **)(*piVar4 + 0xd8))(piVar4,2,uVar3);
    }
  }
  return;
}

