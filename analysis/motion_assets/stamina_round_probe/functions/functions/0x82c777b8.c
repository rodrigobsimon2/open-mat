// rea decompile_all
// name: FUN_82c777b8
// address: 0x82c777b8
// body: available
// range: 0x82c777b8-0x82c77967 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c777b8(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  uint *puVar5;
  longlong lVar6;
  double dVar7;
  uint local_70;
  uint uStack_6c;
  uint local_68;
  uint uStack_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58 [22];
  
  iVar2 = FUN_82efc908();
  iVar1 = DAT_835329a0;
  if (DAT_835329a0 != 0) {
    puVar4 = local_58;
    local_58[0] = 0;
    lVar6 = 8;
    do {
      puVar4 = puVar4 + 1;
      *puVar4 = 0;
      lVar6 = lVar6 + -1;
    } while (lVar6 != 0);
    local_5c = *(undefined4 *)(iVar2 + 0x664);
    local_60 = 0x1f;
    func_0x82d53c70(iVar1,&local_60);
  }
  puVar4 = (undefined4 *)(iVar2 + 0x724c);
  puVar3 = (undefined4 *)(iVar2 + 0xdb0);
  lVar6 = 5;
  *(undefined4 *)(iVar2 + 0xdb0) = *(undefined4 *)(iVar2 + 0x724c);
  do {
    puVar4 = puVar4 + 1;
    puVar3 = puVar3 + 1;
    *puVar3 = *puVar4;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  dVar7 = (double)FUN_82ee0f38((undefined1 *)(iVar2 + 0xdb0));
  uStack_64 = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb0) * dVar7);
  puVar5 = &local_70;
  if (uStack_64 < 0x79) {
    puVar5 = &local_68;
  }
  *(undefined1 *)(iVar2 + 0xdb0) = (char)*puVar5;
  uStack_6c = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb1) * dVar7);
  puVar5 = &local_68;
  if (uStack_6c < 0x79) {
    puVar5 = &local_70;
  }
  _local_68 = CONCAT44(0x78,uStack_64);
  *(char *)(iVar2 + 0xdb1) = (char)*puVar5;
  uStack_6c = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb2) * dVar7);
  _local_70 = CONCAT44(uStack_6c,uStack_6c);
  puVar5 = &local_68;
  if (uStack_6c < 0x79) {
    puVar5 = &local_70;
  }
  *(char *)(iVar2 + 0xdb2) = (char)*puVar5;
  if (DAT_8333aa8c == 0) {
    func_0x82c755f0(iVar2 + 0xdb4);
  }
  puVar4 = (undefined4 *)(iVar2 + 0xdb0);
  puVar3 = (undefined4 *)(iVar2 + 0x7264);
  *(undefined4 *)(iVar2 + 0x7264) = *(undefined4 *)(iVar2 + 0xdb0);
  lVar6 = 5;
  do {
    puVar4 = puVar4 + 1;
    puVar3 = puVar3 + 1;
    *puVar3 = *puVar4;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  return;
}

