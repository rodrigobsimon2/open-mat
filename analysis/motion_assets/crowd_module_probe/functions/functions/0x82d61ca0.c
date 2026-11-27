// rea decompile_all
// name: FUN_82d61ca0
// address: 0x82d61ca0
// body: available
// range: 0x82d61ca0-0x82d61d4f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d61ca0(void)

{
  float fVar1;
  float fVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = FUN_82efc90c();
  if (*(int *)(iVar3 + 0xc) != 0) {
    func_0x8236c538();
    *(undefined4 *)(iVar3 + 0xc) = 0;
  }
  if (*(int *)(iVar3 + 0x10) != 0) {
    func_0x8236c538();
    *(undefined4 *)(iVar3 + 0x10) = 0;
  }
  fVar1 = *(float *)(iVar3 + 4);
  fVar2 = *(float *)(iVar3 + 8);
  uVar4 = func_0x8236e778((int)fVar1,(int)fVar2,0x18280186,0,0);
  *(undefined4 *)(iVar3 + 0x10) = uVar4;
  uVar4 = func_0x8236e658((int)fVar1,(int)fVar2,1,1,0,0x18280186,0,3);
  *(undefined4 *)(iVar3 + 0xc) = uVar4;
  return;
}

