// rea decompile_all
// name: FUN_82dbaff8
// address: 0x82dbaff8
// body: available
// range: 0x82dbaff8-0x82dbb10b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e777e37d4d34669d369abb5f222af39f92465c7d54dec84727be97bc6f8813c1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stand_clinch_stamina_probe/seeds.tsv (sha256 d670df2587af8120b1eeddd619446942c6b1c349362354250199478f68fbc63f: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 *
FUN_82dbaff8(undefined8 param_1,undefined8 param_2,undefined8 param_3,ulonglong param_4,
            undefined8 param_5)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = (undefined4 *)FUN_82efc904();
  if ((((param_4 & 2) != 0) && (iVar2 = func_0x82d72028(param_2,param_3), iVar2 != 0)) &&
     (iVar2 = func_0x82db4078(param_2,param_3), iVar2 == 0)) {
    param_3 = func_0x82d71e90(param_2,param_3);
    iVar2 = func_0x82db4078(param_2,param_3);
    if (iVar2 == 0) {
      puVar1[2] = 0;
      *puVar1 = 0xffffffff;
      puVar1[4] = 0;
      puVar1[1] = 2;
      puVar1[7] = 0;
      puVar1[3] = 0xffffffff;
      puVar1[5] = 0;
      puVar1[6] = 0;
      puVar1[8] = 8;
      puVar1[9] = 1;
      puVar1[10] = 0;
      puVar1[0xb] = 0xffffffff;
      puVar1[0xc] = 0;
      puVar1[0xd] = 0;
      puVar1[0xe] = 0;
      puVar1[0xf] = 0xffffffff;
      puVar1[0x10] = 0xffffffff;
      puVar1[0x11] = 0xffffffff;
      puVar1[0x12] = 0;
      puVar1[0x13] = 0;
      return puVar1;
    }
  }
  FUN_82db9db8(puVar1,param_2,param_3,param_4,param_5);
  return puVar1;
}

