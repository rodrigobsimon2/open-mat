// rea decompile_all
// name: FUN_82de3d40
// address: 0x82de3d40
// body: available
// range: 0x82de3d40-0x82de3ec7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82de3d40(void)

{
  int *piVar1;
  int *piVar5;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  undefined8 uVar4;
  int *piVar10;
  longlong lVar11;
  undefined4 *puVar12;
  longlong lVar13;
  
  piVar5 = (int *)FUN_82efc8e8();
  piVar10 = piVar5 + 9;
  lVar11 = 0;
  piVar1 = piVar5;
  do {
    iVar7 = piVar1[3];
    if ((iVar7 != 0) && (piVar1[4] != 0)) {
      uVar2 = FUN_827a4b28(iVar7,0,0,0);
      uVar3 = FUN_827a4b28(piVar1[4],0,0,0);
      piVar5[2] = 0x1d;
      if (*piVar10 == 0) {
        puVar6 = (undefined4 *)func_0x827a9df0(0x27f0);
        if (puVar6 == (undefined4 *)0x0) {
          puVar12 = (undefined4 *)0x0;
        }
        else {
          puVar12 = puVar6 + 4;
          *puVar6 = 0x1d;
          lVar13 = 0x1c;
          puVar6 = puVar12;
          do {
            func_0x82248818(puVar6);
            puVar6[0x54] = 0;
            puVar6[0x55] = 0;
            lVar13 = lVar13 + -1;
            puVar6[0x56] = 0;
            puVar6 = puVar6 + 0x58;
          } while (-1 < lVar13);
        }
        if (*piVar10 != 0) {
          func_0x82de3830(*piVar10,3);
        }
        *piVar10 = (int)puVar12;
      }
      iVar7 = func_0x82b32140(DAT_8344a8b8);
      if ((iVar7 != 0) && (iVar8 = func_0x82d41b70(), iVar8 == 0)) {
        lVar13 = 0;
        puVar6 = (undefined4 *)(iVar7 + 0x18);
        do {
          puVar6 = puVar6 + 1;
          func_0x82de32f8(piVar5,lVar11,lVar13,*puVar6,uVar2,uVar3,1);
          lVar13 = lVar13 + 1;
        } while ((int)lVar13 < 0x1c);
      }
      piVar9 = (int *)func_0x8228e160();
      if (*piVar9 != 0) {
        func_0x8228e160();
        uVar4 = func_0x82bfc308();
        func_0x82de32f8(piVar5,lVar11,0x1c,uVar4,uVar2,uVar3,1);
      }
    }
    lVar11 = lVar11 + 1;
    piVar10 = piVar10 + 1;
    piVar1 = piVar1 + 3;
  } while ((int)lVar11 < 2);
  return;
}

