// rea decompile_all
// name: FUN_82c47558
// address: 0x82c47558
// body: available
// range: 0x82c47558-0x82c47793 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fe2ba02461b74a62f24140ac6efa9dae9546ff3271985f80a529fdc46f11b1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony3_probe/seeds.tsv (sha256 0ffff83ca71440801dcb31c7811f6b9fd7430c270f4df386006e64dec8708524: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82c47558(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  uint uVar6;
  char *pcVar7;
  undefined4 uVar8;
  undefined8 uVar9;
  undefined1 auStack_80 [128];
  
  uVar9 = FUN_82efc900();
  piVar2 = (int *)((ulonglong)uVar9 >> 0x20);
  iVar3 = (**(code **)(*piVar2 + 0x10))();
  if (iVar3 == 0) {
    halt_baddata();
  }
  if (piVar2[7] == (uint)uVar9) {
    halt_baddata();
  }
  piVar2[5] = param_3;
  piVar2[6] = param_4;
  uVar4 = func_0x8279c6c8();
  func_0x8279d358(param_3);
  uVar6 = (uint)uVar9 & 0x1f | piVar2[7];
  piVar2[7] = uVar6;
  if (uVar6 == 0) {
LAB_82c475c8:
    func_0x8279d358(uVar4);
  }
  else {
    if (*(int *)(*(int *)piVar2[1] + 0x340) == 0) {
      piVar2[7] = 0;
      func_0x8279d358(uVar4);
      halt_baddata();
    }
    iVar3 = *(int *)(*(int *)piVar2[1] + 0x18) / 100;
    bVar1 = false;
    if ((0x513 < iVar3) && (iVar3 < 0x564)) {
      bVar1 = true;
      iVar3 = func_0x82c47378(piVar2 + 0xa5);
      if (iVar3 == 0) goto LAB_82c475c8;
    }
    if (piVar2[0x6d] == 0) {
      pcVar7 = "chara/figacce.mpc";
      if (bVar1) {
        FUN_82efe788(auStack_80,"DLC_figacce_%03d.mpc",*(undefined4 *)(*(int *)piVar2[1] + 0x1c));
        pcVar7 = (char *)func_0x82c46378(piVar2 + 0xa5,auStack_80);
      }
      iVar3 = func_0x82220188(0x5c);
      if (iVar3 == 0) {
        iVar3 = 0;
      }
      else {
        iVar3 = func_0x8224cfc0(iVar3,0xc,pcVar7,0,0x15);
      }
      piVar2[0x6d] = iVar3;
      func_0x8224ca08();
    }
    if (piVar2[0x6c] == 0) {
      puVar5 = auStack_80;
      uVar8 = *(undefined4 *)(*(int *)piVar2[1] + 0x1c);
      FUN_82efe788(auStack_80,"chara/%03d/%03d_acce.mpc",uVar8,uVar8);
      if (piVar2[0xa5] != -1) {
        FUN_82efe788(auStack_80,"chara_%03d_acce.mpc",uVar8);
        puVar5 = (undefined1 *)func_0x82c46378(piVar2 + 0xa5,auStack_80);
      }
      iVar3 = func_0x82220188(0x5c);
      if (iVar3 == 0) {
        iVar3 = 0;
      }
      else {
        iVar3 = func_0x8224cfc0(iVar3,0xc,puVar5,0,0x15);
      }
      piVar2[0x6c] = iVar3;
      func_0x8224c9a8(iVar3,*(undefined4 *)(*(int *)piVar2[1] + 0x340),4,puVar5);
    }
    piVar2[0xb] = 0;
    piVar2[10] = 0;
    piVar2[8] = 0;
    piVar2[9] = 0;
    func_0x8279d358(uVar4);
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

