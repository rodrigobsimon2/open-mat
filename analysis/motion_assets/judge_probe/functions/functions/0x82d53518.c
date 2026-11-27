// rea decompile_all
// name: FUN_82d53518
// address: 0x82d53518
// body: available
// range: 0x82d53518-0x82d536d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d53518(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  longlong lVar9;
  int *piVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  
  iVar2 = FUN_82efc904();
  iVar4 = 0;
  if (0 < *(int *)(iVar2 + 0x60)) {
    iVar7 = 0;
    do {
      iVar4 = iVar4 + 1;
      iVar5 = *(int *)(iVar7 + *(int *)(iVar2 + 100));
      iVar7 = iVar7 + 4;
      *(uint *)(iVar5 + 0x74) = *(uint *)(iVar5 + 0x74) | 1;
    } while (iVar4 < *(int *)(iVar2 + 0x60));
  }
  piVar10 = (int *)(iVar2 + 0x118);
  dVar11 = 1.0;
  lVar9 = 0x1e;
  dVar13 = 0.0;
  dVar12 = 10.0;
  do {
    iVar4 = piVar10[-0x1e];
    if ((*piVar10 != iVar4) && (*piVar10 = iVar4, iVar4 != -1)) {
      iVar7 = *(int *)(iVar2 + 0x98);
      if (iVar7 != 0) {
        iVar5 = 0;
        if (0 < *(int *)(iVar2 + 0x94)) {
          iVar8 = 0;
          iVar3 = iVar7;
          do {
            if (*(int *)(iVar3 + 4) == iVar4) {
              puVar6 = (undefined4 *)(iVar5 * 0x40 + iVar7);
              goto LAB_82d53600;
            }
            iVar5 = iVar5 + 1;
            iVar8 = iVar8 + 0x40;
            iVar3 = iVar8 + iVar7;
          } while (iVar5 < *(int *)(iVar2 + 0x94));
        }
      }
      puVar6 = (undefined4 *)0x0;
LAB_82d53600:
      puVar1 = *(undefined4 **)(*(int *)(iVar2 + 100) + (-0x118 - iVar2) + (int)piVar10);
      *puVar1 = *puVar6;
      puVar1[1] = puVar6[1];
      puVar1[2] = puVar6[2];
      puVar1[3] = puVar6[3];
      *(undefined8 *)(puVar1 + 4) = *(undefined8 *)(puVar6 + 4);
      *(undefined8 *)(puVar1 + 6) = *(undefined8 *)(puVar6 + 6);
      *(undefined8 *)(puVar1 + 8) = *(undefined8 *)(puVar6 + 8);
      *(undefined8 *)(puVar1 + 10) = *(undefined8 *)(puVar6 + 10);
      *(undefined8 *)(puVar1 + 0xc) = *(undefined8 *)(puVar6 + 0xc);
      *(undefined8 *)(puVar1 + 0xe) = *(undefined8 *)(puVar6 + 0xe);
      puVar1[0xc] = (float)dVar12;
      puVar1[0xd] = (float)dVar13;
      puVar1[0xe] = (float)dVar13;
      puVar1[0xf] = (float)dVar11;
      *(undefined1 *)(iVar2 + 0x74) = 1;
    }
    if (*piVar10 != -1) {
      func_0x82cfab98(*(undefined4 *)(iVar2 + 0x88),*piVar10,0xfffffffffffffffe,0,0xffffffff82c1d438
                     );
    }
    lVar9 = lVar9 + -1;
    piVar10 = piVar10 + 1;
    if (lVar9 == 0) {
      func_0x82cfbf28(iVar2);
      return;
    }
  } while( true );
}

