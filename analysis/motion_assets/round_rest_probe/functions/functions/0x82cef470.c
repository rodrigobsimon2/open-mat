// rea decompile_all
// name: FUN_82cef470
// address: 0x82cef470
// body: available
// range: 0x82cef470-0x82cef4db inclusive
// range: 0x82cef53c-0x82cef76b inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cef768 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cef470(void)

{
  ushort uVar1;
  bool bVar2;
  int *piVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar3;
  int iVar8;
  uint local_3430 [5];
  undefined4 local_341c;
  undefined1 auStack_3410 [13328];
  
  piVar4 = (int *)FUN_82efc8e4();
  if ((DAT_83574a00 == 0) || (*piVar4 == 0)) goto switchD_82cef4d8_caseD_1;
  iVar8 = 0x3d;
  uVar5 = func_0x82ee8980();
  switch((uVar5 & 0xff) - 3) {
  case 0:
    bVar2 = true;
    FUN_82cec200(piVar4);
    iVar8 = 2;
    break;
  default:
    goto switchD_82cef4d8_caseD_1;
  case 3:
    bVar2 = true;
    FUN_82ce9e68(piVar4);
    break;
  case 4:
    bVar2 = true;
    FUN_82ce9f20(piVar4);
    break;
  case 5:
    iVar6 = func_0x8231ff68(DAT_8335d5b8);
    goto LAB_82cef5b8;
  case 6:
    bVar2 = false;
    break;
  case 7:
    bVar2 = true;
    break;
  case 8:
  case 9:
  case 10:
    bVar2 = true;
    iVar8 = 2;
    break;
  case 0x17:
    iVar6 = func_0x82336428(DAT_8335e080);
LAB_82cef5b8:
    iVar8 = 2;
    bVar2 = true;
    if (iVar6 != 0) {
      iVar8 = 0x3d;
    }
  }
  iVar7 = func_0x829f68d8();
  iVar6 = DAT_834501cc;
  if ((((iVar7 != 0) && (DAT_835338b0 != 0)) && (uVar3 = func_0x82e37f00(), 0 < (int)uVar3)) &&
     (iVar6 != 0)) {
    func_0x82c55678(iVar6,uVar3);
  }
  local_3430[0] = 0;
  local_3430[1] = 0;
  local_3430[2] = 0xffffffff;
  iVar6 = 0;
  local_3430[3] = 0xffffffff;
  do {
    iVar7 = (&DAT_83541fe4)[iVar6 * 0x143a];
    local_3430[iVar6 + 4] = 0;
    if (-1 < iVar7) {
      iVar7 = (int)(&DAT_83541fe0)[iVar6 * 0x143a] / 100;
      if ((iVar7 < 0x4b0) || (0x4d7 < iVar7)) {
        if ((0x56d < iVar7) && ((iVar7 < 0x570 && (iVar7 = func_0x82322688(), iVar7 != 0)))) {
          func_0x82322688();
          iVar7 = func_0x823247d8();
          if (iVar7 == iVar6) goto LAB_82cef6a4;
        }
      }
      else {
LAB_82cef6a4:
        uVar5 = DAT_8357743c;
        if (iVar6 == 0) {
          uVar5 = DAT_83577438;
        }
        local_3430[iVar6] = uVar5;
        if (uVar5 != 0) {
          uVar1 = *(ushort *)(uVar5 + 0x80);
          local_3430[iVar6 + 4] = uVar5 + 0x2bd80;
          local_3430[iVar6 + 2] = (uint)uVar1;
        }
      }
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 2);
  if (bVar2) {
    func_0x82cec120(piVar4,local_3430[4],local_341c);
  }
  if (iVar8 != 0x3d) {
    func_0x82c551b0(auStack_3410);
    func_0x82c55238(auStack_3410,DAT_83577434,DAT_83577444,local_3430[0],local_3430[1],local_3430[2]
                    ,local_3430[3]);
    func_0x82ee9128(DAT_83574a00,iVar8,auStack_3410);
    if (piVar4[1] != 0) {
      func_0x82cf1f20(piVar4[1],0);
    }
    func_0x822eb740(auStack_3410);
  }
switchD_82cef4d8_caseD_1:
  FUN_82efc934();
  return;
}

