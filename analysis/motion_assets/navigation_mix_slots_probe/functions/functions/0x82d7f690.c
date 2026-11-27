// rea decompile_all
// name: FUN_82d7f690
// address: 0x82d7f690
// body: available
// range: 0x82d7f690-0x82d7f753 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d7f690(void)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  longlong lVar6;
  double dVar7;
  double dVar8;
  
  iVar1 = FUN_82efc904();
  iVar4 = *(int *)(*(int *)(iVar1 + 0x6ee4) + 0xc00);
  iVar3 = 0;
  if (iVar4 != 0) {
    iVar3 = iVar4;
  }
  lVar6 = 0;
  piVar5 = (int *)(iVar1 + 0x6eec);
  iVar4 = iVar1 + 0x56b4;
  dVar8 = 0.0;
  do {
    if ((((piVar5[-0x44e] == 0) && (cVar2 = func_0x82904660(iVar4), cVar2 != '\0')) &&
        (dVar7 = (double)func_0x82b98d58(iVar1,lVar6), dVar8 < dVar7)) &&
       (*(int *)(*piVar5 + 0xc00) != 0)) {
      iVar3 = *(int *)(*piVar5 + 0xc00);
    }
    lVar6 = lVar6 + 1;
    piVar5 = piVar5 + 1;
    iVar4 = iVar4 + 0x50;
  } while ((int)lVar6 < 0x10);
  *(uint *)(iVar1 + 0x316c) = (uint)(iVar3 == 1);
  return;
}

