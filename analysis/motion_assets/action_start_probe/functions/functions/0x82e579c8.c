// rea decompile_all
// name: FUN_82e579c8
// address: 0x82e579c8
// body: available
// range: 0x82e579c8-0x82e57b67 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f9e449f45f1bf6a48c896e9ee782add0d5696af803c63becbc2ebd0dff84b838
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_start_probe/seeds.tsv (sha256 65ec5b98343352bc572fae4db2d2628c8aa18f1605fb9a2fc734f5bf25241171: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e579c8(int param_1)

{
  char cVar2;
  int iVar1;
  double dVar3;
  double dVar4;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  float local_60;
  undefined4 local_5c;
  undefined4 local_58;
  float local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  iVar1 = *(int *)(param_1 + 4);
  dVar4 = 0.0;
  if (iVar1 == -0x563e) goto LAB_82e57a58;
  if (*(short *)(iVar1 + 0x5646) != 0x12d) {
    if ((iVar1 == -0x563e) || (*(short *)(iVar1 + 0x5646) != 300)) goto LAB_82e57a58;
    func_0x82b98d40(iVar1,10);
    cVar2 = func_0x82b6f5d8();
    if ((cVar2 == '\0') &&
       (dVar3 = (double)func_0x82b98d58(*(undefined4 *)(param_1 + 4),10), dVar4 < dVar3))
    goto LAB_82e57a58;
    iVar1 = *(int *)(param_1 + 4);
  }
  func_0x82c8f0e8(dVar4,dVar4,iVar1,1);
LAB_82e57a58:
  *(undefined4 *)(*(int *)(param_1 + 4) + 0x68dc) = 0x3f800000;
  iVar1 = func_0x822c2840();
  if ((iVar1 != 0) &&
     (((*(short *)(iVar1 + 6) == 0x130 || (*(short *)(iVar1 + 6) == 0x131)) &&
      (*(int *)(*(int *)(*(int *)(param_1 + 4) + 0x6ee4) + 0xb64) == 2)))) {
    local_60 = (float)dVar4;
    local_54 = (float)dVar4;
    local_70 = 0;
    local_6c = 0;
    local_68 = 0;
    local_64 = 0xffffffff;
    local_5c = 0;
    local_58 = 0;
    local_50 = 8;
    local_4c = 1;
    local_48 = 0;
    local_44 = 0xffffffff;
    local_40 = 0;
    local_3c = 0;
    local_38 = 0;
    local_34 = 0xffffffff;
    local_30 = 0xffffffff;
    local_2c = 0xffffffff;
    local_28 = 0;
    local_24 = 0;
    iVar1 = func_0x82c642a8(*(int *)(param_1 + 4),&local_70,0);
    if ((iVar1 != 0) && (cVar2 = func_0x82904660(&local_70), cVar2 != '\0')) {
      local_58 = (**(code **)(**(int **)(param_1 + 4) + 0x180))();
      func_0x82c5f948(*(undefined4 *)(param_1 + 4),&local_70,0);
    }
  }
  return;
}

