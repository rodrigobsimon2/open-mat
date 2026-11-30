// rea decompile_all
// name: FUN_82d814a0
// address: 0x82d814a0
// body: available
// range: 0x82d814a0-0x82d81567 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 489f24eeed766608970dcfb5e49da8c25df4c9c0821b4a6033792560a9448545
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_ik_probe/seeds.tsv (sha256 9739eee7625f677b7c45a8622a01356f7892cb8a383a0514a38b5a0fd7c28ad8: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d814a0(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  if ((-1 < param_3) && (param_3 < 5)) {
    if (param_2 == 0x10) {
      iVar1 = *(int *)(param_1 + 0x6ee4);
    }
    else {
      if (param_2 < 0) {
        return;
      }
      if (0xf < param_2) {
        return;
      }
      iVar1 = *(int *)((param_2 + 0x1bbb) * 4 + param_1);
    }
    if (iVar1 != 0) {
      iVar1 = param_3 * 0xb0 + iVar1;
      *(undefined4 *)(iVar1 + 0xd30) = 0;
      *(undefined4 *)(iVar1 + 0xd34) = 0xffffffff;
      *(undefined4 *)(iVar1 + 0xdd0) = DAT_8333ab78;
      *(undefined4 *)(iVar1 + 0xdd4) = DAT_8333ab7c;
      *(undefined4 *)(iVar1 + 0xdd8) = DAT_8333ab80;
      func_0x82c1e778(iVar1 + 0xd40);
      FUN_82d7dea8(param_1,param_3);
    }
  }
  return;
}

