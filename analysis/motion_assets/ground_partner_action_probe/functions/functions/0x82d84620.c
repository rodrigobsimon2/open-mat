// rea decompile_all
// name: FUN_82d84620
// address: 0x82d84620
// body: available
// range: 0x82d84620-0x82d8476f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ebd6aa937fdd359da0966df0e2d0501091cae76db3549f63e4702db59174561
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_partner_action_probe/seeds.tsv (sha256 6468b79e381d3e8d1365d1d5d5818579435c92401bec75ced0799f671d36bae5: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 *
FUN_82d84620(undefined8 param_1,undefined8 param_2,undefined4 param_3,undefined8 param_4)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined8 uVar3;
  undefined4 uVar4;
  uint uVar5;
  double dVar6;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  float local_80;
  undefined4 local_7c;
  undefined4 local_78;
  float local_74;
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
  
  uVar5 = (uint)param_4;
  uVar4 = (undefined4)((ulonglong)param_4 >> 0x20);
  puVar2 = (undefined4 *)FUN_82efc900();
  *puVar2 = 0;
  puVar2[1] = 0;
  dVar6 = 0.0;
  puVar2[4] = 0;
  puVar2[7] = 0;
  puVar2[2] = 0;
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
  if (uVar5 < 4) {
    bVar1 = uVar5 != 0;
    if (CONCAT44(uVar4,uVar5) == 1 && bVar1) {
      uVar3 = 0xffffffff82150e74;
    }
    else if (CONCAT44(uVar4,uVar5) == 2 && bVar1) {
      uVar3 = 0xffffffff82150e6c;
    }
    else if (bVar1) {
      uVar3 = 0xffffffff82150e64;
    }
    else {
      uVar3 = 0xffffffff820fa01c;
    }
    local_90 = func_0x82ef1268(DAT_8357776c,uVar3,0);
    local_80 = (float)dVar6;
    local_88 = 0;
    local_74 = (float)dVar6;
    local_8c = 3;
    local_84 = 0xffffffff;
    local_7c = 0;
    local_78 = 0;
    local_70 = 8;
    local_6c = 1;
    local_68 = 0;
    local_64 = 0xffffffff;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_54 = 0xffffffff;
    local_50 = 0xffffffff;
    local_4c = 0xffffffff;
    local_48 = 0;
    local_44 = 0;
    FUN_82efcac0(puVar2,&local_90,0x50);
  }
  puVar2[6] = param_3;
  return puVar2;
}

