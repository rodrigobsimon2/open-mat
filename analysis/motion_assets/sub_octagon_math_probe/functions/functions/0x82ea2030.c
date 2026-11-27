// rea decompile_all
// name: FUN_82ea2030
// address: 0x82ea2030
// body: available
// range: 0x82ea2030-0x82ea211f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7525d0bfcebf58f46aaa85865c852f9b14a4ad94f245d355c3ab6a18b73a672b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_octagon_math_probe/seeds.tsv (sha256 3247db60c20dee5c1f49b8edb8d7b6a98416c8cbb33a8bb76367bea5fde590b1: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82ea2030(undefined8 param_1,undefined8 param_2)

{
  undefined4 *puVar2;
  int iVar3;
  undefined8 uVar1;
  
  puVar2 = (undefined4 *)FUN_82efc90c();
  iVar3 = func_0x822c2840(*(undefined4 *)((int)param_2 + 4));
  if (((iVar3 == 0) || (*(short *)(iVar3 + 6) != 0x4b0)) ||
     (3 < *(int *)(*(int *)((int)param_2 + 4) + 0x2fec))) {
    puVar2[2] = 0;
    *puVar2 = 0xffffffff;
    puVar2[4] = 0;
    puVar2[1] = 2;
    puVar2[7] = 0;
    puVar2[3] = 0xffffffff;
    puVar2[5] = 0;
    puVar2[6] = 0;
    puVar2[8] = 8;
    puVar2[9] = 1;
    puVar2[10] = 0;
    puVar2[0xb] = 0xffffffff;
    puVar2[0xc] = 0;
    puVar2[0xd] = 0;
    puVar2[0xe] = 0;
    puVar2[0xf] = 0xffffffff;
    puVar2[0x10] = 0xffffffff;
    puVar2[0x11] = 0xffffffff;
    puVar2[0x12] = 0;
    puVar2[0x13] = 0;
  }
  else {
    uVar1 = func_0x82ec55c0(param_2);
    iVar3 = func_0x82ec55c0(param_2);
    func_0x82d866a0(puVar2,*(undefined4 *)(iVar3 + 0x552c),uVar1,0xffffffff82150f44);
  }
  return puVar2;
}

