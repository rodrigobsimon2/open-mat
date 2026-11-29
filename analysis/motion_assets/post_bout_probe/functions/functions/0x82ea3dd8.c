// rea decompile_all
// name: FUN_82ea3dd8
// address: 0x82ea3dd8
// body: available
// range: 0x82ea3dd8-0x82ea4057 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b21e41d04f94749a2750c6046079a9464ca59d49eef6139c651980aa92508a9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/post_bout_probe/seeds.tsv (sha256 8c90072c7c0ecbdd42a4fff443ff845f1e91a2013ad99238a23c64350a42844c: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ea3dd8(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  int *piVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  int iVar6;
  char cVar7;
  ulonglong uVar5;
  undefined4 *puVar8;
  double dVar9;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  float local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 uStack_d0;
  int local_cc;
  undefined1 auStack_80 [128];
  
  uVar3 = FUN_82efc904();
  piVar2 = (int *)param_2;
  iVar6 = piVar2[1];
  local_118 = 0;
  local_120 = 0xffffffff;
  local_110 = 0.0;
  local_104 = 0;
  local_11c = 2;
  local_114 = 0xffffffff;
  local_10c = 0;
  local_108 = 0;
  local_100 = 8;
  local_fc = 1;
  local_f8 = 0;
  local_f4 = 0xffffffff;
  local_f0 = 0;
  local_ec = 0;
  local_e8 = 0;
  local_e4 = 0xffffffff;
  local_e0 = 0xffffffff;
  local_dc = 0xffffffff;
  local_d8 = 0;
  local_d4 = 0;
  FUN_82efcac0(&uStack_d0,(ulonglong)*(uint *)(iVar6 + 0x6ee4) + 0x330,0x50);
  if (local_cc == 3) {
    uVar4 = func_0x82b9c7e8(iVar6,&uStack_d0);
    iVar6 = func_0x82b97330(iVar6,uVar4);
  }
  else {
    uVar4 = func_0x82b994e8();
    iVar6 = func_0x82b99578(iVar6,uVar4);
  }
  if (iVar6 != 0) {
    if (((((*(short *)(iVar6 + 10) == 0x25e) || (*(short *)(iVar6 + 10) == 0x26e)) ||
         (*(short *)(iVar6 + 2) == 8)) ||
        ((*(short *)(iVar6 + 2) == 9 || (sVar1 = *(short *)(iVar6 + 6), sVar1 == 0x192)))) ||
       ((sVar1 == 0x19e || (sVar1 == 0x19f)))) {
      puVar8 = &uStack_d0;
      goto LAB_82ea4040;
    }
    if (*(short *)(iVar6 + 8) == 0x515) {
      iVar6 = (**(code **)(*(int *)piVar2[1] + 0xbc))();
      if ((iVar6 < 0) || (9 < iVar6)) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
      }
      if (*(int *)(piVar2[1] + 0x39d0) == 1) {
        (**(code **)(*piVar2 + 0xd8))(param_2);
LAB_82ea3f70:
        uVar4 = 0x388;
      }
      else {
        if (*(int *)(piVar2[1] + 0x39d0) != 2) goto LAB_82ea3f80;
        if (*(int *)(iVar6 + 0x39dc) == -1) {
          uVar5 = func_0x82ecf7e8(0xe,0);
          if ((uVar5 & 1) == 0) {
            *(undefined4 *)(piVar2[1] + 0x39dc) = 1;
            *(undefined4 *)(iVar6 + 0x39dc) = 0;
          }
          else {
            *(undefined4 *)(piVar2[1] + 0x39dc) = 0;
            *(undefined4 *)(iVar6 + 0x39dc) = 1;
          }
        }
        *(undefined4 *)(piVar2[1] + 0x39d4) = 0;
        if ((*(int *)(piVar2[1] + 0xefc) != 0) || (*(int *)(iVar6 + 0xefc) == 0)) goto LAB_82ea3f70;
        uVar4 = entry(piVar2[1],1);
      }
      func_0x82b7fe00(auStack_80,&local_120,uVar4);
    }
LAB_82ea3f80:
    cVar7 = func_0x82904660(&local_120);
    if (cVar7 != '\0') {
      dVar9 = (double)func_0x82ea2af8(piVar2[1]);
      local_110 = (float)dVar9;
      local_108 = (**(code **)(*(int *)piVar2[1] + 0x180))();
    }
  }
  puVar8 = &local_120;
LAB_82ea4040:
  FUN_82efcac0(uVar3,puVar8,0x50);
  return uVar3;
}

