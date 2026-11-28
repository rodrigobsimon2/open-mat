// rea decompile_all
// name: FUN_827ea850
// address: 0x827ea850
// body: available
// range: 0x827ea850-0x827ea94f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_827ea850(undefined8 param_1,ulonglong param_2)

{
  undefined8 uVar1;
  short sVar2;
  ulonglong uVar3;
  
  uVar1 = FUN_82efc908();
  sVar2 = func_0x827edec0(uRam83574a28,uVar1,2);
  uVar3 = (param_2 & 0xffffffff) >> 8 & 0xff;
  if (((longlong)sVar2 & 0xffffffffU) < uVar3) {
    param_2 = ((longlong)sVar2 & 0xffU) << 8 | param_2 & 0xffffffffffff00ff;
  }
  else if (uVar3 == 0) {
    param_2 = param_2 & 0xffffffffffff00ff | 0x100;
  }
  sVar2 = func_0x827edec0(uRam83574a28,uVar1,1);
  uVar3 = (param_2 & 0xffffffff) >> 0x10 & 0xff;
  if (((longlong)sVar2 & 0xffffffffU) < uVar3) {
    param_2 = ((longlong)sVar2 & 0xffU) << 0x10 | param_2 & 0xffffffffff00ffff;
  }
  else if (uVar3 == 0) {
    param_2 = param_2 & 0xffffffffff00ffff | 0x10000;
  }
  sVar2 = func_0x827edec0(uRam83574a28,uVar1,0);
  uVar3 = (param_2 & 0xffffffff) >> 0x18;
  if (((longlong)sVar2 & 0xffffffffU) < uVar3) {
    param_2 = ((longlong)sVar2 & 0xffU) << 0x18 | param_2 & 0xffffffff00ffffff;
  }
  else if (uVar3 == 0) {
    param_2 = param_2 & 0xffffff | 0x1000000;
  }
  sVar2 = func_0x827edec0(uRam83574a28,uVar1,3);
  if (((longlong)sVar2 & 0xffffffffU) < (param_2 & 0xff)) {
    param_2 = param_2 & 0xffffff00 | (longlong)sVar2 & 0xffffffff000000ffU;
  }
  else if ((param_2 & 0xff) == 0) {
    param_2 = param_2 & 0xffffffffffffff00 | 1;
  }
  return param_2;
}

