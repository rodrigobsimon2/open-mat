// rea decompile_all
// name: FUN_8223df28
// address: 0x8223df28
// body: available
// range: 0x8223df28-0x8223e01f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x8223e008 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x8223e01c to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8223df28(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_82efc8f8();
  if ((DAT_8335645c & 1) == 0) {
    DAT_8335645c = DAT_8335645c | 1;
    DAT_83356458 = -1;
  }
  if ((int)param_2 != DAT_83356458) {
    iVar2 = (**(code **)(**(int **)(iVar1 + 0x278) + 8))
                      (*(int **)(iVar1 + 0x278),param_2,param_3,param_4);
    *(undefined1 *)(iVar1 + 0x2c4) = 0;
    if (iVar2 != -1) {
      func_0x8223a2b0(iVar1);
      *(int *)(iVar1 + 0x2a0) = (int)param_2;
      *(int *)(iVar1 + 0x2a4) = (int)param_3;
      *(int *)(iVar1 + 0x2a8) = (int)param_4;
      *(int *)(iVar1 + 0x27c) = iVar2;
      *(undefined4 *)(iVar1 + 0x284) = 0;
      *(undefined4 *)(iVar1 + 0x290) = 0;
      *(undefined4 *)(iVar1 + 0x288) = param_5;
      *(undefined4 *)(iVar1 + 0x28c) = 0;
      *(undefined4 *)(iVar1 + 0x2ac) = 1;
      *(undefined4 *)(iVar1 + 0x2b8) = param_6;
      *(uint *)(iVar1 + 0x7c) = *(uint *)(iVar1 + 0x7c) | 8;
      FUN_82efc948(1);
      return;
    }
    *(undefined1 *)(iVar1 + 0x2c4) = 1;
  }
  FUN_82efc948(0);
  return;
}

