// rea decompile_all
// name: FUN_82d68000
// address: 0x82d68000
// body: available
// range: 0x82d68000-0x82d680d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a72ebb3fed95d25033fd4be72e108c3200ff5e4c89f642098563921efb778825
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d680d0 to 0x82efc95c FUN_82efc95c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/post_bout2_probe/seeds.tsv (sha256 11730041cae0ab5a6333a1cfb4b7e62da3aab2923da2ddd96599b8acd7bda9e6: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d68000(void)

{
  int iVar2;
  int iVar3;
  undefined8 uVar1;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  
  iVar2 = FUN_82efc90c();
  iVar3 = DAT_8344ac50;
  if (DAT_8344ac50 != 0) {
    dVar4 = (double)func_0x82d67938();
    dVar6 = 0.0;
    dVar5 = (double)*(float *)(*(int *)(iVar2 + 0x3cc0) * 0x30 + *(int *)(iVar3 + 0x38));
    iVar3 = func_0x82c0a608(0,(double)DAT_8333b714,iVar3,iVar2 + 0x50);
    if (iVar3 == 0) {
      dVar7 = (double)(float)(dVar4 - dVar5);
      dVar5 = (double)(DAT_8333b718 * 0.017453292);
      dVar4 = (double)func_0x827a47f8(dVar7);
      if (dVar6 <= dVar4) {
        dVar4 = (double)func_0x827a47f8(dVar7);
      }
      else {
        dVar4 = (double)func_0x827a47f8(dVar7);
        dVar4 = -dVar4;
      }
      uVar1 = 1;
      if (dVar4 <= dVar5) goto LAB_82d680c0;
    }
  }
  uVar1 = 0;
LAB_82d680c0:
  FUN_82efc95c(uVar1);
  return;
}

