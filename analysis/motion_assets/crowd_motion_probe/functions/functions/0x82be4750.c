// rea decompile_all
// name: FUN_82be4750
// address: 0x82be4750
// body: available
// range: 0x82be4750-0x82be48a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be4750(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined8 in_r0;
  int *piVar4;
  int iVar5;
  int iVar6;
  float *pfVar7;
  int *piVar8;
  undefined4 uVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  undefined1 in_vs32 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs62 [16];
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103f0;
  undefined1 auStack_a0 [16];
  undefined1 auStack_90 [16];
  undefined1 auStack_80 [16];
  undefined1 auStack_70 [112];
  
  piVar4 = (int *)FUN_82efc8f8();
  iVar5 = 0;
  iVar6 = 0x114;
  dVar11 = 1.0;
  pfVar7 = (float *)(piVar4 + 0x1b5);
  dVar12 = 0.0;
  piVar8 = piVar4 + 0xc;
  do {
    if (((iVar5 < 0) || (0x1a < iVar5)) || (iVar2 = *(int *)(iVar6 + *piVar4), iVar2 == -1)) {
LAB_82be47d8:
      uVar9 = 0;
    }
    else {
      iVar1 = *(int *)(*piVar4 + 0xc);
      iVar2 = *(int *)(*(int *)(iVar1 + 0x20) + iVar2 * 4);
      if (iVar2 < 0) goto LAB_82be47d8;
      uVar9 = *(undefined4 *)(iVar2 * 4 + *(int *)(iVar1 + 8));
    }
    dVar10 = (double)pfVar7[-1];
    if ((double)pfVar7[-1] < 0.0) {
      dVar10 = dVar11;
    }
    func_0x825a29f8((double)(float)((double)(float)piVar8[4] * dVar10),uVar9);
    altv207_13(in_vs62,in_vs56);
    altv207_13(in_vs62,in_vs57);
    altv207_13(in_vs32,in_vs62);
    altv300_21(in_vs32,in_vs43);
    iVar2 = (int)in_r0;
    puVar3 = (undefined4 *)((uint)(auStack_90 + iVar2) & 0xfffffff0);
    *puVar3 = in_register_000103d0;
    puVar3[1] = in_register_000103d4;
    puVar3[2] = in_register_000103d8;
    puVar3[3] = in_vr61;
    puVar3 = (undefined4 *)((uint)(auStack_80 + iVar2) & 0xfffffff0);
    *puVar3 = in_register_000103c0;
    puVar3[1] = in_register_000103c4;
    puVar3[2] = in_register_000103c8;
    puVar3[3] = in_vr60;
    puVar3 = (undefined4 *)((uint)(auStack_70 + iVar2) & 0xfffffff0);
    *puVar3 = in_register_000103b0;
    puVar3[1] = in_register_000103b4;
    puVar3[2] = in_register_000103b8;
    puVar3[3] = in_vr59;
    puVar3 = (undefined4 *)((uint)(auStack_a0 + iVar2) & 0xfffffff0);
    *puVar3 = in_register_000103f0;
    puVar3[1] = in_register_000103f0;
    puVar3[2] = in_register_000103f0;
    puVar3[3] = in_register_000103f0;
    func_0x824b4b30(auStack_90,auStack_a0);
    func_0x825a2a50(uVar9,auStack_90);
    dVar10 = (double)*pfVar7;
    if (dVar10 < dVar12) {
      dVar10 = (double)(float)piVar8[5];
    }
    func_0x825a2a10(dVar10,uVar9);
    dVar10 = (double)pfVar7[1];
    if (dVar10 < dVar12) {
      dVar10 = (double)(float)piVar8[6];
    }
    func_0x825a2a30(dVar10,uVar9);
    iVar6 = iVar6 + 4;
    iVar5 = iVar5 + 1;
    pfVar7 = pfVar7 + 3;
    piVar8 = piVar8 + 0x10;
    if (0x17f < iVar6) {
      return;
    }
  } while( true );
}

