// rea decompile_all
// name: FUN_82cf7348
// address: 0x82cf7348
// body: available
// range: 0x82cf7348-0x82cf74a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1e1512da50c5e3c7ab7cc7846841073b0b9ff1cdc502b62ffab8f7775239c6bb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_math_probe/seeds.tsv (sha256 55a1701f1fca6397296ec1efd3a9cb334889f4f4ca819cdb9d52affdd8d011ef: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf7348(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined *local_50;
  undefined4 local_4c;
  undefined4 local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  
  iVar1 = FUN_82efc904();
  if (*(int *)(iVar1 + 0x22c) != 0) {
    piVar4 = *(int **)(iVar1 + 0x128);
    iVar2 = (**(code **)(*piVar4 + 0xbc))(piVar4);
    if ((iVar2 < 0) || (9 < iVar2)) {
      iVar2 = 0;
    }
    else {
      iVar2 = *(int *)((iVar2 + 0x5f) * 4 + DAT_83574a08);
    }
    if (DAT_8333b7e8 != 0) {
      piVar4 = *(int **)(DAT_83574a08 + 0x17c);
      iVar2 = *(int *)(DAT_83574a08 + 0x180);
    }
    iVar3 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x4d);
    if (iVar3 != 0) {
      local_4c = 0;
      local_48 = 0;
      local_44 = 0;
      local_40 = 0;
      local_50 = &DAT_82143db4;
      local_3c = 0;
      local_38 = 0;
      if ((piVar4 != (int *)0x0) && (iVar2 != 0)) {
        local_44 = (uint)LZCOUNT(piVar4[0x199]) >> 5;
        local_40 = (uint)LZCOUNT(*(undefined4 *)(*(int *)(iVar1 + 0x128) + 0x664)) >> 5;
        local_3c = (uint)piVar4[0x19c] >> 0x1f ^ 1;
        local_38 = *(uint *)(iVar2 + 0x670) >> 0x1f ^ 1;
      }
      (**(code **)(*DAT_83574a14 + 0xa4))(DAT_83574a14,0x4d,&local_50);
      (**(code **)(*DAT_83574a14 + 0xa4))(DAT_83574a14,0x4c,0);
    }
  }
  return;
}

