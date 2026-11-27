// rea decompile_all
// name: FUN_82dc7d20
// address: 0x82dc7d20
// body: available
// range: 0x82dc7d20-0x82dc7f3f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 350d335f7103ffbedf14e6f3a6cfde9f96c65a21e992c809163c95f5696500be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/grappling_cmd_probe/seeds.tsv (sha256 346865396e7ea6990ca2cfa40ae1ccf75a129a84f63a3c389f5bf9892a8c36c0: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82dc7d20(undefined8 param_1,int param_2,undefined8 param_3,int param_4)

{
  int iVar1;
  undefined4 *puVar2;
  char cVar4;
  int iVar3;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  
  puVar2 = (undefined4 *)FUN_82efc908();
  cVar4 = func_0x82b6f5d8(param_3);
  if (cVar4 != '\0') {
    puVar2[2] = 0;
    *puVar2 = 0xffffffff;
    puVar2[3] = 0xffffffff;
    puVar2[1] = 2;
    puVar2[5] = 0;
    puVar2[6] = 0;
    puVar2[4] = 0;
    puVar2[8] = 8;
    puVar2[7] = 0;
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
    return puVar2;
  }
  local_78 = 0;
  local_80 = 0xffffffff;
  local_74 = 0xffffffff;
  local_7c = 2;
  local_6c = 0;
  local_68 = 0;
  local_70 = 0;
  local_60 = 8;
  local_64 = 0;
  local_5c = 1;
  local_58 = 0;
  local_54 = 0xffffffff;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0xffffffff;
  local_40 = 0xffffffff;
  local_3c = 0xffffffff;
  local_38 = 0;
  local_34 = 0;
  if (param_4 == 0) {
    iVar1 = (int)param_3;
    iVar3 = *(int *)(iVar1 + 0x50);
    if (iVar3 == 8) {
      func_0x82ba20f0((double)*(float *)(iVar1 + 0x5c),(double)*(float *)(iVar1 + 0x58),
                      0x4020000000000000,*(undefined4 *)(param_2 + 4),param_3);
      goto LAB_82dc7f24;
    }
    if (iVar3 == 9) {
      func_0x82ba1e88(*(undefined4 *)(param_2 + 4),param_3,*(undefined4 *)(iVar1 + 0x54),8,4);
      goto LAB_82dc7f24;
    }
    if (iVar3 == 10) {
      iVar3 = *(int *)(param_2 + 4);
      *(undefined4 *)(iVar3 + 0x3bfc) = 0;
      *(undefined4 *)(iVar3 + 0x3bf8) = 0;
      *(undefined4 *)(iVar3 + 0x3c00) = 0;
      func_0x82ba1b58((double)*(float *)(iVar1 + 0x5c),(double)*(float *)(iVar1 + 0x58),
                      0x4020000000000000,*(undefined4 *)(param_2 + 4));
      iVar3 = func_0x82dc5ef8(*(undefined4 *)(param_2 + 4));
      if (((iVar3 != 0) || (iVar3 = func_0x82dc6040(*(undefined4 *)(param_2 + 4)), iVar3 != 0)) &&
         (*(int *)(iVar1 + 8) == 0x14)) {
        func_0x82b98c68(*(undefined4 *)(param_2 + 4),*(undefined4 *)(iVar1 + 0x50),0);
      }
      goto LAB_82dc7f24;
    }
  }
  FUN_82efcac0(&local_80,param_3,0x50);
LAB_82dc7f24:
  FUN_82efcac0(puVar2,&local_80,0x50);
  return puVar2;
}

