// rea decompile_all
// name: FUN_82c736f0
// address: 0x82c736f0
// body: available
// range: 0x82c736f0-0x82c73823 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c736f0(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  longlong lVar4;
  longlong lVar5;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48 [12];
  
  iVar2 = DAT_835329a0;
  if ((*(int *)(param_1 + 0x2c8c) != 0) && (DAT_835329a0 != 0)) {
    puVar3 = local_48;
    local_48[0] = 0;
    lVar4 = 8;
    do {
      puVar3 = puVar3 + 1;
      *puVar3 = 0;
      lVar4 = lVar4 + -1;
    } while (lVar4 != 0);
    local_4c = *(undefined4 *)(param_1 + 0x664);
    local_50 = 0x20;
    func_0x82d53c70(iVar2,&local_50);
  }
  puVar3 = (undefined4 *)(param_1 + 0x724c);
  puVar1 = (undefined4 *)(param_1 + 0xdb0);
  lVar4 = 5;
  *(undefined4 *)(param_1 + 0xdb0) = *(undefined4 *)(param_1 + 0x724c);
  do {
    puVar3 = puVar3 + 1;
    puVar1 = puVar1 + 1;
    *puVar1 = *puVar3;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  puVar3 = (undefined4 *)(param_1 + 0xdb0);
  puVar1 = (undefined4 *)(param_1 + 0x7264);
  *(undefined4 *)(param_1 + 0x7264) = *(undefined4 *)(param_1 + 0xdb0);
  lVar4 = 5;
  do {
    puVar3 = puVar3 + 1;
    puVar1 = puVar1 + 1;
    *puVar1 = *puVar3;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  *(undefined4 *)(param_1 + 0x2c8c) = 0;
  iVar2 = param_1 + 0x2544;
  lVar4 = 7;
  do {
    puVar3 = (undefined4 *)(iVar2 + 0x7c);
    lVar5 = 0x20;
    do {
      puVar3[-0x1f] = 0;
      puVar3 = puVar3 + 1;
      *puVar3 = 0;
      lVar5 = lVar5 + -1;
    } while (lVar5 != 0);
    *(undefined4 *)(iVar2 + 0x100) = 0;
    lVar4 = lVar4 + -1;
    iVar2 = iVar2 + 0x104;
  } while (lVar4 != 0);
  func_0x827d9010((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,*(undefined4 *)(param_1 + 0x664)
                 );
  return;
}

