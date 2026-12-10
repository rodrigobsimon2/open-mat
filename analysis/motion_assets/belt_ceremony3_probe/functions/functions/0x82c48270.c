// rea decompile_all
// name: FUN_82c48270
// address: 0x82c48270
// body: available
// range: 0x82c48270-0x82c482c3 inclusive
// range: 0x82c482f4-0x82c48347 inclusive
// range: 0x82c48378-0x82c48483 inclusive
// range: 0x82c484ac-0x82c48777 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fe2ba02461b74a62f24140ac6efa9dae9546ff3271985f80a529fdc46f11b1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony3_probe/seeds.tsv (sha256 0ffff83ca71440801dcb31c7811f6b9fd7430c270f4df386006e64dec8708524: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82c48270(void)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  undefined8 uVar11;
  int local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  int local_c0 [48];
  
  uVar11 = FUN_82efc8d0();
  iVar3 = (int)((ulonglong)uVar11 >> 0x20);
  iVar9 = (int)uVar11;
  uVar8 = *(undefined4 *)(iVar3 + 0x14);
  uVar4 = func_0x8279c6c8();
  local_c8 = uVar4;
  func_0x8279d358(uVar8);
  switch(iVar9) {
  case 0:
  case 1:
  case 2:
  case 4:
  case 5:
  case 8:
  case 9:
  case 0xb:
    local_d0 = *(int *)(iVar3 + 0x1b4);
    break;
  case 3:
  case 6:
  case 7:
  case 10:
    local_d0 = *(int *)(iVar3 + 0x1b0);
    break;
  default:
    local_d0 = 0;
  }
  if (iVar9 == -1) {
switchD_82c48344_default:
    func_0x8279d358(uVar4);
    halt_baddata();
  }
  iVar7 = *(int *)(*(int *)(local_d0 + 4) + iVar9 * 4);
  switch(iVar9) {
  case 0:
    iVar9 = 0;
    if (*(short *)(iVar7 + 2) != 0) {
      do {
        func_0x8224a048(local_c0,iVar7,iVar9);
        local_cc = 0;
        uVar4 = func_0x8224ac40(iVar7,local_c0,&local_cc);
        bVar2 = local_c0[0] != 0x696e666f;
        iVar6 = (0x37 - (uint)bVar2) * 8;
        if (*(int *)(iVar6 + iVar3) != 0) {
          func_0x8279dfd0(*(int *)(iVar6 + iVar3),0);
        }
        *(undefined4 *)(iVar6 + iVar3) = 0;
        uVar4 = func_0x827a4c50(uVar4,local_cc,*(undefined4 *)(iVar3 + 0x14),
                                (uint)bVar2 * -8 + iVar3 + 0x1bc);
        iVar9 = iVar9 + 1;
        *(undefined4 *)(iVar6 + iVar3) = uVar4;
      } while (iVar9 < (int)(uint)*(ushort *)(iVar7 + 2));
    }
    iVar9 = 0;
    break;
  case 1:
  case 4:
  case 8:
    goto switchD_82c48344_caseD_1;
  case 2:
  case 5:
  case 9:
  case 0xb:
    iVar7 = -1;
    if (iVar9 == 2) {
      iVar7 = 1;
    }
    else if (iVar9 == 5) {
      iVar7 = 4;
    }
    else if (iVar9 == 9) {
      iVar7 = 8;
    }
    iVar6 = -1;
    switch(iVar9) {
    case 2:
      iVar6 = 1;
      break;
    case 5:
      iVar6 = 0;
      break;
    case 9:
      iVar6 = 3;
      break;
    case 0xb:
      iVar6 = 2;
    }
    iVar6 = (iVar6 + 0x9c) * 4;
    puVar5 = *(undefined4 **)(iVar6 + iVar3);
    if (puVar5 != (undefined4 *)0x0) {
      (**(code **)*puVar5)(puVar5,1);
    }
    *(undefined4 *)(iVar6 + iVar3) = 0;
    uVar4 = FUN_82c47dc0(iVar3,iVar9,iVar7);
    *(undefined4 *)(iVar6 + iVar3) = uVar4;
    func_0x8224cb68(local_d0,iVar9);
    if (iVar7 != -1) {
      func_0x82c45988(iVar3,iVar7);
      func_0x8224cb68();
      func_0x8279d358(local_c8);
      halt_baddata();
    }
    goto switchD_82c48344_caseD_1;
  case 3:
  case 6:
  case 7:
  case 10:
    iVar6 = 0;
    if (*(short *)(iVar7 + 2) != 0) {
      do {
        func_0x8224a048(local_c0,iVar7,iVar6);
        local_cc = 0;
        uVar4 = func_0x8224ac40(iVar7,local_c0,&local_cc);
        iVar10 = -1;
        if (local_c0[0] == 0x73736d64) {
          iVar10 = 1;
        }
        else if (local_c0[0] == 0x73676d64) {
          iVar10 = 2;
        }
        else if (local_c0[0] == 0x73626d64) {
          iVar10 = 3;
        }
        else if (local_c0[0] == 0x685f6d64) {
          iVar10 = 4;
        }
        else if (local_c0[0] == 0x68686d64) {
          iVar10 = 5;
        }
        else if (local_c0[0] == 0x68746d64) {
          iVar10 = 6;
        }
        else if (local_c0[0] == 0x7373686b) {
          iVar10 = 0xf;
        }
        else if (local_c0[0] == 0x7367686b) {
          iVar10 = 0x11;
        }
        else if (local_c0[0] == 0x7362686b) {
          iVar10 = 0x13;
        }
        else if (local_c0[0] == 0x73737968) {
          iVar10 = 0x10;
        }
        else if (local_c0[0] == 0x73677968) {
          iVar10 = 0x12;
        }
        else if (local_c0[0] == 0x73627968) {
          iVar10 = 0x14;
        }
        else if (local_c0[0] == 0x626c7461) {
          iVar10 = 0x15;
        }
        iVar1 = (iVar10 + 0x37) * 8;
        if (*(int *)(iVar1 + iVar3) != 0) {
          func_0x8279dfd0(*(int *)(iVar1 + iVar3),0);
        }
        *(undefined4 *)(iVar1 + iVar3) = 0;
        if ((iVar10 < 1) || ((6 < iVar10 && (iVar10 != 0x15)))) {
          uVar4 = func_0x82c467c8(iVar3,uVar4,local_cc,iVar10 * 8 + iVar3 + 0x1bc);
        }
        else {
          uVar4 = func_0x827a4c50(uVar4,local_cc,*(undefined4 *)(iVar3 + 0x14),
                                  iVar10 * 8 + iVar3 + 0x1bc);
        }
        iVar6 = iVar6 + 1;
        *(undefined4 *)(iVar1 + iVar3) = uVar4;
      } while (iVar6 < (int)(uint)*(ushort *)(iVar7 + 2));
    }
    break;
  default:
    goto switchD_82c48344_default;
  }
  func_0x8224cb68(local_d0,iVar9);
switchD_82c48344_caseD_1:
  func_0x8279d358(local_c8);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

