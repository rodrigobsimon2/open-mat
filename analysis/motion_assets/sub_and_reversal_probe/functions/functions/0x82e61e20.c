// rea decompile_all
// name: FUN_82e61e20
// address: 0x82e61e20
// body: available
// range: 0x82e61e20-0x82e61f2f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: bedc63f0e7944ecf028eda00b15ab1d409dfacf888932f09c099f2f1aea83d2d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_and_reversal_probe/seeds.tsv (sha256 0e8eddfc4b120f0b18d5296a24432d09765d84431f6c041ecc50f0397a9f20ee: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82e61e20(int *param_1)

{
  int iVar2;
  longlong lVar1;
  longlong lVar3;
  
  iVar2 = func_0x82c911b0(*(undefined4 *)(*param_1 + 0x426c));
  if (param_1[9] != iVar2) {
    lVar1 = func_0x82d70fb0(param_1[4]);
    lVar3 = (ulonglong)(uint)param_1[4] - lVar1;
    if ((lVar1 - 3U & 0xffffffff) < 6) {
      if ((int)(lVar1 - 3U) == 0) {
        return lVar3 + 4;
      }
      if (lVar1 == 4) {
        return lVar3 + 3;
      }
      if (lVar1 == 5) {
        return lVar3 + 7;
      }
      if (lVar1 != 6) {
        if (lVar1 != 7) {
          return lVar3 + 6;
        }
        return lVar3 + 5;
      }
      return lVar3 + 8;
    }
  }
  return (ulonglong)(uint)param_1[4];
}

