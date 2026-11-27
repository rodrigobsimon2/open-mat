// rea decompile_all
// name: FUN_82c61948
// address: 0x82c61948
// body: available
// range: 0x82c61948-0x82c61a67 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c61948(void)

{
  undefined4 uVar1;
  int iVar2;
  char cVar3;
  int iVar4;
  uint *puVar5;
  
  iVar2 = FUN_82efc90c();
  if (*(int *)(iVar2 + 0x6c38) == 0) {
    cVar3 = func_0x82904660((ulonglong)*(uint *)(iVar2 + 0x6ee4) + 0x1608);
    if (cVar3 == '\0') {
      iVar4 = 0;
      puVar5 = (uint *)(iVar2 + 0x6eec);
      do {
        cVar3 = func_0x82904660((ulonglong)*puVar5 + 0x1608);
        if (cVar3 != '\0') {
          iVar4 = *(int *)((iVar4 + 0x1bbb) * 4 + iVar2);
          goto LAB_82c61a20;
        }
        iVar4 = iVar4 + 1;
        puVar5 = puVar5 + 1;
      } while (iVar4 < 4);
    }
    else {
      iVar4 = *(int *)(iVar2 + 0x6ee4);
LAB_82c61a20:
      if (iVar4 != 0) {
        FUN_82efcac0(iVar2 + 0x3ad0,iVar4 + 0x1608,0x50);
        *(undefined4 *)(iVar2 + 0x3b20) = *(undefined4 *)(iVar4 + 0x1658);
        *(undefined4 *)(iVar2 + 0x3b24) = *(undefined4 *)(iVar4 + 0x1660);
        *(undefined4 *)(iVar2 + 0x3cdc) = *(undefined4 *)(iVar4 + 0x1668);
        uVar1 = *(undefined4 *)(iVar4 + 0x1664);
        *(undefined4 *)(iVar2 + 0x3cd0) = 1;
        *(undefined4 *)(iVar2 + 0x3cd8) = uVar1;
        return;
      }
    }
  }
  else {
    cVar3 = func_0x82904660((ulonglong)*(uint *)(iVar2 + 0x6ee4) + 0x166c);
    if (cVar3 != '\0') {
      iVar4 = *(int *)(iVar2 + 0x6ee4);
      FUN_82efcac0(iVar2 + 0x3ad0,iVar4 + 0x166c,0x50);
      *(undefined4 *)(iVar2 + 0x3b20) = *(undefined4 *)(iVar4 + 0x16bc);
      *(undefined4 *)(iVar2 + 0x3cdc) = *(undefined4 *)(iVar4 + 0x16cc);
      uVar1 = *(undefined4 *)(iVar4 + 0x16c8);
      *(undefined4 *)(iVar2 + 0x3cd0) = 1;
      *(undefined4 *)(iVar2 + 0x3cd8) = uVar1;
      return;
    }
  }
  *(undefined4 *)(iVar2 + 0x3cd0) = 0;
  return;
}

