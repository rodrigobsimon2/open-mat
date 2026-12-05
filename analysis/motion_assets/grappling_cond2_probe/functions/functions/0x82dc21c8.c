// rea decompile_all
// name: FUN_82dc21c8
// address: 0x82dc21c8
// body: available
// range: 0x82dc21c8-0x82dc2423 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82dc21c8(undefined8 param_1,ulonglong param_2,int param_3)

{
  int iVar1;
  ulonglong uVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  uint uVar8;
  int local_60 [24];
  
  uVar2 = FUN_82efc8fc();
  if ((uVar2 & 0xffffffff) != 0) {
    iVar4 = *(int *)((int)uVar2 + 0x72f0);
    iVar1 = *(int *)((int)param_2 + 0x72f0);
    if (((iVar4 != 2) && (iVar1 != 0)) || (iVar3 = func_0x82b9a190(uVar2,2), iVar3 != 0)) {
      if ((iVar4 == -1) && (iVar1 == -1)) {
        return 0;
      }
      iVar3 = func_0x822c2840(uVar2);
      if (((iVar3 == 0) || (*(short *)(iVar3 + 2) != 7)) ||
         ((iVar3 = func_0x822c2840(param_2), iVar3 == 0 || (*(short *)(iVar3 + 2) != 7)))) {
        iVar3 = func_0x82b9a478(uVar2,0);
        uVar7 = param_2;
        if (iVar3 == 0) {
          uVar7 = uVar2;
        }
        iVar3 = func_0x82b9a478(uVar2,0);
        uVar5 = uVar2;
        if (iVar3 == 0) {
          uVar5 = param_2;
        }
        if (param_3 == 0) {
          iVar3 = *(int *)((int)uVar2 + 0x72f4);
          if (iVar3 == 0) {
            if (iVar4 == 0) {
              return 0x17;
            }
            if (iVar4 == 2) {
              return 0x18;
            }
          }
          else if (iVar3 == 1) {
            if (iVar1 == 0) {
              return 0x19;
            }
            if (iVar1 == 2) {
              return 0x1a;
            }
          }
        }
        else {
          uVar6 = uVar5;
          if (*(int *)((int)uVar7 + 0x72f4) != 0) {
            uVar6 = uVar7;
            uVar7 = uVar5;
          }
          local_60[3] = 0x18;
          local_60[6] = 0x18;
          iVar3 = *(int *)((int)uVar6 + 0x72f0);
          local_60[0] = 0x17;
          local_60[1] = 0x19;
          local_60[2] = 0x1a;
          local_60[4] = 0x19;
          local_60[5] = 0x17;
          local_60[7] = 0x1a;
          if (*(int *)((int)uVar7 + 0x72f0) == 0) {
            uVar8 = (uint)(iVar3 != 0);
          }
          else {
            uVar8 = (iVar3 == 0 ^ 1) + 2;
          }
          if (local_60[(uint)(uVar7 != uVar2) + uVar8 * 2] != 0) {
            return local_60[(uint)(uVar7 != uVar2) + uVar8 * 2];
          }
        }
        if ((iVar4 == -1) && (iVar1 == -1)) {
          return 0;
        }
      }
      else {
        iVar4 = func_0x822c2840(uVar2);
        if ((iVar4 == 0) || (*(short *)(iVar4 + 8) != 0x1f5)) {
          iVar4 = func_0x822c2840(param_2);
          if (iVar4 == 0) {
            return 0;
          }
          if (*(short *)(iVar4 + 8) != 0x1f5) {
            return 0;
          }
          return 0x1b;
        }
      }
      return 0x1b;
    }
  }
  return 0;
}

