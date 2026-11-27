// rea decompile_all
// name: FUN_82b77d50
// address: 0x82b77d50
// body: available
// range: 0x82b77d50-0x82b7805b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b77d50(void)

{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  longlong lVar5;
  undefined4 *puVar6;
  
  iVar4 = FUN_82efc908();
  *(undefined4 *)(iVar4 + 0x17c) = 0;
  func_0x82b6ffd0();
  if (*(int *)(iVar4 + 0x1b8) != 0) {
    func_0x8279dfd0(*(int *)(iVar4 + 0x1b8),1);
  }
  *(undefined4 *)(iVar4 + 0x1b8) = 0;
  *(undefined4 *)(iVar4 + 0x1658) = 0;
  *(undefined4 *)(iVar4 + 0x1660) = 0;
  FUN_82b71208(iVar4);
  puVar6 = *(undefined4 **)(iVar4 + 0x1654);
  if (puVar6 != (undefined4 *)0x0) {
    (**(code **)*puVar6)(puVar6,1);
  }
  puVar6 = *(undefined4 **)(iVar4 + 0x165c);
  *(undefined4 *)(iVar4 + 0x1654) = 0;
  if (puVar6 != (undefined4 *)0x0) {
    (**(code **)*puVar6)(puVar6,1);
  }
  *(undefined4 *)(iVar4 + 0x165c) = 0;
  FUN_82b72098(iVar4 + 0x36820);
  func_0x822f1728(iVar4 + 0x10);
  func_0x82c49250(iVar4 + 0x36a70);
  func_0x82c49250(iVar4 + 0x36b70);
  func_0x82c49250(iVar4 + 0x36c80);
  func_0x82c49250(iVar4 + 0x36d80);
  lVar5 = 0x14;
  puVar6 = (undefined4 *)(iVar4 + 0x364f4);
  do {
    puVar1 = (undefined4 *)puVar6[-0x13];
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
    }
    puVar1 = (undefined4 *)puVar6[1];
    puVar6[-0x13] = 0;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
    }
    lVar5 = lVar5 + -1;
    puVar6 = puVar6 + 1;
    *puVar6 = 0;
  } while (lVar5 != 0);
  func_0x82d56880(iVar4 + 0x36638);
  lVar5 = 0x14;
  puVar6 = (undefined4 *)(iVar4 + 0x36688);
  do {
    puVar1 = (undefined4 *)puVar6[-0x13];
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
    }
    puVar1 = (undefined4 *)puVar6[1];
    puVar6[-0x13] = 0;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
    }
    lVar5 = lVar5 + -1;
    puVar6 = puVar6 + 1;
    *puVar6 = 0;
  } while (lVar5 != 0);
  lVar5 = 0x14;
  puVar6 = (undefined4 *)(iVar4 + 0x367cc);
  do {
    puVar1 = (undefined4 *)puVar6[1];
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
    }
    lVar5 = lVar5 + -1;
    puVar6 = puVar6 + 1;
    *puVar6 = 0;
  } while (lVar5 != 0);
  if (*(int *)(iVar4 + 0x124) != 0) {
    func_0x82399970();
    iVar2 = *(int *)(iVar4 + 0x124);
    if (iVar2 != 0) {
      func_0x828d5820(iVar2);
      func_0x8279dfd0(iVar2,1);
    }
    *(undefined4 *)(iVar4 + 0x124) = 0;
  }
  iVar2 = *(int *)(iVar4 + 0x120);
  if (iVar2 != 0) {
    func_0x82d60668(iVar2);
    func_0x8279dfd0(iVar2,1);
  }
  piVar3 = *(int **)(iVar4 + 8);
  *(undefined4 *)(iVar4 + 0x120) = 0;
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 4))(piVar3,1);
  }
  *(undefined4 *)(iVar4 + 8) = 0;
  iVar2 = *(int *)(iVar4 + 0x4393c);
  if (iVar2 != 0) {
    func_0x82be0dc8(iVar2);
    func_0x8279dfd0(iVar2,1);
  }
  *(int *)(iVar4 + 0x4393c) = 0;
  lVar5 = 2;
  puVar6 = (undefined4 *)(iVar4 + 0x31bdc);
  *(undefined4 *)(iVar4 + 0x43940) = 0;
  do {
    if (puVar6[1] != 0) {
      func_0x8279dfd0(puVar6[1],2);
    }
    lVar5 = lVar5 + -1;
    puVar6 = puVar6 + 1;
    *puVar6 = 0;
  } while (lVar5 != 0);
  lVar5 = 2;
  puVar6 = (undefined4 *)(iVar4 + 0x3618c);
  do {
    if (puVar6[1] != 0) {
      func_0x8279dfd0(puVar6[1],2);
    }
    lVar5 = lVar5 + -1;
    puVar6 = puVar6 + 1;
    *puVar6 = 0;
  } while (lVar5 != 0);
  lVar5 = 2;
  puVar6 = (undefined4 *)(iVar4 + 0x36498);
  do {
    if (puVar6[1] != 0) {
      func_0x8279dfd0(puVar6[1],2);
    }
    lVar5 = lVar5 + -1;
    puVar6 = puVar6 + 1;
    *puVar6 = 0;
  } while (lVar5 != 0);
  return;
}

