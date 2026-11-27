// rea decompile_all
// name: FUN_82d531c0
// address: 0x82d531c0
// body: available
// range: 0x82d531c0-0x82d53433 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d531c0(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  int iVar6;
  undefined4 *puVar7;
  longlong lVar8;
  int *piVar10;
  longlong lVar9;
  int iVar11;
  int *piVar12;
  longlong lVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  
  lVar5 = FUN_82efc8fc();
  iVar4 = (int)lVar5;
  iVar6 = (**(code **)(**(int **)(iVar4 + 0x90) + 0xbc))();
  if (((iVar6 < 0) || (9 < iVar6)) ||
     (iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08), iVar6 == 0)) {
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)(iVar6 + 0x7234);
  }
  lVar13 = lVar5 + 0x194;
  lVar8 = 0;
  dVar15 = 1.0;
  piVar12 = (int *)(iVar6 + 0xa0);
  dVar14 = 0.0;
  dVar16 = 10.0;
  lVar9 = lVar13;
  do {
    piVar10 = (int *)lVar9;
    if ((int)lVar8 < *(int *)(iVar4 + 0x218)) {
      iVar11 = piVar10[-0x3c];
      if ((*piVar10 != iVar11) && (*piVar10 = iVar11, iVar11 != -1)) {
        puVar7 = (undefined4 *)func_0x82d51658(lVar5);
        puVar2 = *(undefined4 **)(*(int *)(iVar4 + 100) + (-0x194 - iVar4) + (int)lVar9);
        *puVar2 = *puVar7;
        puVar2[1] = puVar7[1];
        puVar2[2] = puVar7[2];
        puVar2[3] = puVar7[3];
        *(undefined8 *)(puVar2 + 4) = *(undefined8 *)(puVar7 + 4);
        *(undefined8 *)(puVar2 + 6) = *(undefined8 *)(puVar7 + 6);
        *(undefined8 *)(puVar2 + 8) = *(undefined8 *)(puVar7 + 8);
        *(undefined8 *)(puVar2 + 10) = *(undefined8 *)(puVar7 + 10);
        *(undefined8 *)(puVar2 + 0xc) = *(undefined8 *)(puVar7 + 0xc);
        *(undefined8 *)(puVar2 + 0xe) = *(undefined8 *)(puVar7 + 0xe);
        puVar2[0xc] = (float)dVar16;
        puVar2[0xd] = (float)dVar14;
        puVar2[0xe] = (float)dVar14;
        puVar2[0xf] = (float)dVar15;
        *(undefined1 *)(iVar4 + 0x74) = 1;
      }
    }
    else {
      *piVar10 = -1;
    }
    if ((int)lVar8 < *(int *)(iVar4 + 0x21c)) {
      if (((iVar6 != 0) && (iVar11 = *(int *)((int)lVar9 + -0x78), iVar11 != -1)) &&
         (*(int *)(iVar4 + 0xa0) != 0)) {
        *piVar12 = iVar11;
      }
    }
    else {
      *(undefined4 *)((int)lVar9 + -0x78) = 0xffffffff;
      if (iVar6 != 0) {
        *piVar12 = -1;
      }
    }
    lVar8 = lVar8 + 1;
    lVar9 = lVar9 + 4;
    piVar12 = piVar12 + 1;
  } while ((int)lVar8 < 0x1e);
  iVar6 = 0;
  if (*(int *)(iVar4 + 0xa0) == 0) {
    if (0 < *(int *)(iVar4 + 0x60)) {
      iVar11 = 0;
      do {
        iVar6 = iVar6 + 1;
        iVar3 = *(int *)(iVar11 + *(int *)(iVar4 + 100));
        iVar11 = iVar11 + 4;
        *(uint *)(iVar3 + 0x74) = *(uint *)(iVar3 + 0x74) | 1;
      } while (iVar6 < *(int *)(iVar4 + 0x60));
    }
  }
  else {
    if (0 < *(int *)(iVar4 + 0x60)) {
      iVar11 = 0;
      do {
        iVar6 = iVar6 + 1;
        iVar3 = *(int *)(iVar11 + *(int *)(iVar4 + 100));
        iVar11 = iVar11 + 4;
        *(uint *)(iVar3 + 0x74) = *(uint *)(iVar3 + 0x74) | 1;
      } while (iVar6 < *(int *)(iVar4 + 0x60));
    }
    lVar9 = 0x1e;
    do {
      if (*(int *)lVar13 != -1) {
        func_0x82cfab98(*(undefined4 *)(iVar4 + 0x88),*(int *)lVar13,0xfffffffffffffffe,0,
                        0xffffffff82c1d438);
      }
      lVar9 = lVar9 + -1;
      lVar13 = lVar13 + 4;
    } while (lVar9 != 0);
  }
  func_0x82cfbf28(lVar5);
  uVar1 = *(undefined4 *)(iVar4 + 0x210);
  *(undefined4 *)(iVar4 + 0x214) = 0xffffffff;
  *(undefined4 *)(iVar4 + 0x210) = 0;
  *(undefined4 *)(iVar4 + 0x20c) = uVar1;
  return;
}

