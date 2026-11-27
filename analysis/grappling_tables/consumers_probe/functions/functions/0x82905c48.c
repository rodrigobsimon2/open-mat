// rea decompile_all
// name: FUN_82905c48
// address: 0x82905c48
// body: available
// range: 0x82905c48-0x82905cf3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82905c48(undefined8 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  longlong lVar5;
  longlong lVar6;
  
  puVar1 = (undefined4 *)FUN_82efc908();
  func_0x82902c08();
  *puVar1 = param_2;
  lVar6 = 0;
  puVar4 = puVar1;
  do {
    func_0x8296b398(lVar6);
    iVar2 = entry(puVar1,lVar6);
    lVar5 = 0;
    puVar4[1] = iVar2;
    if (0 < iVar2) {
      do {
        FUN_82905408(puVar1,lVar6,lVar5);
        lVar5 = lVar5 + 1;
      } while ((int)lVar5 < (int)puVar4[1]);
    }
    uVar3 = FUN_829030a8(puVar1,lVar6);
    puVar4 = puVar4 + 1;
    *puVar4 = uVar3;
    FUN_82903898(puVar1,lVar6);
    FUN_829034c8();
    FUN_82904548(puVar1,lVar6);
    lVar6 = lVar6 + 1;
  } while ((int)lVar6 < 2);
  return 1;
}

