// rea decompile_all
// name: entry
// address: 0x82986b28
// body: available
// range: 0x82986b28-0x82987107 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c6023ff5a46cd675a683fd352498707fb03b636b9ce5aad8a4477587d5b9f948
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_consumer_probe/seeds.tsv (sha256 7bd02bb7e0aaa661110bdd400dac6993111408b93c5b834a4c80f5be1644733a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(int *param_1)

{
  int iVar1;
  code *pcVar2;
  uint uVar3;
  undefined8 uVar4;
  int iVar5;
  undefined8 uVar6;
  
  iVar1 = *(int *)(param_1[4] + 0x8c);
  iVar5 = *(byte *)(iVar1 + 8) + 1;
  param_1[0x35] = iVar5;
  param_1[0x36] = (uint)*(byte *)(iVar1 + 9);
  pcVar2 = *(code **)(*param_1 + 0x78);
  uVar6 = 0;
  if (iVar5 != 0) {
    uVar4 = 0xffffffff82105fb8;
  }
  else {
    uVar4 = 0xffffffff82105fc4;
  }
  param_1[0x39] = (uint)(iVar5 == 0);
  (*pcVar2)(0,param_1,uVar4,pcVar2,1,0);
  iVar1 = param_1[0x35];
  if (param_1[0x35] < param_1[0x36]) {
    iVar1 = param_1[0x36];
  }
  if (iVar1 - 1U < 7) {
    if (iVar1 == 2) {
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f94);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f8c,*param_1,1,0);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f84);
      uVar4 = 0xffffffff82105f78;
    }
    else if (iVar1 == 3) {
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f70);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f68,*param_1,1,0);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f84);
      uVar4 = 0xffffffff82105f5c;
    }
    else if (iVar1 == 4) {
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f54);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f4c,*param_1,1,0);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f84);
      uVar4 = 0xffffffff82105f40;
    }
    else if (iVar1 == 5) {
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f38);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f30,*param_1,1,0);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f28);
      uVar4 = 0xffffffff82105f1c;
    }
    else if (iVar1 == 6) {
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f14);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f0c,*param_1,1,0);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f28);
      uVar4 = 0xffffffff82105f00;
    }
    else if (iVar1 == 1) {
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff820fdc24);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105fb0,*param_1,1,0);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105fa8);
      uVar4 = 0xffffffff82105f9c;
    }
    else {
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105ef8);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105ef0,*param_1,1,0);
      (**(code **)(*param_1 + 0x78))(uVar6,param_1,0xffffffff82105f28);
      uVar4 = 0xffffffff82105ee4;
    }
    (**(code **)(*param_1 + 0x78))(uVar6,param_1,uVar4,*param_1,1,0);
  }
  if (param_1[0x39] == 0) {
    func_0x82aa3858(param_1,param_1[0x37]);
    uVar3 = param_1[0x38];
    if (6 < uVar3) {
      return;
    }
    if (uVar3 == 1) {
      uVar4 = 0xffffffff8201091c;
    }
    else if (uVar3 == 2) {
      uVar4 = 0xffffffff820108e4;
    }
    else if (uVar3 == 3) {
      uVar4 = 0xffffffff820108ac;
    }
    else if (uVar3 == 4) {
      uVar4 = 0xffffffff82010874;
    }
    else if (uVar3 == 5) {
      uVar4 = 0xffffffff82105ea4;
    }
    else if (uVar3 == 0) {
      uVar4 = 0xffffffff82010954;
    }
    else {
      uVar4 = 0xffffffff82105e9c;
    }
  }
  else {
    if (param_1[0x39] != 1) {
      return;
    }
    func_0x82aa3650(param_1,param_1[0x38]);
    uVar3 = param_1[0x37];
    if (6 < uVar3) {
      return;
    }
    if (uVar3 == 1) {
      uVar4 = 0xffffffff82105ed4;
    }
    else if (uVar3 == 2) {
      uVar4 = 0xffffffff82105ecc;
    }
    else if (uVar3 == 3) {
      uVar4 = 0xffffffff82105ec4;
    }
    else if (uVar3 == 4) {
      uVar4 = 0xffffffff82105ebc;
    }
    else if (uVar3 == 5) {
      uVar4 = 0xffffffff82105eb4;
    }
    else if (uVar3 == 0) {
      uVar4 = 0xffffffff82105edc;
    }
    else {
      uVar4 = 0xffffffff82105eac;
    }
  }
  (**(code **)(*param_1 + 0x78))(uVar6,param_1,uVar4);
  return;
}

