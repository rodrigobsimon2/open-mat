// rea decompile_all
// name: entry
// address: 0x8223ae58
// body: available
// range: 0x8223ae58-0x8223af27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined4 *param_1,longlong param_2,undefined4 *param_3)

{
  bool bVar1;
  undefined4 uVar2;
  ulonglong uVar3;
  
  uVar3 = param_2 - 2;
  *param_1 = 0;
  param_1[6] = 0;
  param_1[5] = 0;
  param_1[4] = 0;
  param_1[7] = 0x3f800000;
  param_1[10] = 0;
  param_1[9] = 0;
  param_1[8] = 0;
  param_1[0xb] = 0x3f800000;
  if (3 < (uVar3 & 0xffffffff)) {
    return;
  }
  bVar1 = (int)uVar3 != 0;
  if (param_2 == 3 && bVar1) {
    *param_1 = 1;
    param_1[4] = *param_3;
    param_1[5] = 0x3f800000;
    return;
  }
  if (uVar3 == 2 && bVar1) {
    *param_1 = 2;
    param_1[4] = *param_3;
    param_1[5] = 0;
    uVar2 = param_3[1];
    param_1[9] = 0x3f800000;
    param_1[8] = uVar2;
    return;
  }
  if (!bVar1) {
    *param_1 = 1;
    param_1[4] = *param_3;
    param_1[5] = 0;
    return;
  }
  *param_1 = 2;
  param_1[4] = *param_3;
  param_1[5] = 0x3f800000;
  uVar2 = param_3[1];
  param_1[9] = 0;
  param_1[8] = uVar2;
  return;
}

