// rea decompile_all
// name: FUN_82dccbd0
// address: 0x82dccbd0
// body: available
// range: 0x82dccbd0-0x82dccd83 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 55b13a24a84821d22f5db527c11e05cd6f3d625450028d76530897ce56515bba
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_track_context_probe/seeds.tsv (sha256 27ed2b4bac2d51cdeb7d3f7e745eb789b4cea4fba82b09f02b30b6027ec6fb7f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82dccbd0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  undefined8 uVar2;
  uint uVar5;
  int iVar6;
  longlong lVar3;
  undefined8 uVar4;
  char cVar7;
  ulonglong uVar8;
  undefined1 auStack_110 [36];
  undefined4 local_ec;
  int local_e4;
  undefined4 local_e0;
  undefined4 uStack_dc;
  undefined4 local_d8;
  undefined4 uStack_d4;
  undefined4 local_d0;
  undefined4 uStack_cc;
  undefined4 local_c8;
  undefined4 uStack_c4;
  undefined4 local_c0;
  undefined4 uStack_bc;
  undefined4 local_b8;
  undefined4 uStack_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined1 auStack_90 [144];
  
  uVar2 = FUN_82efc900();
  local_d8 = 0;
  local_d0 = 0;
  uStack_c4 = 0;
  local_e0 = 0xffffffff;
  uStack_dc = 2;
  uStack_d4 = 0xffffffff;
  uStack_cc = 0;
  local_c8 = 0;
  local_c0 = 8;
  uStack_bc = 1;
  local_b8 = 0;
  uStack_b4 = 0xffffffff;
  local_b0 = 0;
  local_ac = 0;
  local_a8 = 0;
  local_a4 = 0xffffffff;
  local_a0 = 0xffffffff;
  local_9c = 0xffffffff;
  local_98 = 0;
  local_94 = 0;
  uVar5 = func_0x82dc8830(param_2);
  piVar1 = (int *)param_2;
  if (((uVar5 & 1) != 0) && (iVar6 = (**(code **)(*piVar1 + 0x1ac))(param_2,param_3), iVar6 != 0)) {
    lVar3 = func_0x82c8be48(piVar1[1]);
    iVar6 = func_0x82dafba0();
    uVar4 = param_3;
    if (iVar6 != 0) {
      uVar4 = func_0x82e62108(lVar3 + 0x120,piVar1[1]);
    }
    uVar4 = (**(code **)(*piVar1 + 0x5c))(auStack_90,param_2,uVar4,param_4);
    FUN_82efcac0(&local_e0,uVar4,0x50);
    cVar7 = func_0x82b6f5d8(&local_e0);
    if ((cVar7 != '\0') && ((int)param_4 == 0)) {
      uVar8 = (ulonglong)(uint)piVar1[1];
      func_0x82c1cbc0(uVar8 + 0x5220);
      func_0x82c1cbc0(uVar8 + 0x524c);
      func_0x82c1cbc0(uVar8 + 0x5278);
      func_0x82e62020(lVar3 + 0x120);
      func_0x82e62310(lVar3 + 0xc0);
    }
  }
  iVar6 = *piVar1;
  local_ec = (undefined4)param_3;
  local_e4 = (int)param_4;
  FUN_82efcac0(auStack_110,&local_b0,0x20);
  (**(code **)(iVar6 + 0x194))
            (uVar2,param_2,CONCAT44(local_e0,uStack_dc),CONCAT44(local_d8,uStack_d4),
             CONCAT44(local_d0,uStack_cc),CONCAT44(local_c8,uStack_c4),CONCAT44(local_c0,uStack_bc),
             CONCAT44(local_b8,uStack_b4));
  return uVar2;
}

