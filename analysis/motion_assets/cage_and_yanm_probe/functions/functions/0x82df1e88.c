// rea decompile_all
// name: FUN_82df1e88
// address: 0x82df1e88
// body: available
// range: 0x82df1e88-0x82df1f27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e8955c3b604cc04a2a6585b056d4fe12790b60984f0e3690192c9bb1b210905a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/cage_and_yanm_probe/seeds.tsv (sha256 2a37ddcaeb963077828c787af6c8a87ba6114f8a8d56323462b74dd9ab03ebd4: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82df1e88(int param_1)

{
  uint uVar1;
  float fVar2;
  float *pfVar3;
  int iVar4;
  uint uVar5;
  longlong lVar6;
  
  uVar5 = 4;
  pfVar3 = (float *)(param_1 + 0x1e8);
  lVar6 = 0x10;
  do {
    iVar4 = ((int)uVar5 >> 3) + (uint)((int)uVar5 < 0 && (uVar5 & 7) != 0) + param_1;
    uVar1 = 1 << (uVar5 + (((int)uVar5 >> 3) + (uint)((int)uVar5 < 0 && (uVar5 & 7) != 0)) * -8 &
                 0x3f);
    if (((((*(byte *)(iVar4 + 0x50) & uVar1) == 0) && ((*(byte *)(iVar4 + 0x53) & uVar1) == 0)) &&
        (0.0 < *pfVar3)) &&
       (fVar2 = -(DAT_833c80f0 * DAT_8333a044 - *pfVar3), *pfVar3 = fVar2, fVar2 < 0.0)) {
      *pfVar3 = 0.0;
    }
    pfVar3 = pfVar3 + 1;
    uVar5 = uVar5 + 1;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  return;
}

