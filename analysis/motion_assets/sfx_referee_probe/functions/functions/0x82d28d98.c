// rea decompile_all
// name: FUN_82d28d98
// address: 0x82d28d98
// body: available
// range: 0x82d28d98-0x82d28ec3 inclusive
// range: 0x82d28eec-0x82d28fbb inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d28d98(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  uint uVar2;
  int *piVar4;
  undefined8 uVar3;
  short *psVar5;
  int iVar6;
  
  piVar4 = (int *)FUN_82efc908();
  iVar6 = DAT_8344a8ac;
  if (piVar4[0x8e] == 1) {
    return;
  }
  if (DAT_8344a8ac == 0) {
    return;
  }
  func_0x82b29b88(DAT_8344a8ac,5);
  uVar2 = *DAT_8344ad8c;
  uVar3 = func_0x82b29fe8(iVar6,(ulonglong)uVar2 + 0x2424,0);
  func_0x82d0f530(piVar4[0x49],uVar3);
  psVar5 = (short *)func_0x82b29fe8(iVar6,(ulonglong)uVar2 + 0x24a4,0);
  func_0x82d0f530((ulonglong)(uint)piVar4[0x49] + 0x54,psVar5);
  func_0x82b29b88(iVar6,1);
  func_0x82b29c10(iVar6,0x687720ac);
  uVar3 = func_0x82b29cb0(iVar6,0x345f9332,0);
  func_0x82d0f530((ulonglong)(uint)piVar4[0x49] + 0xa8,uVar3);
  iVar6 = 1;
  if (psVar5 == (short *)0x0) {
    iVar6 = 1;
  }
  else {
    sVar1 = *psVar5;
    while (sVar1 != 0) {
      if (sVar1 == 10) {
        iVar6 = iVar6 + 1;
      }
      psVar5 = psVar5 + 1;
      sVar1 = *psVar5;
    }
  }
  switch(iVar6) {
  case 1:
    uVar3 = 0xffffffff8214ac78;
    break;
  case 2:
    uVar3 = 0xffffffff8214ac70;
    break;
  case 3:
    uVar3 = 0xffffffff8214ac68;
    break;
  case 4:
    uVar3 = 0xffffffff8214ac60;
    break;
  case 5:
    uVar3 = 0xffffffff8214ac58;
    break;
  case 6:
    uVar3 = 0xffffffff8214ac50;
    break;
  case 7:
    uVar3 = 0xffffffff8214ac48;
    break;
  case 8:
    uVar3 = 0xffffffff8214ac40;
    break;
  case 9:
    uVar3 = 0xffffffff8214ac38;
    break;
  case 10:
    uVar3 = 0xffffffff8214ac30;
    break;
  default:
    goto switchD_82d28ec0_default;
  }
  (**(code **)(*piVar4 + 0x44))(0,piVar4,0xffffffffffffffff,uVar3,*(code **)(*piVar4 + 0x44),1,0);
switchD_82d28ec0_default:
  FUN_827d26f8(DAT_833dfa84,0x388e8c70,3);
  func_0x82b50450(piVar4,param_2);
  piVar4[0x8e] = 1;
  return;
}

