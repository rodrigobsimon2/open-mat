// rea decompile_all
// name: FUN_82ea4da8
// address: 0x82ea4da8
// body: available
// range: 0x82ea4da8-0x82ea4f7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b21e41d04f94749a2750c6046079a9464ca59d49eef6139c651980aa92508a9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/post_bout_probe/seeds.tsv (sha256 8c90072c7c0ecbdd42a4fff443ff845f1e91a2013ad99238a23c64350a42844c: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82ea4da8(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar2;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined1 auStack_70 [112];
  
  puVar3 = (undefined4 *)FUN_82efc90c();
  piVar1 = (int *)param_2;
  if ((*(int *)(piVar1[1] + 0x2fec) < 3) &&
     (iVar4 = (**(code **)(*piVar1 + 0xfc))(param_2), iVar4 != 0)) {
    iVar4 = 0;
    local_c0 = 0;
    local_bc = 0;
    local_b0 = 0;
    local_b8 = 0;
    local_a4 = 0;
    local_b4 = 0xffffffff;
    local_ac = 0;
    local_a8 = 0;
    local_a0 = 8;
    local_9c = 1;
    local_98 = 0;
    local_94 = 0xffffffff;
    local_90 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0xffffffff;
    local_80 = 0xffffffff;
    local_7c = 0xffffffff;
    local_78 = 0;
    local_74 = 0;
    iVar5 = (**(code **)(*(int *)piVar1[1] + 0xbc))();
    if ((-1 < iVar5) && (iVar5 < 10)) {
      iVar4 = *(int *)((iVar5 + 0x5f) * 4 + DAT_83574a08);
    }
    iVar5 = piVar1[1];
    if ((*(int *)(iVar5 + 0xefc) == 0) && (*(int *)(iVar4 + 0xefc) != 0)) {
      uVar2 = entry(iVar5,1);
    }
    else {
      uVar2 = func_0x82b9e800(iVar5,1);
    }
    func_0x82b7fe00(auStack_70,&local_c0,uVar2);
    local_a8 = (**(code **)(*(int *)piVar1[1] + 0x180))();
    *(undefined4 *)(piVar1[1] + 0x2fec) = 3;
    FUN_82efcac0(puVar3,&local_c0,0x50);
    return puVar3;
  }
  puVar3[0x13] = 0;
  puVar3[0x12] = 0;
  puVar3[7] = 0;
  puVar3[0x11] = 0xffffffff;
  puVar3[4] = 0;
  puVar3[0x10] = 0xffffffff;
  puVar3[0xf] = 0xffffffff;
  puVar3[0xe] = 0;
  puVar3[0xd] = 0;
  puVar3[0xc] = 0;
  puVar3[0xb] = 0xffffffff;
  puVar3[10] = 0;
  puVar3[9] = 1;
  puVar3[8] = 8;
  puVar3[6] = 0;
  puVar3[5] = 0;
  puVar3[3] = 0xffffffff;
  puVar3[1] = 2;
  *puVar3 = 0xffffffff;
  puVar3[2] = 0;
  return puVar3;
}

