// rea decompile_all
// name: FUN_82989028
// address: 0x82989028
// body: available
// range: 0x82989028-0x82989783 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c6023ff5a46cd675a683fd352498707fb03b636b9ce5aad8a4477587d5b9f948
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_consumer_probe/seeds.tsv (sha256 7bd02bb7e0aaa661110bdd400dac6993111408b93c5b834a4c80f5be1644733a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82989028(void)

{
  byte bVar1;
  int iVar2;
  code *pcVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  
  piVar6 = (int *)FUN_82efc908();
  iVar2 = *(int *)(piVar6[4] + 0x8c);
  bVar1 = *(byte *)(iVar2 + 8);
  uVar8 = 0;
  piVar6[0x35] = (uint)bVar1;
  piVar6[0x36] = (uint)*(byte *)(iVar2 + 9);
  pcVar3 = *(code **)(*piVar6 + 0x78);
  if (bVar1 != 0) {
    uVar7 = 0xffffffff82105fb8;
  }
  else {
    uVar7 = 0xffffffff82105fc4;
  }
  piVar6[0x39] = (uint)(bVar1 == 0);
  (*pcVar3)(0,piVar6,uVar7,pcVar3,1,0);
  iVar2 = piVar6[0x35];
  if (piVar6[0x35] < piVar6[0x36]) {
    iVar2 = piVar6[0x36];
  }
  if (iVar2 - 1U < 7) {
    if (iVar2 == 2) {
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f94);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f8c,*piVar6,1,0);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f84);
      uVar7 = 0xffffffff82105f78;
    }
    else if (iVar2 == 3) {
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f70);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f68,*piVar6,1,0);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f84);
      uVar7 = 0xffffffff82105f5c;
    }
    else if (iVar2 == 4) {
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f54);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f4c,*piVar6,1,0);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f84);
      uVar7 = 0xffffffff82105f40;
    }
    else if (iVar2 == 5) {
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f38);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f30,*piVar6,1,0);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f28);
      uVar7 = 0xffffffff82105f1c;
    }
    else if (iVar2 == 6) {
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f14);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f0c,*piVar6,1,0);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f28);
      uVar7 = 0xffffffff82105f00;
    }
    else if (iVar2 == 1) {
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff820fdc24);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105fb0,*piVar6,1,0);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105fa8);
      uVar7 = 0xffffffff82105f9c;
    }
    else {
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105ef8);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105ef0,*piVar6,1,0);
      (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,0xffffffff82105f28);
      uVar7 = 0xffffffff82105ee4;
    }
    (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,uVar7,*piVar6,1,0);
  }
  if (piVar6[0x39] == 0) {
    func_0x82aa3858(piVar6,piVar6[0x37]);
    uVar4 = piVar6[0x38];
    if (6 < uVar4) goto LAB_829895e8;
    if (uVar4 == 1) {
      uVar7 = 0xffffffff8201091c;
    }
    else if (uVar4 == 2) {
      uVar7 = 0xffffffff820108e4;
    }
    else if (uVar4 == 3) {
      uVar7 = 0xffffffff820108ac;
    }
    else if (uVar4 == 4) {
      uVar7 = 0xffffffff82010874;
    }
    else if (uVar4 == 5) {
      uVar7 = 0xffffffff82105ea4;
    }
    else if (uVar4 == 0) {
      uVar7 = 0xffffffff82010954;
    }
    else {
      uVar7 = 0xffffffff82105e9c;
    }
  }
  else {
    if (piVar6[0x39] != 1) goto LAB_829895e8;
    func_0x82aa3650(piVar6,piVar6[0x38]);
    uVar4 = piVar6[0x37];
    if (6 < uVar4) goto LAB_829895e8;
    if (uVar4 == 1) {
      uVar7 = 0xffffffff82105ed4;
    }
    else if (uVar4 == 2) {
      uVar7 = 0xffffffff82105ecc;
    }
    else if (uVar4 == 3) {
      uVar7 = 0xffffffff82105ec4;
    }
    else if (uVar4 == 4) {
      uVar7 = 0xffffffff82105ebc;
    }
    else if (uVar4 == 5) {
      uVar7 = 0xffffffff82105eb4;
    }
    else if (uVar4 == 0) {
      uVar7 = 0xffffffff82105edc;
    }
    else {
      uVar7 = 0xffffffff82105eac;
    }
  }
  (**(code **)(*piVar6 + 0x78))(uVar8,piVar6,uVar7);
LAB_829895e8:
  iVar2 = DAT_8344a8ac;
  if (DAT_8344a8ac != 0) {
    func_0x82b29b88(DAT_8344a8ac,1);
    func_0x82b29c10(iVar2,0x617715d0);
    if ((piVar6[0x39] != 1) && (piVar6[0x39] == 0)) {
      iVar5 = *piVar6;
      uVar8 = func_0x82b29fe8(iVar2,0xffffffff82106130,0);
      (**(code **)(iVar5 + 0x7c))(piVar6,0x1c,uVar8);
      iVar5 = *piVar6;
      uVar8 = func_0x82b29fe8(iVar2,0xffffffff82106128,0);
      (**(code **)(iVar5 + 0x7c))(piVar6,0xe,uVar8);
      iVar5 = *piVar6;
      uVar8 = func_0x82b29fe8(iVar2,0xffffffff82106128,0);
      (**(code **)(iVar5 + 0x7c))(piVar6,0xf,uVar8);
      iVar5 = *piVar6;
      uVar8 = func_0x82b29fe8(iVar2,0xffffffff82106120,0);
      (**(code **)(iVar5 + 0x7c))(piVar6,0x10,uVar8);
      iVar5 = *piVar6;
      uVar8 = func_0x82b29fe8(iVar2,0xffffffff82106120,0);
      (**(code **)(iVar5 + 0x7c))(piVar6,0x11,uVar8);
      iVar5 = *piVar6;
      uVar8 = func_0x82b29fe8(iVar2,0xffffffff82106118,0);
      (**(code **)(iVar5 + 0x7c))(piVar6,0x12,uVar8);
      iVar5 = *piVar6;
      uVar8 = func_0x82b29fe8(iVar2,0xffffffff82106118,0);
      (**(code **)(iVar5 + 0x7c))(piVar6,0x13,uVar8);
    }
  }
  return;
}

