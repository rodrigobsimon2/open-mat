// rea decompile_all
// name: FUN_82cf0b00
// address: 0x82cf0b00
// body: available
// range: 0x82cf0b00-0x82cf0cbb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b08ad98c238dc696062262b9a6517709345c26376848e28d782f84c514a49cf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cf0cb8 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_event_probe/seeds.tsv (sha256 aa10812bd487f60593f409974335a47f125b8a563a96645192d31d78dd305e59: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf0b00(undefined8 param_1,int param_2)

{
  int *piVar4;
  ulonglong uVar1;
  int iVar5;
  longlong lVar2;
  undefined8 uVar3;
  undefined4 uVar6;
  char cVar7;
  
  piVar4 = (int *)FUN_82efc904();
  iVar5 = DAT_8335c880;
  if (DAT_8335c880 != 0) {
    func_0x822882f8(DAT_8335c880);
    func_0x8279dfd0(iVar5,1);
    DAT_8335c880 = 0;
  }
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    if ((*(uint *)(*piVar4 + 0x3bac) & 1) != 0) {
      func_0x82b6a658(*piVar4,0x3f,0,0);
    }
  }
  func_0x827d26f8(DAT_833dfa84,0x4b159b7a,3);
  uVar1 = func_0x822d42a8();
  if ((uVar1 & 0xffffffff) != 0) {
    iVar5 = func_0x82ecea00(DAT_835748f4);
    if (iVar5 == 0) {
      iVar5 = func_0x82ecea78(DAT_835748f4);
      if (iVar5 == 0) {
        lVar2 = func_0x82ecea20(DAT_835748f4);
        cVar7 = (-(lVar2 != 0) & 6U) + 2;
      }
      else {
        cVar7 = '\x06';
      }
    }
    else {
      cVar7 = '\x04';
    }
    uVar3 = func_0x822d4420(uVar1);
    if (*(uint *)(DAT_833c80b4 + 0x18) < 0x36) {
      uVar6 = 0;
    }
    else {
      uVar6 = *(undefined4 *)(*(int *)(DAT_833c80b4 + 0x1c) + 0xd4);
    }
    func_0x822d5770(uVar1,uVar3,cVar7,uVar6,1,0);
    *(int *)(*piVar4 + 15000) = (int)uVar3;
  }
  func_0x82b46c30(*piVar4,0,0);
  if (param_2 == 0x70) {
    uVar6 = 0x71;
  }
  else if (param_2 == 0xd4) {
    uVar6 = 0xd5;
  }
  else {
    if (param_2 != 0x138) goto LAB_82cf0cb4;
    uVar6 = 0x139;
  }
  iVar5 = *piVar4;
  *(undefined4 *)(iVar5 + 0x3d14) = 0;
  *(undefined4 *)(iVar5 + 0x3d10) = uVar6;
LAB_82cf0cb4:
  FUN_82efc954(1);
  return;
}

