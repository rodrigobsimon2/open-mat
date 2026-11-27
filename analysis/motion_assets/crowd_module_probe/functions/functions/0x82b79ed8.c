// rea decompile_all
// name: FUN_82b79ed8
// address: 0x82b79ed8
// body: available
// range: 0x82b79ed8-0x82b79f9b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82b79ed8(void)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_82efc90c();
  FUN_82efca20(iVar1,0,0x78);
  FUN_82efca20(iVar1 + 0x78,0,0x78);
  FUN_82efca20(iVar1 + 0xf0,0,0x78);
  *(undefined4 *)(iVar1 + 0x168) = 0;
  *(undefined4 *)(iVar1 + 0x16c) = 0;
  *(undefined4 *)(iVar1 + 0x288) = 0;
  *(undefined4 *)(iVar1 + 0x170) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x174) = 0;
  *(undefined4 *)(iVar1 + 0x27c) = 0;
  *(undefined4 *)(iVar1 + 0x280) = 1;
  *(undefined4 *)(iVar1 + 0x284) = 1;
  uVar2 = FUN_82b79d60(iVar1,0);
  *(undefined4 *)(iVar1 + 0x28c) = uVar2;
  *(undefined4 *)(iVar1 + 0x294) = 0xffffffff;
  if (DAT_83577434 == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = *(uint *)(DAT_83577434 + 0x80) >> 7 & 1;
  }
  *(uint *)(iVar1 + 0x178) = uVar3;
  *(undefined4 *)(iVar1 + 0x290) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x298) = 0;
  FUN_82efca20(iVar1 + 0x17c,0,0x100);
  return iVar1;
}

