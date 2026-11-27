// rea decompile_all
// name: FUN_82c87570
// address: 0x82c87570
// body: available
// range: 0x82c87570-0x82c875db inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined2 FUN_82c87570(void)

{
  undefined8 uVar1;
  int iVar2;
  uint uVar3;
  undefined **ppuVar4;
  
  uVar1 = FUN_82efc908();
  ppuVar4 = &PTR_DAT_8213b7e8;
  uVar3 = 0;
  do {
    iVar2 = func_0x827a0308(*ppuVar4,uVar1,*(undefined2 *)((int)ppuVar4 + 6));
    if (iVar2 == 0) {
      return (&DAT_8213b7ec)[uVar3 * 4];
    }
    uVar3 = uVar3 + 1;
    ppuVar4 = ppuVar4 + 2;
  } while (uVar3 < 0xfb);
  return 0xffff;
}

