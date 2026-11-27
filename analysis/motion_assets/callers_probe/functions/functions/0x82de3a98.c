// rea decompile_all
// name: FUN_82de3a98
// address: 0x82de3a98
// body: available
// range: 0x82de3a98-0x82de3c13 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82de3a98(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  undefined8 uVar4;
  undefined4 *puVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  
  lVar1 = FUN_82efc8f0();
  iVar7 = (int)lVar1;
  iVar6 = (int)param_2 * 0xc + iVar7;
  if ((*(int *)(iVar6 + 0xc) != 0) && (*(int *)(iVar6 + 0x10) != 0)) {
    uVar2 = FUN_827a4b28(*(int *)(iVar6 + 0xc),0,0,0);
    uVar3 = FUN_827a4b28(*(undefined4 *)(iVar6 + 0x10),0,0,0);
    lVar10 = (param_2 + 9U & 0x3fffffff) * 4;
    *(undefined4 *)(iVar7 + 8) = 0x1d;
    lVar12 = 0;
    if (*(int *)((int)lVar10 + iVar7) == 0) {
      puVar5 = (undefined4 *)func_0x827a9df0(0x27f0);
      if (puVar5 == (undefined4 *)0x0) {
        puVar9 = (undefined4 *)0x0;
      }
      else {
        puVar9 = puVar5 + 4;
        *puVar5 = 0x1d;
        lVar11 = 0x1c;
        puVar5 = puVar9;
        do {
          func_0x82248818(puVar5);
          puVar5[0x54] = 0;
          puVar5[0x55] = 0;
          lVar11 = lVar11 + -1;
          puVar5[0x56] = 0;
          puVar5 = puVar5 + 0x58;
        } while (-1 < lVar11);
      }
      func_0x82de3920(lVar10 + lVar1,puVar9);
    }
    iVar6 = func_0x82b32140(DAT_8344a8b8);
    if ((iVar6 != 0) && (iVar7 = func_0x82d41b70(), iVar7 == 0)) {
      puVar5 = (undefined4 *)(iVar6 + 0x18);
      do {
        puVar5 = puVar5 + 1;
        func_0x82de32f8(lVar1,param_2,lVar12,*puVar5,uVar2,uVar3,param_3);
        lVar12 = lVar12 + 1;
      } while ((int)lVar12 < 0x1c);
    }
    piVar8 = (int *)func_0x8228e160();
    if (*piVar8 != 0) {
      func_0x8228e160();
      uVar4 = func_0x82bfc308();
      func_0x82de32f8(lVar1,param_2,0x1c,uVar4,uVar2,uVar3,param_3);
    }
  }
  return;
}

