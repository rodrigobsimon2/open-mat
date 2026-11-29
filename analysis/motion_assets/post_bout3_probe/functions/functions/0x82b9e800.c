// rea decompile_all
// name: FUN_82b9e800
// address: 0x82b9e800
// body: available
// range: 0x82b9e800-0x82b9e9a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cf064b07e42c829b7bdcad9ffd93d636101dde04ce812a6fb84dbb4b571f1e60
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/post_bout3_probe/seeds.tsv (sha256 53e6e9c2f634a92f9120652fb741ef5398471a9bdf9b08ddc7470947aa3466a9: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_82b9e800(int *param_1,int param_2)

{
  int iVar2;
  ulonglong uVar1;
  char cVar5;
  uint uVar3;
  undefined4 uVar4;
  longlong lVar6;
  undefined4 local_30 [6];
  
  iVar2 = (**(code **)(*param_1 + 0xbc))();
  if ((iVar2 < 0) || (9 < iVar2)) {
    iVar2 = 0;
  }
  else {
    iVar2 = *(int *)((iVar2 + 0x5f) * 4 + DAT_83574a08);
  }
  if (param_2 == 0) {
    lVar6 = -1;
    if ((iVar2 != 0) && (*(int *)(iVar2 + 0x2ff4) == 2)) {
      uVar3 = *(uint *)(iVar2 + 0x2ff0);
      if ((0x38e < (int)uVar3) && ((int)uVar3 < 0x392)) {
        lVar6 = (ulonglong)uVar3 - 0x38f;
      }
    }
    local_30[0] = 0x38f;
    local_30[1] = 0x390;
    local_30[2] = 0x391;
    uVar1 = func_0x82ecf7e8(8,0);
    if ((int)lVar6 < 0) {
      uVar4 = *(undefined4 *)
               ((int)local_30 + (int)((uVar1 + ((uVar1 & 0xffffffff) / 3) * -3 & 0xffffffff) << 2));
    }
    else {
      uVar1 = (uVar1 & 1) + lVar6 + 1;
      uVar4 = *(undefined4 *)
               ((int)local_30 + (int)((uVar1 + ((uVar1 & 0xffffffff) / 3) * -3 & 0xffffffff) << 2));
    }
  }
  else if (iVar2 == 0) {
    local_30[0] = 0x386;
    local_30[1] = 0x387;
    uVar3 = func_0x82ecf7e8(8,0);
    uVar4 = local_30[uVar3 & 1];
  }
  else {
    cVar5 = func_0x82904660((int *)(iVar2 + 0x2ff0));
    if (((cVar5 == '\0') || (*(int *)(iVar2 + 0x2ff4) != 2)) || (*(int *)(iVar2 + 0x2ff0) != 0x387))
    {
      uVar4 = 0x387;
    }
    else {
      uVar4 = 0x386;
    }
  }
  return uVar4;
}

