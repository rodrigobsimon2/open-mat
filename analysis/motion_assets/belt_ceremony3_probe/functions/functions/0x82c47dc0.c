// rea decompile_all
// name: FUN_82c47dc0
// address: 0x82c47dc0
// body: available
// range: 0x82c47dc0-0x82c47e33 inclusive
// range: 0x82c47e64-0x82c48197 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fe2ba02461b74a62f24140ac6efa9dae9546ff3271985f80a529fdc46f11b1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony3_probe/seeds.tsv (sha256 0ffff83ca71440801dcb31c7811f6b9fd7430c270f4df386006e64dec8708524: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82c47dc0(undefined4 param_1,undefined4 param_2,int param_3)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  char *pcVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined8 uVar13;
  undefined4 local_c0 [2];
  int local_b8 [6];
  undefined1 auStack_a0 [32];
  char local_80 [128];
  
  uVar13 = FUN_82efc8f0();
  iVar10 = (int)((ulonglong)uVar13 >> 0x20);
  iVar11 = (int)uVar13;
  uVar9 = *(undefined4 *)(iVar10 + 0x14);
  uVar2 = func_0x8279c6c8();
  func_0x8279d358(uVar9);
  iVar7 = *(int *)(iVar10 + 0x18);
  if (iVar7 == -1) {
    iVar7 = 0x15;
  }
  iVar3 = 0;
  uVar6 = (uint)(param_3 == -1);
  switch(iVar11) {
  case 0:
  case 1:
  case 2:
  case 4:
  case 5:
  case 8:
  case 9:
  case 0xb:
    iVar5 = *(int *)(iVar10 + 0x1b4);
    break;
  case 3:
  case 6:
  case 7:
  case 10:
    iVar5 = *(int *)(iVar10 + 0x1b0);
    break;
  default:
    iVar5 = 0;
  }
  if (uVar6 == 0) {
    iVar3 = func_0x82c45988(iVar10,param_3);
  }
  if (iVar11 == -1) {
    local_b8[0] = 0;
  }
  else {
    local_b8[0] = *(int *)(*(int *)(iVar5 + 4) + iVar11 * 4);
  }
  if (uVar6 == 0) {
    if (param_3 == -1) {
      local_b8[1] = 0;
    }
    else {
      local_b8[1] = *(int *)(*(int *)(iVar3 + 4) + param_3 * 4);
    }
  }
  iVar10 = 2;
  if (uVar6 != 0) {
    iVar10 = 1;
  }
  local_b8[3] = 0;
  local_b8[4] = 1;
  local_b8[2] = (int)*(ushort *)(local_b8[0] + 2);
  if (uVar6 == 0) {
    local_b8[2] = (uint)*(ushort *)(local_b8[1] + 2) + local_b8[2];
  }
  uVar9 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  iVar3 = func_0x8279d3b0();
  func_0x8279c6c8();
  func_0x8279c748(1);
  iVar11 = local_b8[2] << 5;
  if (0x7ffffff < (uint)local_b8[2]) {
    iVar11 = -1;
  }
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    local_b8[5] = func_0x8279dd90(iVar11 + 0xfU >> 4,2);
  }
  else {
    local_b8[5] = func_0x8279cf88(iVar11);
  }
  FUN_82efca20(local_b8[5],0,local_b8[2] << 5);
  func_0x8279c748(iVar3 == 0);
  func_0x8279d358(uVar9);
  iVar11 = 0;
  if (iVar10 != 0) {
    piVar4 = local_b8;
    do {
      iVar3 = *piVar4;
      iVar5 = 0;
      if (*(short *)(iVar3 + 2) != 0) {
        iVar12 = iVar11 << 5;
        do {
          func_0x8224a048(local_80,iVar3,iVar5);
          pcVar8 = local_80;
          cVar1 = local_80[0];
          for (uVar6 = 0;
              (((cVar1 != '\0' && (pcVar8 < local_80 + 0x20)) && (*pcVar8 != '.')) && (uVar6 < 0x10)
              ); uVar6 = uVar6 + 1) {
            *(char *)(iVar12 + uVar6 + local_b8[5]) = *pcVar8;
            pcVar8 = pcVar8 + 1;
            cVar1 = *pcVar8;
          }
          cVar1 = *pcVar8;
          for (uVar6 = 0; ((cVar1 != '\0' && (pcVar8 < local_80 + 0x20)) && (uVar6 < 4));
              uVar6 = uVar6 + 1) {
            *(char *)(iVar12 + uVar6 + local_b8[5] + 0x10) = cVar1;
            pcVar8 = pcVar8 + 1;
            cVar1 = *pcVar8;
          }
          local_c0[0] = 0;
          uVar9 = func_0x8224ac40(iVar3,local_80,local_c0);
          iVar5 = iVar5 + 1;
          local_b8[4] = 1;
          iVar11 = iVar11 + 1;
          *(undefined4 *)(iVar12 + local_b8[5] + 0x14) = local_c0[0];
          *(undefined4 *)(iVar12 + local_b8[5] + 0x18) = uVar9;
          iVar12 = iVar12 + 0x20;
        } while (iVar5 < (int)(uint)*(ushort *)(iVar3 + 2));
      }
      iVar10 = iVar10 + -1;
      piVar4 = piVar4 + 1;
    } while (iVar10 != 0);
  }
  func_0x827a8198(auStack_a0,local_b8 + 2,0);
  iVar10 = func_0x8279d3b0();
  if (iVar10 == 0) {
    piVar4 = (int *)func_0x8279dd90(4,1);
  }
  else {
    piVar4 = (int *)func_0x8279cf88(0x34);
  }
  if (piVar4 == (int *)0x0) {
    piVar4 = (int *)0x0;
  }
  else {
    func_0x82757d48();
    *piVar4 = (int)&DAT_820e8564;
  }
  piVar4[6] = iVar7;
  (**(code **)(*piVar4 + 4))(piVar4,auStack_a0,0,0,0,0);
  if (local_b8[5] != 0) {
    func_0x8279dfd0(local_b8[5],2);
  }
  local_b8[5] = 0;
  func_0x827a8250(auStack_a0);
  func_0x8279d358(uVar2);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

