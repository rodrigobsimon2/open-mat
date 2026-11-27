// rea decompile_all
// name: FUN_8224cfc0
// address: 0x8224cfc0
// body: available
// range: 0x8224cfc0-0x8224d1e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x8224d1e0 to 0x82efc93c FUN_82efc93c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8224cfc0(undefined8 param_1,ulonglong param_2,undefined8 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  int iVar6;
  undefined1 *puVar7;
  undefined8 uVar1;
  int iVar8;
  longlong lVar9;
  
  puVar2 = (undefined4 *)FUN_82efc8ec();
  puVar2[5] = 0;
  iVar3 = func_0x8279d3b0();
  if (iVar3 == 0) {
    puVar4 = (undefined4 *)func_0x8279dd90(0x1b,1);
  }
  else {
    puVar4 = (undefined4 *)func_0x8279cf88(0x1a4);
  }
  if (puVar4 == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)0x0;
  }
  else {
    func_0x8224b1b0(puVar4,0x10);
    puVar4[100] = 0xffffffff;
    puVar4[0x65] = 0;
    puVar4[0x66] = 0;
    *puVar4 = &UNK_82002100;
    puVar4[0x67] = 0;
    puVar4[0x68] = 0;
  }
  *puVar2 = puVar4;
  func_0x8279fe68(puVar2 + 7,0x40,param_3);
  puVar2[3] = (int)param_2;
  lVar9 = (param_2 & 0x3fffffff) << 2;
  if (0x3fffffff < (param_2 & 0xffffffff)) {
    lVar9 = -1;
  }
  iVar3 = func_0x8279d3b0();
  if (iVar3 == 0) {
    uVar5 = func_0x8279dd90((lVar9 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar5 = func_0x8279cf88(lVar9);
  }
  iVar3 = 0;
  puVar2[1] = uVar5;
  if (0 < (int)puVar2[3]) {
    iVar8 = 0;
    do {
      iVar6 = func_0x8279d3b0();
      if (iVar6 == 0) {
        puVar7 = (undefined1 *)func_0x8279dd90(8,1);
      }
      else {
        puVar7 = (undefined1 *)func_0x8279cf88(0x7c);
      }
      if (puVar7 == (undefined1 *)0x0) {
        puVar7 = (undefined1 *)0x0;
      }
      else {
        uVar5 = *puVar2;
        *(undefined4 **)(puVar7 + 0x28) = puVar2;
        puVar4 = (undefined4 *)(puVar7 + 0x30);
        *(undefined4 *)(puVar7 + 0x30) = 0xffffffff;
        *(undefined4 *)(puVar7 + 0x54) = 0;
        *(undefined4 *)(puVar7 + 0x58) = 0;
        *(undefined4 *)(puVar7 + 0x2c) = uVar5;
        lVar9 = 8;
        *(undefined4 *)(puVar7 + 0x5c) = 0;
        *(undefined4 *)(puVar7 + 0x60) = 1;
        *(undefined4 *)(puVar7 + 100) = 0;
        *(undefined4 *)(puVar7 + 0x68) = 0;
        *(undefined4 *)(puVar7 + 0x6c) = 0;
        *(undefined4 *)(puVar7 + 0x70) = 0;
        *(undefined4 *)(puVar7 + 0x74) = 0;
        *(undefined4 *)(puVar7 + 0x78) = 0;
        *puVar7 = 0xff;
        puVar7[1] = 0;
        *(undefined2 *)(puVar7 + 2) = 0;
        *(undefined4 *)(puVar7 + 4) = 0;
        puVar7[8] = 0;
        do {
          puVar4 = puVar4 + 1;
          *puVar4 = 0;
          lVar9 = lVar9 + -1;
        } while (lVar9 != 0);
      }
      iVar3 = iVar3 + 1;
      *(undefined1 **)(iVar8 + puVar2[1]) = puVar7;
      iVar8 = iVar8 + 4;
    } while (iVar3 < (int)puVar2[3]);
  }
  lVar9 = ((ulonglong)(uint)puVar2[3] & 0x3fffffff) << 2;
  if (0x3fffffff < (uint)puVar2[3]) {
    lVar9 = -1;
  }
  iVar3 = func_0x8279d3b0();
  if (iVar3 == 0) {
    uVar1 = func_0x8279dd90((lVar9 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar1 = func_0x8279cf88(lVar9);
  }
  puVar2[2] = (int)uVar1;
  FUN_82efca20(uVar1,0,puVar2[3] << 2);
  puVar2[4] = param_4;
  puVar2[6] = param_5;
  FUN_82efc93c(puVar2);
  return;
}

