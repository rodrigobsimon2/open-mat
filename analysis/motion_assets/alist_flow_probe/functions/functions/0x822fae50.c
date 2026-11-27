// rea decompile_all
// name: entry
// address: 0x822fae50
// body: available
// range: 0x822fae50-0x822fb057 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 348a6032771226ab2a14750f881bd65a2957158612cf2cb72544f52cc26b3b5e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/alist_flow_probe/seeds.tsv (sha256 14a7f77e8be22b4f3d89b4314e8f36ef29364f87b4cccd11c545abf96329da17: 15 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 14 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool entry(undefined8 param_1,undefined8 param_2)

{
  int iVar5;
  int iVar6;
  undefined8 uVar1;
  undefined8 uVar2;
  short sVar8;
  undefined4 *puVar7;
  ulonglong uVar3;
  longlong lVar4;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  
  iVar5 = FUN_82efc900();
  iVar6 = func_0x82b48440(uRam8333a048);
  if (iVar6 != 0) {
    if (*(int *)(iVar5 + 0x490) == 0) {
      uVar1 = func_0x8279c638();
      uVar2 = func_0x8279c6c8();
      func_0x8279d358(uVar1);
      iVar6 = func_0x82220188(0x36e30);
      if (iVar6 == 0) {
        uVar1 = 0;
      }
      else {
        uVar1 = func_0x829037c8();
      }
      *(int *)(iVar5 + 0x490) = (int)uVar1;
      func_0x82905c48(uVar1,2);
      func_0x8279d358(uVar2);
    }
    sVar8 = func_0x822fa910(iVar5,param_2);
    func_0x82edafa0(uRam83576fe8,&uStack_48,sVar8);
    if (((sVar8 < 100) || (0x8d < sVar8)) && ((sVar8 < 200 || (0xfd < sVar8)))) {
      uStack_48 = CONCAT31(uStack_48._0_3_,0x30);
    }
    else {
      uStack_48 = CONCAT31(uStack_48._0_3_,(char)sVar8) & 0xffffff01 | 0x30;
    }
    uStack_4c = uStack_48;
    sVar8 = func_0x822faa10(iVar5,param_2);
    func_0x82edafa0(uRam83576fe8,&uStack_48,sVar8);
    if (((sVar8 < 100) || (0x8d < sVar8)) && ((sVar8 < 200 || (0xfd < sVar8)))) {
      uStack_48 = CONCAT31(uStack_48._0_3_,0x30);
    }
    else {
      uStack_48 = CONCAT31(uStack_48._0_3_,(char)sVar8) & 0xffffff01 | 0x30;
    }
    uStack_50 = uStack_48;
    iVar6 = func_0x827a0308(&uStack_4c,0xffffffff82010578,3);
    if (iVar6 == 0) {
      uStack_4c._2_2_ = CONCAT11(0x32,(undefined1)uStack_4c);
    }
    iVar6 = func_0x827a0308(&uStack_50,0xffffffff82010578,3);
    if (iVar6 == 0) {
      uStack_50._2_2_ = CONCAT11(0x32,(undefined1)uStack_50);
    }
    puVar7 = (undefined4 *)func_0x829032b8(*(undefined4 *)(iVar5 + 0x490),param_2,&uStack_50);
    if ((((puVar7 != (undefined4 *)0x0) && (iVar6 = func_0x82909370(param_2,*puVar7,8), iVar6 != 0))
        && (uVar3 = func_0x829032b8(*(undefined4 *)(iVar5 + 0x490),param_2,&uStack_4c),
           (uVar3 & 0xffffffff) != 0)) && (iVar5 = func_0x822f8c00(uVar3,&uStack_50), iVar5 == 0)) {
      lVar4 = func_0x822f8c00(puVar7,&uStack_4c);
      return lVar4 != 0;
    }
  }
  return true;
}

