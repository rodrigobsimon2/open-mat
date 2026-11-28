// rea decompile_all
// name: FUN_82c37720
// address: 0x82c37720
// body: available
// range: 0x82c37720-0x82c3772f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c37720(undefined8 param_1,longlong param_2)

{
  bool bVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  
  uVar2 = param_2 - 1;
  uVar3 = 0;
  if ((uVar2 & 0xffffffff) < 4) {
    bVar1 = (int)uVar2 != 0;
    if (param_2 == 2 && bVar1) {
      uVar3 = 0xffffffff8ed49ae5;
    }
    else if (uVar2 == 2 && bVar1) {
      uVar3 = 0xffffffffb1c71d87;
    }
    else if (bVar1) {
      uVar3 = 0xffffffffff25e46a;
    }
    else {
      uVar3 = 0xffffffffa4bbf70c;
    }
  }
  func_0x827d6f10(*(undefined4 *)(DAT_833dfa84 + 0x48),0x26,uVar3);
  func_0x827d6f10(*(undefined4 *)(DAT_833dfa84 + 0x48),0x1a,uVar3);
  return;
}

