// rea decompile_all
// name: FUN_82db3680
// address: 0x82db3680
// body: available
// range: 0x82db3680-0x82db38cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dddc5ce4ca8f964318d624b406208110f4f8e3b7c290a2809aa2005dad07db68
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_motion_probe/seeds.tsv (sha256 3873f7bbb40af25ae26284a44b1671d7a517c79e8a52821fcfb1038f5c8348cc: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82db3680(undefined8 param_1,int param_2,longlong param_3,int param_4)

{
  undefined4 *puVar1;
  char cVar3;
  int iVar2;
  ulonglong uVar4;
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
  
  puVar1 = (undefined4 *)FUN_82efc904();
  cVar3 = func_0x82b6f5d8(param_3);
  if (cVar3 != '\0') {
    puVar1[4] = 0;
    puVar1[2] = 0;
    puVar1[7] = 0;
    *puVar1 = 0xffffffff;
    puVar1[1] = 2;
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
  local_70 = 0;
  local_78 = 0;
  local_64 = 0;
  local_80 = 0xffffffff;
  local_7c = 2;
  local_74 = 0xffffffff;
  local_6c = 0;
  local_68 = 0;
  local_60 = 8;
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
    iVar2 = (int)param_3;
    uVar4 = (ulonglong)*(uint *)(iVar2 + 0x50) - 8;
    if (3 < (uVar4 & 0xffffffff)) {
      FUN_82efcac0(&local_80,param_3,0x50);
      *(undefined4 *)(param_2 + 0x60) = 1;
      goto LAB_82db38b4;
    }
    if ((int)uVar4 == 0) {
      func_0x82ba20f0((double)*(float *)(iVar2 + 0x54),(double)*(float *)(iVar2 + 0x60),
                      (double)*(float *)(iVar2 + 0x58),*(undefined4 *)(param_2 + 4),param_3);
      *(undefined4 *)(param_2 + 0x60) = 1;
      goto LAB_82db38b4;
    }
    if ((ulonglong)*(uint *)(iVar2 + 0x50) == 9) {
      func_0x82ba1e88(*(undefined4 *)(param_2 + 4),param_3,*(undefined4 *)(iVar2 + 0x5c));
      *(undefined4 *)(param_2 + 0x60) = 1;
      goto LAB_82db38b4;
    }
    if (uVar4 != 2) {
      func_0x82baa020((double)*(float *)(iVar2 + 0x54),*(undefined4 *)(param_2 + 4),param_3);
      func_0x82b9d1e0((double)*(float *)(iVar2 + 0x60),*(undefined4 *)(param_2 + 4),0xb);
      *(undefined4 *)(param_2 + 0x60) = 1;
      goto LAB_82db38b4;
    }
    func_0x82ba1b58((double)*(float *)(iVar2 + 0x54),(double)*(float *)(iVar2 + 0x60),
                    0x4020000000000000,*(undefined4 *)(param_2 + 4),param_3);
    *(undefined4 *)(param_2 + 0x60) = 1;
    iVar2 = func_0x822c2840(*(undefined4 *)(param_2 + 4));
    if ((iVar2 == 0) || (*(short *)(iVar2 + 10) != 0x25c)) goto LAB_82db38b4;
    param_3 = (ulonglong)*(uint *)(param_2 + 4) + 0x6130;
  }
  FUN_82efcac0(&local_80,param_3,0x50);
LAB_82db38b4:
  FUN_82efcac0(puVar1,&local_80,0x50);
  return puVar1;
}

