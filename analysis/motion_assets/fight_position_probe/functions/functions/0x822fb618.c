// rea decompile_all
// name: FUN_822fb618
// address: 0x822fb618
// body: available
// range: 0x822fb618-0x822fb74b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4bbb710228889f5c6cea28279916814737b49cc99b0d03131d8e949d580e339
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/fight_position_probe/seeds.tsv (sha256 3edb0201b9b5e376394c2c0441cf53cc272655285706b35b329bcec189122064: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822fb618(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  
  iVar2 = FUN_82efc900();
  if (DAT_83574a08 == 0) {
    return;
  }
  if (*(int *)(iVar2 + 8) == 0) {
    iVar5 = *(int *)(iVar2 + 0x2c);
    if ((iVar5 != *(int *)(iVar2 + 0x30)) && (iVar3 = FUN_822fae50(iVar2,0), iVar3 == 0)) {
      iVar5 = *(int *)(iVar2 + 0x30);
    }
  }
  else {
    if (*(int *)(iVar2 + 8) != 1) goto LAB_822fb6f8;
    iVar5 = *(int *)(iVar2 + 0x54);
  }
  uVar4 = DAT_8333a308;
  if (-1 < iVar5) {
    local_58 = 1;
    local_60 = 0;
    local_50 = 0;
    local_4c = 0xffffffff;
    local_48 = 0xffffffff;
    local_5c = 3;
    local_54 = 3;
    DAT_8333a308 = 100;
    func_0x82ef5118(DAT_83577bb0,iVar5,&local_60);
    uVar1 = *(undefined4 *)(DAT_83574a08 + 0x180);
    DAT_8333a308 = uVar4;
    func_0x82b96bf0(*(undefined4 *)(DAT_83574a08 + 0x17c),0);
    func_0x82b96bf0(uVar1,0);
  }
LAB_822fb6f8:
  uVar4 = func_0x82b48440(DAT_8333a048);
  *(undefined4 *)(iVar2 + 0x494) = uVar4;
  *(undefined4 *)(iVar2 + 0x48c) = 1;
  if (*(int *)(iVar2 + 8) == 0) {
    iVar2 = *(int *)(iVar2 + 0x28);
  }
  else {
    if (*(int *)(iVar2 + 8) != 1) {
      return;
    }
    iVar2 = *(int *)(iVar2 + 0x50);
  }
  if (-1 < iVar2) {
    func_0x82b6dcd8(DAT_8344ac7c,5,iVar2,0);
  }
  return;
}

