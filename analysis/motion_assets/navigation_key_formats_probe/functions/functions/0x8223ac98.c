// rea decompile_all
// name: FUN_8223ac98
// address: 0x8223ac98
// body: available
// range: 0x8223ac98-0x8223adcb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

undefined4 * FUN_8223ac98(undefined8 param_1,ulonglong param_2,int *param_3,int *param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int aiStack_50 [20];
  
  iVar3 = FUN_82efc8fc();
  if (((-1 < (int)param_2) && ((int)param_2 <= *(int *)(iVar3 + 0x10))) &&
     (*(int *)(iVar3 + 8) != 0)) {
    iVar2 = (int)((param_2 & 0xffffffff) << 2);
    iVar4 = *(int *)(iVar2 + *(int *)(iVar3 + 8));
    if ((iVar4 != 0) && (iVar4 = func_0x82249d90(iVar4), iVar4 != 0)) {
      *param_3 = 0;
      *param_4 = 0;
      puVar5 = (undefined4 *)func_0x8224bd78(*(undefined4 *)(*(int *)(iVar3 + 8) + iVar2));
      if (puVar5 != (undefined4 *)0x0) {
        aiStack_50[1] = 0;
        uVar1 = *puVar5;
        aiStack_50[0] = -1;
        iVar4 = func_0x827a4b28(uVar1,aiStack_50,0,aiStack_50 + 1);
        *param_3 = iVar4;
        if ((iVar4 != 0) && ((*(int *)(iVar3 + 0x20) == 0 || (aiStack_50[0] == 3)))) {
          aiStack_50[0] = -1;
          iVar4 = func_0x827a4b28(uVar1,aiStack_50,0,aiStack_50 + 1);
          *param_4 = iVar4;
          if (iVar4 != 0) {
            if (*(int *)(iVar3 + 0x20) == 0) {
              return puVar5;
            }
            if (aiStack_50[0] == 4) {
              return puVar5;
            }
            *param_4 = 0;
            return puVar5;
          }
        }
        FUN_8223a718(puVar5,1);
      }
    }
  }
  return (undefined4 *)0x0;
}

