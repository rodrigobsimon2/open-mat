// rea decompile_all
// name: FUN_82ce9a80
// address: 0x82ce9a80
// body: available
// range: 0x82ce9a80-0x82ce9cc7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ce9a80(void)

{
  int *piVar2;
  int iVar3;
  undefined8 uVar1;
  int iVar4;
  int iVar6;
  longlong lVar5;
  undefined4 uVar7;
  int local_50;
  undefined4 local_4c;
  int local_48;
  undefined4 local_44;
  undefined4 local_40;
  int local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  piVar2 = (int *)FUN_82efc90c();
  iVar3 = func_0x82ed07a8();
  if (iVar3 == 0) {
    return;
  }
  if (piVar2[1] == 0) {
    return;
  }
  func_0x82cf2028(piVar2[1],*(undefined4 *)(*piVar2 + 0x17c),*(undefined4 *)(*piVar2 + 0x180));
  iVar3 = *piVar2;
  if (*(int *)(iVar3 + 0x3a48) == 0) {
    if (*(int *)(iVar3 + 0x3a68) == -1) goto LAB_82ce9c18;
    local_4c = 0;
    local_48 = 0;
    local_44 = 0;
    local_40 = 0;
    local_3c = 0;
    local_38 = 0;
    local_34 = 0xffffffff;
    local_30 = 0;
    local_50 = *(int *)(iVar3 + 0x3a68);
LAB_82ce9c08:
    local_2c = 0;
  }
  else {
    local_50 = *(int *)(iVar3 + 0x3a50);
    local_44 = 0;
    local_40 = 0;
    iVar6 = 0;
    iVar4 = -1;
    if (local_50 == 0) {
      iVar6 = *(int *)(iVar3 + 0x180);
      iVar4 = 1;
LAB_82ce9b08:
      if (iVar6 != 0) {
        if ((*(int *)(iVar6 + 0xef0) == 0) || (local_44 = 1, *(int *)(iVar6 + 0xef4) == 0)) {
          local_44 = 0;
        }
        if (iVar6 != -0xef0) {
          local_40 = *(undefined4 *)(iVar6 + 0xf5c);
        }
      }
    }
    else if (local_50 == 1) {
      iVar6 = *(int *)(iVar3 + 0x17c);
      iVar4 = 0;
      goto LAB_82ce9b08;
    }
    local_4c = *(undefined4 *)(iVar3 + 0x3a48);
    lVar5 = (ulonglong)*(uint *)(iVar3 + 0x3a48) - 1;
    local_48 = (int)lVar5 - ((*(uint *)(iVar3 + 0x3a48) - 2) + (uint)(lVar5 == 0));
    local_3c = (int)DAT_83541ebe;
    local_38 = *(undefined4 *)(iVar3 + 0x3a6c);
    if (iVar6 == 0) {
      local_34 = 0xffffffff;
    }
    else {
      local_34 = *(undefined4 *)(iVar3 + 0x3a70);
    }
    local_30 = *(undefined4 *)(iVar3 + 0x3a74);
    if (((iVar4 < 0) || (9 < iVar4)) || (iVar3 = *(int *)((iVar4 + 0x5f) * 4 + iVar3), iVar3 == 0))
    goto LAB_82ce9c08;
    local_2c = *(undefined4 *)(iVar3 + 0x328c);
  }
  func_0x82cf1fb8(piVar2[1],&local_50);
LAB_82ce9c18:
  iVar3 = func_0x82b446c0(*piVar2);
  if ((iVar3 != 0) || (*(int *)(*piVar2 + 0x3a4c) == 0x194)) {
    iVar3 = *piVar2;
    if (*(int *)(iVar3 + 0x3a4c) == 0x194) {
      local_50 = *(int *)(iVar3 + 0x3a50);
      local_4c = *(undefined4 *)(iVar3 + 0x3a48);
      local_48 = 1;
      local_44 = 0;
      local_40 = 0;
      local_3c = 0;
      local_38 = 0;
      local_34 = 0xffffffff;
      local_30 = 0;
      local_2c = 0;
      func_0x82cf1fb8(piVar2[1],&local_50);
    }
    uVar7 = 2;
    iVar3 = func_0x82b47b80(*piVar2);
    if (iVar3 != 0) {
      iVar3 = func_0x82b47b80(*piVar2);
      uVar7 = *(undefined4 *)(iVar3 + 0xf84);
    }
    uVar1 = func_0x82b44680(*piVar2);
    func_0x82cf2460(piVar2[1],uVar1,uVar7);
  }
  return;
}

