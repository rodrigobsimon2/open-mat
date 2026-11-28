// rea decompile_all
// name: FUN_82cec120
// address: 0x82cec120
// body: available
// range: 0x82cec120-0x82cec1fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cec120(int *param_1,uint *param_2,uint *param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  
  iVar1 = *param_1;
  if (iVar1 != 0) {
    iVar2 = *(int *)(iVar1 + 0x3a50);
    if ((iVar2 < 3) && (iVar2 != -1)) {
      if (iVar2 == 2) {
        if (param_2 != (uint *)0x0) {
          uVar3 = *param_2;
          *param_2 = uVar3 & 0xfffff003 | (-(uint)((uVar3 & 0xffc) < 0xf9c) & 1) * 4 + uVar3 & 0xffc
          ;
        }
        if (param_3 != (uint *)0x0) {
          uVar3 = *param_3;
          *param_3 = uVar3 & 0xfffff003 | (-(uint)((uVar3 & 0xffc) < 0xf9c) & 1) * 4 + uVar3 & 0xffc
          ;
        }
      }
      else {
        piVar4 = (int *)func_0x82ce9d70(param_1,param_2,iVar2 == 0,*(undefined4 *)(iVar1 + 0x3a48));
        func_0x82ce9d70(piVar4,param_3,iVar2 == 1,*(undefined4 *)(*piVar4 + 0x3a48));
      }
    }
  }
  return;
}

