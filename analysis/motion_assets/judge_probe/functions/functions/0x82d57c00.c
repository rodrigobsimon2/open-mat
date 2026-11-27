// rea decompile_all
// name: FUN_82d57c00
// address: 0x82d57c00
// body: available
// range: 0x82d57c00-0x82d57cef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d57c00(undefined4 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  longlong lVar4;
  undefined8 uStack00000020;
  undefined8 uStack00000028;
  undefined8 uStack00000030;
  undefined1 auStack_20 [8];
  
  puVar2 = (undefined4 *)&stack0x0000001c;
  lVar4 = 6;
  puVar3 = param_1;
  do {
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
    *puVar3 = *puVar2;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  uStack00000030._4_4_ = (int)param_4;
  uStack00000020 = param_2;
  uStack00000028 = param_3;
  uStack00000030 = param_4;
  if (uStack00000030._4_4_ == 0) {
    func_0x8274a0d8(DAT_833c8100,0xffffffff82d56fc8,param_1);
  }
  else {
    puVar2 = param_1 + 0x18;
    param_1[0x38] = *(undefined4 *)(uStack00000030._4_4_ + 0xe0);
    lVar4 = 0x20;
    param_1[0x39] = *(undefined4 *)(uStack00000030._4_4_ + 0xe4);
    do {
      *puVar2 = *(undefined4 *)((uStack00000030._4_4_ - (int)param_1) + (int)puVar2);
      puVar2 = puVar2 + 1;
      lVar4 = lVar4 + -1;
    } while (lVar4 != 0);
    param_1[9] = 1;
    param_1[0x17] = 0;
  }
  FUN_82d574d0(param_1);
  uVar1 = func_0x82757f60(0);
  puVar2 = (undefined4 *)func_0x8225f700(auStack_20,uVar1);
  param_1[0x3c] = *puVar2;
  param_1[0x3d] = puVar2[1];
  param_1[8] = 1;
  return;
}

