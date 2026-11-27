// rea decompile_all
// name: FUN_82d2cf68
// address: 0x82d2cf68
// body: available
// range: 0x82d2cf68-0x82d2d0e3 inclusive
// range: 0x82d2d10c-0x82d2d213 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d2cf68(undefined8 param_1,undefined8 param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int *piVar4;
  undefined8 uVar3;
  int iVar5;
  undefined8 uVar6;
  undefined4 local_60;
  undefined1 auStack_5c [12];
  undefined *local_50 [20];
  
  piVar4 = (int *)FUN_82efc904();
  iVar5 = DAT_8344a8ac;
  if (piVar4[0x8e] == 1) {
    return;
  }
  if (DAT_8344a8ac == 0) {
    return;
  }
  uVar1 = *DAT_8344ad8c;
  func_0x82b29b88(DAT_8344a8ac,0x18);
  func_0x82b29c10(iVar5,0xffffffffffffffff);
  uVar3 = func_0x82b29fe8(iVar5,(ulonglong)uVar1 + 0x2424,0);
  func_0x82d0f530(piVar4[0x49],uVar3);
  func_0x82b29b88(iVar5,1);
  func_0x82b29c10(iVar5,0x687720ac);
  uVar3 = func_0x82b29cb0(iVar5,0x345f9332,0);
  func_0x82d0f530((ulonglong)(uint)piVar4[0x49] + 0xa8,uVar3);
  func_0x82b29b88(iVar5,0x18);
  func_0x82b29c10(iVar5,0xffffffffffffffff);
  uVar3 = func_0x82b29fe8(iVar5,(ulonglong)uVar1 + 0x24a4,0);
  func_0x82d0f530((ulonglong)(uint)piVar4[0x49] + 0x54,uVar3);
  uVar2 = *(undefined4 *)(piVar4[0x49] + 0x98);
  iVar5 = func_0x82c4e9d0(piVar4,0);
  func_0x82d2ce58(*(undefined4 *)(iVar5 + 0x24),2,uVar2);
  iVar5 = func_0x82c4e9d0(piVar4,0);
  func_0x82c4f718(local_50,*(undefined4 *)(iVar5 + 0x24),2,auStack_5c,&local_60,0,0);
  local_50[0] = &DAT_82000b80;
  uVar3 = 0;
  switch(local_60) {
  case 1:
    uVar6 = 0xffffffff8214ac78;
    break;
  case 2:
    uVar6 = 0xffffffff8214ac70;
    break;
  case 3:
    uVar6 = 0xffffffff8214ac68;
    break;
  case 4:
    uVar6 = 0xffffffff8214ac60;
    break;
  case 5:
    uVar6 = 0xffffffff8214ac58;
    break;
  case 6:
    uVar6 = 0xffffffff8214ac50;
    break;
  case 7:
    uVar6 = 0xffffffff8214ac48;
    break;
  case 8:
    uVar6 = 0xffffffff8214ac40;
    break;
  case 9:
    uVar6 = 0xffffffff8214ac38;
    break;
  case 10:
    uVar6 = 0xffffffff8214ac30;
    break;
  default:
    goto switchD_82d2d0e0_default;
  }
  (**(code **)(*piVar4 + 0x44))(0,piVar4,0xffffffffffffffff,uVar6,local_60,1,0);
switchD_82d2d0e0_default:
  FUN_827d26f8(DAT_833dfa84,0x388e8c70,3);
  piVar4[0x8f] = 0;
  piVar4[0x90] = 0;
  (**(code **)(*piVar4 + 0x44))
            (uVar3,piVar4,0xffffffffffffffff,0xffffffff8212c154,*(code **)(*piVar4 + 0x44),1,0);
  func_0x82b50450(piVar4,param_2);
  piVar4[0x8e] = 1;
  return;
}

