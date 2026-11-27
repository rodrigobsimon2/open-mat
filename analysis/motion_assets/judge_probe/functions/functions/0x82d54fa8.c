// rea decompile_all
// name: FUN_82d54fa8
// address: 0x82d54fa8
// body: available
// range: 0x82d54fa8-0x82d550fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82d54fa8(undefined4 *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  
  iVar1 = *(int *)(param_2 + 0x24);
  iVar2 = *(int *)(param_2 + 0x10);
  *(undefined2 *)param_1 = 0xffff;
  *(undefined1 *)((int)param_1 + 2) = 10;
  param_1[1] = 1;
  iVar1 = *(int *)(iVar1 + 8);
  param_1[2] = 0;
  puVar8 = (undefined4 *)(iVar1 + iVar2 * 0x10);
  if (iVar2 == 6) {
LAB_82d55080:
    iVar2 = FUN_82d54df0();
    puVar7 = (undefined4 *)*puVar8;
    iVar1 = 0xc;
    iVar3 = puVar8[1] - (int)puVar7;
    if (iVar2 != 0) {
      if (1 < (uint)(iVar3 / 0xc)) {
LAB_82d5505c:
        uVar6 = puVar7[3];
        uVar5 = puVar7[4];
        uVar4 = puVar7[5];
        goto LAB_82d550d4;
      }
      puVar7 = &DAT_82130000;
      iVar1 = 0xc;
      func_0x823cae30(0xffffffff8213303c);
    }
    if (iVar3 / iVar1 == 0) {
      puVar7 = &DAT_82130000;
      func_0x823cae30(0xffffffff8213303c);
    }
  }
  else if (iVar2 == 8) {
LAB_82d55028:
    iVar1 = FUN_82d54df0();
    puVar7 = (undefined4 *)*puVar8;
    if (iVar1 != 0) {
      if ((uint)((puVar8[1] - (int)puVar7) / 0xc) < 2) {
        puVar7 = &DAT_82130000;
        func_0x823cae30(0xffffffff8213303c);
      }
      goto LAB_82d5505c;
    }
    if ((puVar8[1] - (int)puVar7) / 0xc == 0) {
      func_0x823cae30(0xffffffff8213303c);
      goto LAB_82d55080;
    }
  }
  else {
    puVar7 = (undefined4 *)*puVar8;
    if ((puVar8[1] - (int)puVar7) / 0xc == 0) {
      func_0x823cae30(0xffffffff8213303c);
      goto LAB_82d55028;
    }
  }
  uVar6 = *puVar7;
  uVar5 = puVar7[1];
  uVar4 = puVar7[2];
LAB_82d550d4:
  *param_1 = uVar6;
  param_1[1] = uVar5;
  param_1[2] = uVar4;
  return param_1;
}

