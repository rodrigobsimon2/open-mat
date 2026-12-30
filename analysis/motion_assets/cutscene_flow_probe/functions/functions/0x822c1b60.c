// rea decompile_all
// name: FUN_822c1b60
// address: 0x822c1b60
// body: available
// range: 0x822c1b60-0x822c1d13 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c1b60(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  longlong lVar4;
  int local_20 [2];
  
  FUN_82efcac0(param_1 + 8,param_2,0x78);
  piVar2 = local_20;
  puVar3 = (undefined4 *)(param_1 + 0xb0);
  lVar4 = 2;
  *(undefined4 *)(param_1 + 0x9c) = *(undefined4 *)(param_2 + 0x78);
  *(undefined4 *)(param_1 + 0xa0) = *(undefined4 *)(param_2 + 0x7c);
  *(undefined4 *)(param_1 + 0xa4) = *(undefined4 *)(param_2 + 0x80);
  *(undefined4 *)(param_1 + 0xa8) = *(undefined4 *)(param_2 + 0x84);
  *(undefined4 *)(param_1 + 0xac) = *(undefined4 *)(param_2 + 0x88);
  *(undefined4 *)(param_1 + 200) = *(undefined4 *)(param_2 + 0x8c);
  *(undefined4 *)(param_1 + 0xcc) = *(undefined4 *)(param_2 + 0x90);
  *(undefined4 *)(param_1 + 0xd0) = *(undefined4 *)(param_2 + 0x94);
  *(undefined4 *)(param_1 + 0xd4) = *(undefined4 *)(param_2 + 0x98);
  *(undefined4 *)(param_1 + 0xd8) = *(undefined4 *)(param_2 + 0x9c);
  *(undefined4 *)(param_1 + 0xdc) = *(undefined4 *)(param_2 + 0xa0);
  *(undefined4 *)(param_1 + 0xe0) = *(undefined4 *)(param_2 + 0xa4);
  *(undefined4 *)(param_1 + 0xe4) = *(undefined4 *)(param_2 + 0xa8);
  *(undefined4 *)(param_1 + 0xe8) = *(undefined4 *)(param_2 + 0xac);
  *(undefined4 *)(param_1 + 0xec) = *(undefined4 *)(param_2 + 0xb0);
  *(undefined4 *)(param_1 + 0xf0) = *(undefined4 *)(param_2 + 0xb4);
  *(undefined4 *)(param_1 + 0xf4) = *(undefined4 *)(param_2 + 0xb8);
  local_20[0] = *(int *)(param_2 + 0x78);
  local_20[1] = *(undefined4 *)(param_2 + 0x7c);
  do {
    iVar1 = *piVar2;
    if (((iVar1 < 1) || (0x1f2 < iVar1)) && ((iVar1 < 0x514 || (0x563 < iVar1)))) {
      if ((((iVar1 < 700) || (0x3a1 < iVar1)) && ((iVar1 < 0x2d7 || (0x38d < iVar1)))) &&
         (((iVar1 < 0x3de || (0x3df < iVar1)) && ((iVar1 < 0x5d8 || (0x5d9 < iVar1)))))) {
        if ((((iVar1 < 0x578) || (0x5da < iVar1)) && ((iVar1 < 0x56e || (0x56f < iVar1)))) &&
           ((iVar1 < 0x4b0 || (0x4d7 < iVar1)))) {
          *puVar3 = 3;
        }
        else {
          *puVar3 = 2;
        }
      }
      else {
        *puVar3 = 1;
      }
    }
    else {
      *puVar3 = 0;
    }
    piVar2 = piVar2 + 1;
    puVar3 = puVar3 + 1;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  return;
}

