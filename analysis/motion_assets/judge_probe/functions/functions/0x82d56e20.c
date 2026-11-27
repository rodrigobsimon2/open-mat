// rea decompile_all
// name: FUN_82d56e20
// address: 0x82d56e20
// body: available
// range: 0x82d56e20-0x82d56f3b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d56e20(void)

{
  int iVar1;
  int iVar2;
  int iVar4;
  undefined8 uVar3;
  undefined4 uVar5;
  undefined4 *puVar6;
  longlong lVar7;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  
  iVar4 = FUN_82efc8fc();
  uVar3 = func_0x8279c6c8();
  func_0x8279d358(0x11);
  local_60 = 0;
  local_5c = 0;
  puVar6 = (undefined4 *)(iVar4 + 0x5c);
  local_58 = 0;
  lVar7 = 0x20;
  local_4c = 0;
  local_48 = 0;
  iVar1 = *(int *)(iVar4 + 0x10);
  iVar2 = *(int *)(iVar4 + 0x14);
  local_50 = (undefined4)
             ((((longlong)(int)(iVar2 + 0xfU & 0xfffffff0) *
                (longlong)(int)(((iVar1 + 0x4fU) / 0x50) * 0x50) & 0x3fffffffU) << 2) / 0x1400);
  do {
    uVar5 = func_0x8236e658(iVar1,iVar2,1,2,0,0x18280186,0,3);
    lVar7 = lVar7 + -1;
    puVar6 = puVar6 + 1;
    *puVar6 = uVar5;
  } while (lVar7 != 0);
  uVar5 = func_0x8236e778(iVar1,iVar2,0x18280186,0,&local_60);
  *(undefined4 *)(iVar4 + 0xe0) = uVar5;
  uVar5 = func_0x8236e778(iVar1,iVar2,0x2d200196,0,&local_50);
  *(undefined4 *)(iVar4 + 0xe4) = uVar5;
  *(undefined4 *)(iVar4 + 0x5c) = 1;
  *(undefined4 *)(iVar4 + 0x24) = 1;
  func_0x8279d358(uVar3);
  return;
}

