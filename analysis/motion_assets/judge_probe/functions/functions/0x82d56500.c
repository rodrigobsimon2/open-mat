// rea decompile_all
// name: FUN_82d56500
// address: 0x82d56500
// body: available
// range: 0x82d56500-0x82d5667f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d56500(int param_1,longlong param_2)

{
  bool bVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  
  uVar3 = param_2 - 5;
  *(int *)(param_1 + 0x40) = (int)param_2;
  if ((uVar3 & 0xffffffff) < 4) {
    bVar1 = (int)uVar3 != 0;
    if (param_2 == 6 && bVar1) {
      uVar3 = func_0x82220188(0x110);
      if ((uVar3 & 0xffffffff) != 0) {
        uVar2 = func_0x82e8c700(uVar3,param_1);
        func_0x82de8600(param_1 + 0x18,uVar2);
        return;
      }
      func_0x82de8600(param_1 + 0x18,0);
      return;
    }
    if (uVar3 == 2 && bVar1) {
      uVar3 = func_0x82220188(0xd0);
      if ((uVar3 & 0xffffffff) != 0) {
        uVar2 = func_0x82e8c240(uVar3,param_1);
        func_0x82de8600(param_1 + 0x18,uVar2);
        return;
      }
      func_0x82de8600(param_1 + 0x18,0);
      return;
    }
    if (!bVar1) {
      uVar3 = func_0x82220188(0xd0);
      if ((uVar3 & 0xffffffff) != 0) {
        uVar2 = func_0x82e8d270(uVar3,param_1);
        func_0x82de8600(param_1 + 0x18,uVar2);
        return;
      }
      func_0x82de8600(param_1 + 0x18,0);
      return;
    }
    uVar3 = func_0x82220188(0x70);
    if ((uVar3 & 0xffffffff) == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = func_0x82e8bdf0(uVar3,param_1);
    }
    func_0x82de8600(param_1 + 0x18,uVar2);
  }
  return;
}

