// rea decompile_all
// name: FUN_82d56fd0
// address: 0x82d56fd0
// body: available
// range: 0x82d56fd0-0x82d57153 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d56fd0(int param_1,int param_2,ulonglong param_3,undefined8 param_4,undefined8 param_5,
                 undefined8 param_6,undefined8 param_7)

{
  uint uVar1;
  int iVar2;
  int iVar4;
  ulonglong uVar3;
  ulonglong uVar5;
  ulonglong uVar6;
  longlong lVar7;
  undefined4 *puVar8;
  double dVar9;
  undefined8 uStack00000038;
  undefined8 uStack00000040;
  undefined8 uStack00000048;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  float local_64;
  undefined1 auStack_60 [56];
  undefined4 local_28;
  undefined4 uStack_24;
  
  if (((*(int *)(param_1 + 0x1c) != 0) && (-1 < param_2)) && (param_2 < *(int *)(param_1 + 4))) {
    iVar2 = *(int *)(param_2 * 4 + *(int *)(param_1 + 0x1c));
    if (((0 < iVar2) && (iVar4 = (int)param_3, -1 < iVar4)) && (iVar4 < iVar2)) {
      uVar1 = *(uint *)(param_1 + 0xc);
      uVar6 = (ulonglong)uVar1;
      if (0 < (int)uVar1) {
        iVar2 = *(int *)(*(int *)(param_1 + 0x38) + param_2 * 4);
        trapWord(6,uVar6,0);
        uVar5 = param_3 - (longlong)(iVar4 / (int)uVar1) * (longlong)(int)uVar1;
        trapWord(5,uVar6 & ~(((param_3 & 0x7fffffff) << 1 | (param_3 & 0xffffffff) >> 0x1f) - 1),
                 0xffff);
        if ((iVar2 != 0) && (*(int *)((int)((uVar5 & 0xffffffff) << 2) + iVar2) != 0)) {
          uVar3 = uVar6 & ~(((param_3 & 0x7fffffff) << 1 | (param_3 & 0xffffffff) >> 0x1f) - 1);
          trapWord(6,uVar6,0);
          iVar2 = *(int *)((int)((uVar5 + 0x46 & 0xffffffff) << 2) + param_1);
          trapWord(5,uVar3,0xffff);
          uStack00000038 = param_5;
          uStack00000040 = param_6;
          uStack00000048 = param_7;
          func_0x8279ec00(auStack_60,&stack0x00000040,uVar3);
          puVar8 = (undefined4 *)(iVar2 + (iVar4 / (int)uVar1) * 0x40 + -8);
          lVar7 = 4;
          dVar9 = 1.0;
          _local_28 = CONCAT44((int)((ulonglong)uStack00000038 >> 0x20),0x3f800000);
          do {
            local_70 = puVar8[2];
            local_6c = puVar8[3];
            local_68 = puVar8[4];
            local_64 = (float)dVar9;
            func_0x82286450(auStack_60,&local_70,&local_70);
            lVar7 = lVar7 + -1;
            puVar8[2] = local_70;
            puVar8[3] = local_6c;
            puVar8 = puVar8 + 4;
            *puVar8 = local_68;
          } while (lVar7 != 0);
        }
      }
    }
  }
  return;
}

