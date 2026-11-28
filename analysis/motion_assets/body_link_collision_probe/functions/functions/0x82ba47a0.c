// rea decompile_all
// name: FUN_82ba47a0
// address: 0x82ba47a0
// body: available
// range: 0x82ba47a0-0x82ba48af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba47a0(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  
  iVar5 = FUN_82efc8fc();
  if (DAT_83574a08 != 0) {
    if (*(int *)(DAT_83574a08 + 0x3780) == *(int *)(iVar5 + 0x664)) {
      uVar7 = 0;
      iVar6 = func_0x822c1278();
      if ((iVar6 != 0) && (*(short *)(iVar6 + 10) == 0x25c)) {
        uVar7 = 0xb;
      }
      uVar1 = *(undefined4 *)(iVar5 + 0x51b4);
      uVar2 = *(undefined4 *)(iVar5 + 0x5160);
      uVar3 = *(undefined4 *)(iVar5 + 0x38d8);
      uVar4 = *(undefined4 *)(iVar5 + 0x38d4);
      local_6c = func_0x82c911b0(*(undefined4 *)(iVar5 + 0x426c));
      local_80 = uVar2;
      local_7c = uVar4;
      local_78 = uVar3;
      local_74 = uVar1;
      local_70 = uVar7;
      func_0x82b45878(DAT_83574a08 + 0x3780,&local_80);
    }
    else if (*(int *)(DAT_83574a08 + 0x3884) == *(int *)(iVar5 + 0x664)) {
      uVar7 = 0;
      iVar6 = func_0x822c1278(iVar5);
      if ((iVar6 != 0) && (*(short *)(iVar6 + 10) == 0x25c)) {
        uVar7 = 0xb;
      }
      uVar1 = *(undefined4 *)(iVar5 + 0x51b4);
      uVar2 = *(undefined4 *)(iVar5 + 0x5160);
      uVar3 = *(undefined4 *)(iVar5 + 0x38d8);
      uVar4 = *(undefined4 *)(iVar5 + 0x38d4);
      local_4c = func_0x82c911b0(*(undefined4 *)(iVar5 + 0x426c));
      local_60 = uVar2;
      local_5c = uVar4;
      local_58 = uVar3;
      local_54 = uVar1;
      local_50 = uVar7;
      func_0x82b45878(DAT_83574a08 + 0x3884,&local_60);
    }
  }
  return;
}

