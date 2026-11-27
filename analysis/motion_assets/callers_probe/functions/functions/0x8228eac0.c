// rea decompile_all
// name: FUN_8228eac0
// address: 0x8228eac0
// body: available
// range: 0x8228eac0-0x8228ec67 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_8228eac0(int param_1,int param_2)

{
  int iVar1;
  undefined8 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iStack00000014;
  int iStack0000001c;
  
  if (param_2 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = *(int *)(param_2 + 0x10);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else if (*(int *)(iVar1 + 0x28) == 0) {
      uVar2 = 0;
    }
    else {
      *(undefined4 *)(param_1 + 0x3b4) = 0;
      *(undefined4 *)(param_1 + 0x3bc) = 0;
      iStack00000014 = param_1;
      iStack0000001c = param_2;
      uVar3 = FUN_827a4b28(**(undefined4 **)(iVar1 + 0x28),0,0,0);
      func_0x8223a178((double)*(float *)(iStack00000014 + 0x484),iStack00000014 + 0xc0);
      func_0x822884e0(0,iStack00000014 + 0xc0,uVar3,0xffffffff82140000,0,0);
      func_0x8228a408(0,iStack00000014 + 0xb0,*(undefined4 *)(iVar1 + 0x2c));
      if (*(int *)(iStack00000014 + 0x3b0) == 0) {
        uVar2 = 1;
      }
      else if (*(int *)(iVar1 + 0x20) == 0) {
        uVar2 = 1;
      }
      else {
        uVar3 = FUN_827a4b28(**(undefined4 **)(iVar1 + 0x20),0,0,0);
        uVar4 = FUN_827a4b28(**(undefined4 **)(iVar1 + 0x24),0,0,0);
        func_0x8223a178((double)*(float *)(iStack00000014 + 0x484),
                        *(undefined4 *)(iStack00000014 + 0x3b0));
        func_0x822884e0(0,*(undefined4 *)(iStack00000014 + 0x3b0),uVar3,0xffffffff82140000,uVar4,
                        *(undefined4 *)(iStack00000014 + 0x480));
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}

