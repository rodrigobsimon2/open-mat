// rea decompile_all
// name: FUN_82d52668
// address: 0x82d52668
// body: available
// range: 0x82d52668-0x82d5288b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d52668(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined8 uVar9;
  undefined4 uVar10;
  int in_r0;
  int iVar11;
  int iVar12;
  double dVar13;
  undefined1 auVar14 [16];
  undefined1 auStack_80 [16];
  undefined1 auStack_70 [16];
  undefined1 auStack_60 [16];
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  
  iVar11 = FUN_82efc900();
  uVar10 = DAT_833c81dc;
  if (iVar11 != 0) {
    auVar14 = vectorSplatImmediateSignedWord128(0);
    iVar1 = *(int *)(iVar11 + 0x60);
    auVar14 = vectorUnpackD3D128(auVar14,4);
    uVar4 = auVar14._8_4_;
    uVar5 = auVar14._12_4_;
    uVar9 = auVar14._8_8_;
    auVar8._0_8_ = uVar9;
    auVar8._8_4_ = uVar5;
    auVar8._12_4_ = uVar5;
    *(undefined1 (*) [16])((uint)(auStack_80 + in_r0) & 0xfffffff0) = auVar8;
    auVar7._0_8_ = uVar9;
    auVar7._8_4_ = uVar5;
    auVar7._12_4_ = uVar4;
    *(undefined1 (*) [16])((uint)(auStack_70 + in_r0) & 0xfffffff0) = auVar7;
    auVar6._0_8_ = uVar9;
    auVar6._8_4_ = uVar5;
    auVar6._12_4_ = uVar4;
    *(undefined1 (*) [16])((uint)(auStack_60 + in_r0) & 0xfffffff0) = auVar6;
    auVar14._0_8_ = uVar9;
    auVar14._8_4_ = uVar5;
    auVar14._12_4_ = uVar4;
    *(undefined1 (*) [16])((int)&local_50 + in_r0 & 0xfffffff0) = auVar14;
    func_0x82757510(uVar10);
    iVar12 = 0;
    if (0 < iVar1) {
      iVar3 = 0;
      do {
        iVar3 = *(int *)(iVar3 + *(int *)(iVar11 + 100));
        if ((*(uint *)(iVar3 + 0x74) & 1) == 0) {
          iVar2 = *(int *)(iVar3 + 0xc);
          if (iVar2 == 0) {
            local_50 = *(undefined4 *)(iVar3 + 0x50);
            local_4c = *(undefined4 *)(iVar3 + 0x54);
            local_48 = *(undefined4 *)(iVar3 + 0x58);
            dVar13 = (double)*(float *)(iVar3 + 0x7c);
            func_0x82bf1698(dVar13,dVar13,dVar13,param_2,auStack_80);
          }
          else if (iVar2 == 2) {
            func_0x82bf1fb0((double)*(float *)(iVar3 + 0x30),(double)*(float *)(iVar3 + 0x30),
                            (double)*(float *)(iVar3 + 0x34),param_2,iVar3 + 0xc0);
          }
          else if (iVar2 == 1) {
            func_0x82bf1c10((double)*(float *)(iVar3 + 0x30),(double)*(float *)(iVar3 + 0x34),
                            (double)*(float *)(iVar3 + 0x38),param_2,iVar3 + 0xc0);
          }
        }
        iVar12 = iVar12 + 1;
        iVar3 = iVar12 * 4;
      } while (iVar12 < iVar1);
    }
  }
  return;
}

