// rea decompile_all
// name: FUN_82e80570
// address: 0x82e80570
// body: available
// range: 0x82e80570-0x82e8076f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fad15869365f2b8afade26ed2202f9688443486c2303621e3c8da5a86a90038
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_brain_probe/seeds.tsv (sha256 480c2545935a63211de9ff8e92744455f773dbf84825e16df1373d80c178c738: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e80570(undefined4 *param_1,undefined4 param_2)

{
  int iVar2;
  ulonglong uVar1;
  undefined4 uVar3;
  
  *param_1 = param_2;
  param_1[1] = 1;
  param_1[2] = 1;
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    uVar1 = func_0x8279dd90(4,1);
  }
  else {
    uVar1 = func_0x8279cf88(0x38);
  }
  if ((uVar1 & 0xffffffff) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x82e7ede0(uVar1,*param_1);
  }
  param_1[3] = uVar3;
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    uVar1 = func_0x8279dd90(5,1);
  }
  else {
    uVar1 = func_0x8279cf88(0x4c);
  }
  if ((uVar1 & 0xffffffff) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x82e7d0c8(uVar1,*param_1);
  }
  param_1[4] = uVar3;
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    uVar1 = func_0x8279dd90(3,1);
  }
  else {
    uVar1 = func_0x8279cf88(0x2c);
  }
  if ((uVar1 & 0xffffffff) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x82e7d738(uVar1,*param_1);
  }
  param_1[5] = uVar3;
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    uVar1 = func_0x8279dd90(3,1);
  }
  else {
    uVar1 = func_0x8279cf88(0x30);
  }
  if ((uVar1 & 0xffffffff) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x82e800f8(uVar1,*param_1);
  }
  param_1[6] = uVar3;
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    uVar1 = func_0x8279dd90(3,1);
  }
  else {
    uVar1 = func_0x8279cf88(0x30);
  }
  if ((uVar1 & 0xffffffff) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x82e7dfd8(uVar1,*param_1);
  }
  param_1[7] = uVar3;
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    uVar1 = func_0x8279dd90(3,1);
  }
  else {
    uVar1 = func_0x8279cf88(0x28);
  }
  if ((uVar1 & 0xffffffff) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x82e7e428(uVar1,*param_1);
  }
  param_1[8] = uVar3;
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    uVar1 = func_0x8279dd90(3,1);
  }
  else {
    uVar1 = func_0x8279cf88(0x28);
  }
  if ((uVar1 & 0xffffffff) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x82e7e8f0(uVar1,*param_1);
  }
  param_1[9] = uVar3;
  return param_1;
}

