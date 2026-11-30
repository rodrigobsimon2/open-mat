// rea decompile_all
// name: FUN_82e31450
// address: 0x82e31450
// body: available
// range: 0x82e31450-0x82e3152f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0530d65d02b0d1ffc0597cffc97e7f1064e07c598c3304b2d4040188dd9c509e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/limb_ik_probe/seeds.tsv (sha256 46890a32751cea1e9eb32d2e9be911c7f14806accd341b62bb550085465a20d2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e31450(undefined8 param_1,int param_2,undefined8 param_3,int param_4)

{
  undefined4 *puVar2;
  undefined8 uVar1;
  undefined1 auStack_70 [112];
  
  puVar2 = (undefined4 *)FUN_82efc90c();
  *puVar2 = 0;
  puVar2[8] = 8;
  puVar2[4] = 0;
  puVar2[9] = 1;
  puVar2[7] = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0xffffffff;
  puVar2[5] = 0;
  puVar2[6] = 0;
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
  uVar1 = func_0x82d87218(auStack_70,*(undefined4 *)(*(int *)(param_2 + 4) + 0x552c),
                          *(int *)(param_2 + 4),param_3,0,0);
  FUN_82efcac0(puVar2,uVar1,0x50);
  if (param_4 == 0) {
    uVar1 = func_0x82c8c648(auStack_70,*(undefined4 *)(param_2 + 4),puVar2);
    FUN_82efcac0(puVar2,uVar1,0x50);
  }
  return puVar2;
}

