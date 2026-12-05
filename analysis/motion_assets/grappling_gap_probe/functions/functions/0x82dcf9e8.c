// rea decompile_all
// name: FUN_82dcf9e8
// address: 0x82dcf9e8
// body: available
// range: 0x82dcf9e8-0x82dcfb1b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82dcf9e8(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                   undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  int iVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  undefined8 uStack00000020;
  undefined8 uStack00000028;
  undefined8 uStack00000030;
  undefined8 uStack00000038;
  undefined8 uStack00000040;
  undefined8 uStack00000048;
  undefined8 uStack00000050;
  uint in_stack_00000074;
  int in_stack_0000007c;
  
  uStack00000020 = param_2;
  uStack00000028 = param_3;
  uStack00000030 = param_4;
  uStack00000038 = param_5;
  uStack00000040 = param_6;
  uStack00000048 = param_7;
  uStack00000050 = param_8;
  iVar1 = FUN_82b9c8a8(param_1,&stack0x00000020);
  if (iVar1 != 0) {
    dVar2 = (double)func_0x82ef2470();
    dVar2 = -dVar2;
    dVar3 = (double)func_0x82c73618(param_1);
    dVar3 = (double)(float)(dVar3 * dVar2);
    dVar2 = (double)((float)(*(ushort *)(iVar1 + 0x28) & 0x7f) * 0.01);
    if (in_stack_00000074 < 4) {
      if (in_stack_00000074 == 1) {
        iVar1 = 0x22d;
      }
      else if (in_stack_00000074 == 2) {
        iVar1 = 0x22f;
      }
      else if (in_stack_00000074 == 0) {
        iVar1 = (-(uint)(in_stack_0000007c != 0) & 2) + 0x229;
        if (iVar1 == 0x477) {
          return 0.0;
        }
      }
      else {
        iVar1 = 0x231;
      }
      dVar4 = (double)func_0x82edbfd8(DAT_83576fd0,iVar1);
      dVar3 = (double)(float)(dVar4 * dVar3);
      FUN_82c79db8(dVar3,dVar2,param_1);
      return dVar3;
    }
  }
  return 0.0;
}

