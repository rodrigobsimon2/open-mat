// rea decompile_all
// name: FUN_82aa3b48
// address: 0x82aa3b48
// body: available
// range: 0x82aa3b48-0x82aa41d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c6023ff5a46cd675a683fd352498707fb03b636b9ce5aad8a4477587d5b9f948
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_consumer_probe/seeds.tsv (sha256 7bd02bb7e0aaa661110bdd400dac6993111408b93c5b834a4c80f5be1644733a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82aa3b48(void)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  undefined8 uVar5;
  code *pcVar6;
  undefined8 uVar7;
  
  piVar4 = (int *)FUN_82efc90c();
  func_0x828f77f0();
  uVar5 = 0xffffffff82125e58;
  piVar4[0x23] = 0;
  iVar2 = *(int *)(piVar4[4] + 0x8c);
  bVar1 = *(byte *)(iVar2 + 8);
  piVar4[0x35] = (uint)bVar1;
  piVar4[0x36] = (uint)*(byte *)(iVar2 + 9);
  uVar7 = 0;
  if (bVar1 == 0) {
    piVar4[0x39] = 1;
    pcVar6 = *(code **)(*piVar4 + 0x78);
  }
  else {
    uVar5 = 0xffffffff82125e50;
    piVar4[0x39] = 0;
    pcVar6 = *(code **)(*piVar4 + 0x78);
  }
  (*pcVar6)(0,piVar4,uVar5);
  if ((piVar4[0x35] < 1) || (piVar4[0x36] < 1)) {
    if (piVar4[0x36] < 1) {
      uVar5 = 0xffffffff82125e30;
    }
    else {
      uVar5 = 0xffffffff82125e38;
    }
  }
  else {
    uVar5 = 0xffffffff82125e44;
  }
  (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,uVar5);
  iVar2 = piVar4[0x35];
  if (piVar4[0x35] < piVar4[0x36]) {
    iVar2 = piVar4[0x36];
  }
  if (iVar2 - 1U < 7) {
    if (iVar2 == 2) {
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f94);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f8c,*piVar4,1,0);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f84);
      uVar5 = 0xffffffff82105f78;
    }
    else if (iVar2 == 3) {
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f70);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f68,*piVar4,1,0);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f84);
      uVar5 = 0xffffffff82105f5c;
    }
    else if (iVar2 == 4) {
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f54);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f4c,*piVar4,1,0);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f84);
      uVar5 = 0xffffffff82105f40;
    }
    else if (iVar2 == 5) {
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f38);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f30,*piVar4,1,0);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f28);
      uVar5 = 0xffffffff82105f1c;
    }
    else if (iVar2 == 6) {
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f14);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f0c,*piVar4,1,0);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f28);
      uVar5 = 0xffffffff82105f00;
    }
    else if (iVar2 == 1) {
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff820fdc24);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105fb0,*piVar4,1,0);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105fa8);
      uVar5 = 0xffffffff82105f9c;
    }
    else {
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105ef8);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105ef0,*piVar4,1,0);
      (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82105f28);
      uVar5 = 0xffffffff82105ee4;
    }
    (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,uVar5,*piVar4,1,0);
  }
  if (piVar4[0x39] == 0) {
    (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82125e50);
    func_0x82aa3858(piVar4,piVar4[0x37]);
    uVar3 = piVar4[0x38];
    if (6 < uVar3) {
      return;
    }
    if (uVar3 == 1) {
      uVar5 = 0xffffffff8201091c;
    }
    else if (uVar3 == 2) {
      uVar5 = 0xffffffff820108e4;
    }
    else if (uVar3 == 3) {
      uVar5 = 0xffffffff820108ac;
    }
    else if (uVar3 == 4) {
      uVar5 = 0xffffffff82010874;
    }
    else if (uVar3 == 5) {
      uVar5 = 0xffffffff82105ea4;
    }
    else if (uVar3 == 0) {
      uVar5 = 0xffffffff82010954;
    }
    else {
      uVar5 = 0xffffffff82105e9c;
    }
  }
  else {
    if (piVar4[0x39] != 1) {
      return;
    }
    (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,0xffffffff82125e58);
    uVar3 = piVar4[0x37];
    if (6 < uVar3) {
      return;
    }
    if (uVar3 == 1) {
      uVar5 = 0xffffffff82105ed4;
    }
    else if (uVar3 == 2) {
      uVar5 = 0xffffffff82105ecc;
    }
    else if (uVar3 == 3) {
      uVar5 = 0xffffffff82105ec4;
    }
    else if (uVar3 == 4) {
      uVar5 = 0xffffffff82105ebc;
    }
    else if (uVar3 == 5) {
      uVar5 = 0xffffffff82105eb4;
    }
    else if (uVar3 == 0) {
      uVar5 = 0xffffffff82105edc;
    }
    else {
      uVar5 = 0xffffffff82105eac;
    }
  }
  (**(code **)(*piVar4 + 0x78))(uVar7,piVar4,uVar5);
  return;
}

