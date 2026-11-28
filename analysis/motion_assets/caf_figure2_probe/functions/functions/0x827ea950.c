// rea decompile_all
// name: FUN_827ea950
// address: 0x827ea950
// body: available
// range: 0x827ea950-0x827eaa9f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_827ea950(undefined8 param_1,ulonglong param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  float *pfVar6;
  ulonglong uVar5;
  
  if ((int)param_1 == 0) {
    return param_2;
  }
  pfVar6 = (float *)func_0x827edfc0(uRam83574a28,param_1);
  uVar4 = (longlong)((float)((param_2 & 0xffffffff) >> 8 & 0xff) * *pfVar6) & 0xff;
  uVar1 = ((longlong)((float)((param_2 & 0xffff00ff) >> 0x10 & 0xff) * pfVar6[1]) & 0xffU) << 0x10;
  uVar2 = ((longlong)((float)((param_2 & 0xff0000ff) >> 0x18) * pfVar6[2]) & 0xffU) << 0x18;
  uVar3 = (longlong)((float)(param_2 & 0xff) * pfVar6[3]) & 0xff;
  uVar5 = uVar2 | uVar1 | uVar4 << 8 | uVar3;
  if (uVar4 == 0) {
    uVar5 = uVar2 | uVar1 | uVar3 | 0x100;
  }
  if ((uVar5 & 0xff0000) == 0) {
    uVar5 = uVar5 & 0xffffffffff00ffff | 0x10000;
  }
  if ((uVar5 & 0xff000000) == 0) {
    uVar5 = uVar5 & 0xffffff | 0x1000000;
  }
  if ((uVar5 & 0xff) == 0) {
    uVar5 = uVar5 & 0xffffffffffffff00 | 1;
  }
  return uVar5;
}

