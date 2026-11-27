// rea decompile_all
// name: FUN_82be4080
// address: 0x82be4080
// body: available
// range: 0x82be4080-0x82be4263 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be4080(void)

{
  uint uVar1;
  undefined4 *puVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  longlong lVar9;
  double dVar10;
  double dVar11;
  undefined4 uStack_e4;
  undefined1 local_e0 [28];
  undefined1 auStack_c4 [196];
  
  puVar3 = (uint *)FUN_82efc8f4();
  lVar9 = 6;
  puVar2 = &uStack_e4;
  do {
    puVar6 = puVar2;
    puVar6[1] = 0;
    lVar9 = lVar9 + -1;
    puVar2 = puVar6 + 1;
  } while (lVar9 != 0);
  *(undefined2 *)(puVar6 + 2) = 0;
  *(undefined1 *)((int)puVar6 + 10) = 0;
  FUN_82efca20(auStack_c4,0xff,0x6c);
  puVar4 = (uint *)FUN_82be2240(puVar3);
  if (puVar4 == (uint *)0x0) {
    puVar3[6] = 0x459c4000;
    puVar3[8] = 0x44fa0000;
    puVar3[7] = 0x44fa0000;
    puVar3[10] = 0x44fa0000;
    puVar3[9] = 0x44fa0000;
  }
  else {
    puVar3[6] = *puVar4;
    puVar3[7] = puVar4[1];
    puVar3[8] = puVar4[2];
    puVar3[9] = puVar4[3];
    puVar3[10] = puVar4[4];
  }
  iVar8 = 0;
  dVar11 = 0.0;
  puVar4 = puVar3 + 0x10;
  do {
    iVar7 = 0;
    dVar10 = dVar11;
    do {
      iVar5 = iVar8 * 8 + iVar7;
      if ((&DAT_83333f88)[iVar5] == -1) break;
      iVar7 = iVar7 + 1;
      dVar10 = (double)(float)((double)*(float *)(*(int *)(((&DAT_83333f88)[iVar5] + 0x45) * 4 +
                                                          *puVar3) * 4 + *(int *)(*puVar3 + 0xbb6c))
                              + dVar10);
    } while (iVar7 < 8);
    puVar4[-0xf] = (uint)(float)dVar10;
    if (((double)((float)puVar4[6] * (float)puVar4[-10]) < dVar11) ||
       (dVar10 <= (double)((float)puVar4[6] * (float)puVar4[-10]))) {
      *puVar4 = 0;
    }
    else {
      *puVar4 = (int)(DAT_833c80f0 * DAT_8333a044 + (float)(longlong)(int)*puVar4);
    }
    uVar1 = puVar3[0x15];
    if ((int)*puVar4 <= (int)uVar1) {
      puVar4[-5] = 0;
    }
    else {
      puVar4[-5] = 1;
    }
    func_0x82bf3af8(local_e0,iVar8,(int)*puVar4 > (int)uVar1);
    iVar8 = iVar8 + 1;
    puVar4 = puVar4 + 1;
    if (4 < iVar8) {
      func_0x82bf37b0((ulonglong)*puVar3 + 0xbbfc,0,local_e0);
      func_0x82be1818(puVar3);
      return;
    }
  } while( true );
}

