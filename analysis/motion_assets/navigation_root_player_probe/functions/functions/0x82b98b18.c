// rea decompile_all
// name: FUN_82b98b18
// address: 0x82b98b18
// body: available
// range: 0x82b98b18-0x82b98c63 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d432542687c9a4e352db95efd92f608551191b01ba67b1e37db9de9b5d335462
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_player_probe/seeds.tsv (sha256 f741489211662300ff031e53017eaf98847df97bd6658155bc62d01adda65390: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b98b18(int *param_1,longlong param_2)

{
  int iVar1;
  int iVar2;
  ulonglong uVar3;
  longlong lVar4;
  longlong lVar5;
  double dVar6;
  
  if (0.0 <= DAT_8333a154) {
    return;
  }
  iVar2 = param_1[0x199] * 4;
  if (0.0 <= *(float *)(&DAT_8333a20c + iVar2)) {
    return;
  }
  iVar1 = *(int *)(*(int *)((int)((param_2 + 0x1bbbU & 0xffffffff) << 2) + (int)param_1) + 0xb64);
  if ((0.0 <= *(float *)(&DAT_8333a214 + iVar2)) && (iVar1 == 0)) {
    return;
  }
  if ((0.0 <= *(float *)(&DAT_8333a21c + iVar2)) && (iVar1 == 1)) {
    return;
  }
  if ((0.0 <= *(float *)(&DAT_8333a224 + iVar2)) && (iVar1 == 2)) {
    return;
  }
  if (0.0 <= (float)param_1[0x1af3]) {
    return;
  }
  param_2 = param_2 * 0xb;
  lVar4 = 8;
  lVar5 = 3;
  dVar6 = (double)(*(float *)((int)((param_2 + 0x1a43U & 0xffffffff) << 2) + (int)param_1) *
                   *(float *)((int)((param_2 + 0x1a42U & 0xffffffff) << 2) + (int)param_1) *
                   *(float *)((int)((param_2 + 0x1a44U & 0xffffffff) << 2) + (int)param_1) *
                   *(float *)((int)((param_2 + 0x1a45U & 0xffffffff) << 2) + (int)param_1) *
                   *(float *)((int)((param_2 + 0x1a46U & 0xffffffff) << 2) + (int)param_1) *
                   *(float *)((int)((param_2 + 0x1a47U & 0xffffffff) << 2) + (int)param_1) *
                   *(float *)((int)((param_2 + 0x1a48U & 0xffffffff) << 2) + (int)param_1) *
                  *(float *)((int)((param_2 + 0x1a49U & 0xffffffff) << 2) + (int)param_1));
  do {
    uVar3 = param_2 + 0x1a42U + lVar4;
    lVar4 = lVar4 + 1;
    dVar6 = (double)(float)((double)*(float *)((int)((uVar3 & 0xffffffff) << 2) + (int)param_1) *
                           dVar6);
    lVar5 = lVar5 + -1;
  } while (lVar5 != 0);
                    /* WARNING: Could not recover jumptable at 0x82b98c60. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*param_1 + 0x1f8))(dVar6);
  return;
}

