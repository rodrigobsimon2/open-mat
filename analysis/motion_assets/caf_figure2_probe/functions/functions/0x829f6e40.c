// rea decompile_all
// name: FUN_829f6e40
// address: 0x829f6e40
// body: available
// range: 0x829f6e40-0x829f6f4b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829f6e40(int *param_1)

{
  undefined4 uVar1;
  ulonglong uVar2;
  longlong lVar3;
  
  lVar3 = 0;
  do {
    if (((int)lVar3 == 0xb) || ((int)lVar3 == 0xc)) {
      (**(code **)(*param_1 + 0x18))(param_1,lVar3,0,0,1,0);
    }
    else {
      (**(code **)(*param_1 + 0x14))(param_1,lVar3,0,0);
    }
    uVar1 = uRam8344a8ac;
    lVar3 = lVar3 + 1;
  } while ((int)lVar3 < 0xd);
  func_0x82b29b88(uRam8344a8ac,0x11);
  func_0x82b29c10(uVar1,0x6c772763);
  uVar2 = func_0x82b29cb0(uVar1,0x42dfaff6,0);
  if ((uVar2 & 0xffffffff) != 0) {
    func_0x827a0a78(param_1 + 0x1a5,0x40,uVar2);
  }
  (**(code **)(*param_1 + 0x14))(param_1,0xd,param_1 + 0x1a5,1);
  return;
}

