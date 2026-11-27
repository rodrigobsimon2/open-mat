// rea decompile_all
// name: entry
// address: 0x82d93768
// body: available
// range: 0x82d93768-0x82d93877 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 055b7e3a179519bdc1f0dd03f164d0b26e7ae5be75e721640722c1603f457c50
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ai_tree_probe/seeds.tsv (sha256 73699ca58ecaef098535245f5c3254dd9d287c1de09921511bbbdb74bed393ba: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = 0;
  if (0 < *(int *)(param_1 + 8)) {
    iVar6 = 0;
    iVar3 = 0x26;
    do {
      iVar5 = iVar6 + *(int *)(param_1 + 4);
      if (*(int *)(iVar5 + 0x1c) != 0) {
        *(undefined4 *)(iVar5 + 0xc) = 0;
        sVar1 = *(short *)(iVar3 + *(int *)(param_1 + 4) + -2);
        if (-1 < sVar1) {
          if (sVar1 < 10) {
            iVar5 = iVar6 + *(int *)(param_1 + 4);
            *(uint *)(iVar5 + 0xc) =
                 (uint)*(ushort *)(*(int *)(param_2 + 0x3954) + sVar1 * 2 + -2) +
                 *(int *)(iVar5 + 0xc);
          }
          else {
            iVar5 = iVar6 + *(int *)(param_1 + 4);
            *(uint *)(iVar5 + 0xc) =
                 (uint)*(byte *)(*(int *)(param_2 + 0x3954) + (int)sVar1 + 0x13) +
                 *(int *)(iVar5 + 0xc);
          }
        }
        sVar1 = *(short *)(iVar3 + *(int *)(param_1 + 4));
        if (-1 < sVar1) {
          iVar5 = iVar6 + *(int *)(param_1 + 4);
          if (sVar1 < 10) {
            uVar4 = (uint)*(ushort *)(*(int *)(param_2 + 0x3954) + sVar1 * 2 + -2);
          }
          else {
            uVar4 = (uint)*(byte *)(*(int *)(param_2 + 0x3954) + (int)sVar1 + 0x13);
          }
          *(uint *)(iVar5 + 0xc) = uVar4 + *(int *)(iVar5 + 0xc);
        }
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + 0x34;
      iVar6 = iVar6 + 0x34;
    } while (iVar2 < *(int *)(param_1 + 8));
  }
  return;
}

