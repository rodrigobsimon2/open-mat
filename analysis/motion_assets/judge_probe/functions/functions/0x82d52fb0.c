// rea decompile_all
// name: FUN_82d52fb0
// address: 0x82d52fb0
// body: available
// range: 0x82d52fb0-0x82d531bb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d52fb0(undefined8 param_1,int param_2,ulonglong param_3,ulonglong param_4)

{
  float fVar1;
  int *piVar2;
  int *piVar3;
  undefined8 *puVar4;
  float *pfVar5;
  undefined4 *puVar6;
  int in_r0;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  int iVar12;
  double dVar13;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  undefined1 local_60 [16];
  undefined1 auStack_50 [80];
  
  iVar7 = FUN_82efc900();
  iVar12 = *(int *)(iVar7 + 0x70);
  iVar9 = *(int *)(param_2 + 0x70);
  piVar2 = *(int **)(*(int *)(param_2 + 100) + (int)((param_4 & 0xffffffff) << 2));
  piVar3 = *(int **)(*(int *)(iVar7 + 100) + (int)((param_3 & 0xffffffff) << 2));
  if ((piVar2[1] != -1) && (piVar2[1] != -2)) {
    if (iVar12 == iVar9) {
      iVar8 = func_0x82238c70(iVar9,0xffffffff82001d4c);
      if (*piVar2 == iVar8) {
        return 0;
      }
      iVar9 = func_0x82238c70(iVar9,0xffffffff82001d64);
      if (*piVar2 == iVar9) {
        return 0;
      }
      if (piVar2[1] == 0x14) {
        return 0;
      }
    }
    fVar1 = 0.0;
    if (piVar2[3] == 0) {
      dVar13 = (double)func_0x8279e058(piVar3 + 0x14,piVar2 + 0x14);
      fVar1 = (float)((double)((float)piVar2[0x1f] + (float)piVar3[0x1f]) - dVar13);
    }
    if ((float)piVar3[0xd] < fVar1) {
      fVar1 = (float)piVar3[0xd];
    }
    if (piVar2[1] == 0x14) {
      fVar1 = fVar1 * 0.5;
    }
    iVar9 = (int)param_3 * 0x30;
    puVar4 = (undefined8 *)(*(int *)(iVar7 + 0x90) + iVar9);
    if ((float)piVar3[0xe] < *(float *)((int)puVar4 + 0x24) - fVar1) {
      fVar1 = *(float *)((int)puVar4 + 0x24) - (float)piVar3[0xe];
    }
    if ((((piVar3[0x1d] & 0x8000U) == 0) || (*(float *)(puVar4 + 4) < fVar1)) ||
       ((piVar3[0x1d] & 0x8000U) == 0)) {
      uVar11 = *puVar4;
      uVar10 = puVar4[1];
      altv300_21(in_vs32,in_vs37);
      altv207_13(in_vs32,in_vs42);
      altv207_13(in_vs32,in_vs36);
      iVar12 = *piVar3 * 0x40 + *(int *)(iVar12 + 0xb0);
      pfVar5 = (float *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
      *pfVar5 = in_register_000103e0 * in_register_000103f0;
      pfVar5[1] = in_register_000103e4 * in_register_000103f0;
      pfVar5[2] = in_register_000103e8 * in_register_000103f0;
      pfVar5[3] = in_vr62 * in_register_000103f0;
      altv207_13(in_vs32,in_vs40);
      pfVar5 = (float *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
      *pfVar5 = in_register_000103c0 - in_register_000103a0;
      pfVar5[1] = in_register_000103c4 - in_register_000103a4;
      pfVar5[2] = in_register_000103c8 - in_register_000103a8;
      pfVar5[3] = in_vr60 - in_vr58;
      altv207_13(in_vs32,in_vs38);
      puVar6 = (undefined4 *)((uint)(local_60 + in_r0) & 0xfffffff0);
      *puVar6 = in_register_00010380;
      puVar6[1] = in_register_00010384;
      puVar6[2] = in_register_00010388;
      puVar6[3] = in_vr56;
      *(undefined8 *)(iVar12 + 0x30) = uVar11;
      *(undefined8 *)(iVar12 + 0x38) = uVar10;
      *(float *)(*(int *)(iVar7 + 0x90) + iVar9 + 0x20) = fVar1;
    }
    piVar3[0x1d] = piVar3[0x1d] | 0x8000;
  }
  return 0;
}

