// rea decompile_all
// name: FUN_82d54bd8
// address: 0x82d54bd8
// body: available
// range: 0x82d54bd8-0x82d54d53 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d54bd8(void)

{
  int iVar2;
  int iVar3;
  ulonglong uVar1;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined1 auStack_50 [80];
  
  iVar2 = FUN_82efc90c();
  uVar4 = DAT_835749c4;
  iVar3 = func_0x8224a5b8(DAT_835749c4,0xffffffff8214f554,auStack_50);
  if ((iVar3 != 0) && (uVar1 = func_0x8224c598(uVar4,auStack_50,0), (uVar1 & 0xffffffff) != 0)) {
    uVar4 = func_0x82249e18();
    *(undefined4 *)(iVar2 + 0x24) = uVar4;
    func_0x8224bc88(DAT_835749c4,uVar1);
  }
  uVar4 = DAT_835749c4;
  iVar3 = func_0x8224a5b8(DAT_835749c4,0xffffffff8214f548,auStack_50);
  if ((iVar3 != 0) && (uVar1 = func_0x8224c598(uVar4,auStack_50,0), (uVar1 & 0xffffffff) != 0)) {
    uVar4 = func_0x82249e18();
    *(undefined4 *)(iVar2 + 0x28) = uVar4;
    func_0x8224bc88(DAT_835749c4,uVar1);
  }
  uVar4 = DAT_835749c4;
  iVar3 = func_0x8224a5b8(DAT_835749c4,0xffffffff8214f53c,auStack_50);
  if ((iVar3 != 0) && (uVar1 = func_0x8224c598(uVar4,auStack_50,0), (uVar1 & 0xffffffff) != 0)) {
    puVar5 = (undefined4 *)func_0x82249e18();
    *(undefined4 **)(iVar2 + 0x2c) = puVar5;
    *(undefined4 **)(iVar2 + 0x30) = puVar5 + 1;
    *(undefined4 *)(iVar2 + 0x34) = *puVar5;
    func_0x8224bc88(DAT_835749c4,uVar1);
  }
  uVar4 = DAT_835749c4;
  iVar3 = func_0x8224a5b8(DAT_835749c4,0xffffffff8214f530,auStack_50);
  if ((iVar3 != 0) && (uVar1 = func_0x8224c598(uVar4,auStack_50,0), (uVar1 & 0xffffffff) != 0)) {
    puVar5 = (undefined4 *)func_0x82249e18();
    *(undefined4 **)(iVar2 + 0x38) = puVar5;
    *(undefined4 **)(iVar2 + 0x3c) = puVar5 + 1;
    *(undefined4 *)(iVar2 + 0x40) = *puVar5;
    func_0x8224bc88(DAT_835749c4,uVar1);
  }
  return;
}

