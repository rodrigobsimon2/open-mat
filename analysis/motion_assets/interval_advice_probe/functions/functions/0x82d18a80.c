// rea decompile_all
// name: FUN_82d18a80
// address: 0x82d18a80
// body: available
// range: 0x82d18a80-0x82d18c1b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d18a80(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined8 in_r6;
  ulonglong uVar4;
  undefined8 uVar5;
  
  piVar2 = (int *)FUN_82efc908();
  iVar3 = (**(code **)(*piVar2 + 0x98))();
  iVar1 = DAT_8344ac88;
  if ((iVar3 != 0) && (DAT_8344ac88 != 0)) {
    if (*(int *)(DAT_8344ac88 + 0x27c) == 0) {
      piVar2[0xb3] = 0;
    }
    else {
      uVar4 = (ulonglong)DAT_83532830;
      uVar5 = 0;
      if ((0 < (int)DAT_83532830) && (DAT_83532830 = (uint)(uVar4 - 1), uVar4 - 1 == 0)) {
        (**(code **)(*piVar2 + 0x44))(0,piVar2,0xffffffffffffffff,0xffffffff82146a88,in_r6,1,0);
        FUN_82d18910(piVar2);
      }
      if (*(int *)(iVar1 + 0x298) != 0) {
        if ((piVar2[0xb3] == 0) || (2 < *(int *)(iVar1 + 0x27c))) {
          FUN_82d18910(piVar2);
        }
        else {
          (**(code **)(*piVar2 + 0x44))
                    (uVar5,piVar2,0xffffffffffffffff,0xffffffff82146aa8,in_r6,1,0);
          DAT_83532830 = 0x14;
        }
        piVar2[0xb3] = *(int *)(iVar1 + 0x27c);
        *(undefined4 *)(iVar1 + 0x298) = 0;
      }
      if ((*(int *)(iVar1 + 0x290) < 1) && (piVar2[0x178] != 0)) {
        (**(code **)(*piVar2 + 0x44))(uVar5,piVar2,0xffffffffffffffff,0xffffffff82146aa0,in_r6,1,0);
        piVar2[0x178] = 0;
        func_0x82b4cc60(piVar2);
      }
      else {
        *(int *)(iVar1 + 0x290) = *(int *)(iVar1 + 0x290) + -1;
        func_0x82b4cc60(piVar2);
      }
    }
  }
  return;
}

