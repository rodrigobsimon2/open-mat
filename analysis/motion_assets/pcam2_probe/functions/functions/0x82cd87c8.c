// rea decompile_all
// name: FUN_82cd87c8
// address: 0x82cd87c8
// body: available
// range: 0x82cd87c8-0x82cd88af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 737627bb57122d4426fb292faee46e117c34f7c5bf77480ce60d5c042943aa06
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam2/seeds.tsv (sha256 45db74bb7b93003870adca6a570e7227843cabae00259b6685655c588e08da08: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82cd87c8(undefined8 param_1,undefined8 param_2)

{
  undefined4 *puVar3;
  int iVar4;
  ulonglong uVar1;
  undefined4 uVar5;
  undefined8 uVar2;
  undefined4 *puVar6;
  longlong lVar7;
  
  puVar3 = (undefined4 *)FUN_82efc908();
  func_0x827457a8();
  *puVar3 = &PTR_FUN_82143260;
  puVar3[0xcf] = 0;
  puVar3[0x1a8] = &DAT_820103e0;
  func_0x82cd47f0(puVar3 + 0x1a8);
  puVar3[0x25f] = 0;
  puVar3[0x260] = 0;
  puVar3[0x261] = 0;
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar1 = func_0x8279dd90(0xb,1);
  }
  else {
    uVar1 = func_0x8279cf88(0xb0);
  }
  if ((uVar1 & 0xffffffff) == 0) {
    uVar5 = 0;
  }
  else {
    uVar5 = func_0x82d6de28(uVar1,puVar3);
  }
  puVar3[0xcf] = uVar5;
  puVar3[0x95] = (int)param_2;
  puVar6 = puVar3 + 0x274;
  lVar7 = 9;
  do {
    puVar6 = puVar6 + 1;
    *puVar6 = 0;
    lVar7 = lVar7 + -1;
  } while (lVar7 != 0);
  iVar4 = FUN_82eda978(param_2);
  if (iVar4 != 0) {
    uVar2 = FUN_82eda978(param_2);
    func_0x82eddb70(uVar2,puVar3 + 0x275);
  }
  uVar2 = func_0x82ed0768();
  func_0x82cd5710(puVar3,uVar2);
  return puVar3;
}

