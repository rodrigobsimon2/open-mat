// rea decompile_all
// name: FUN_82909370
// address: 0x82909370
// body: available
// range: 0x82909370-0x8290941f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82909370(undefined8 param_1,int param_2,byte param_3)

{
  undefined8 uVar1;
  int iVar2;
  
  if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) || (param_2 < 0)) ||
     (*(int *)(DAT_8357498c + 4) <= param_2)) {
    iVar2 = 0;
  }
  else {
    iVar2 = param_2 * 8 + *(int *)(DAT_8357498c + 8);
  }
  if (((*(byte *)(iVar2 + 6) & param_3) == 0) || (iVar2 = FUN_82907f10(iVar2,param_1), iVar2 == 0))
  {
    uVar1 = 0;
  }
  else {
    uVar1 = FUN_829079a0(param_1,param_2,10);
  }
  return uVar1;
}

