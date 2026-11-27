// rea decompile_all
// name: entry
// address: 0x82d83358
// body: available
// range: 0x82d83358-0x82d834e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b1c5fa0b8d9f53cdaea659a5e6191c03583142604104f35a9959a1fa467fff4f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/cmd_map_final_probe/seeds.tsv (sha256 2e15699a3922fc31aa0bad21911537b31ca089b1fedf4771662a6967836a5136: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong entry(undefined8 param_1,int param_2,int param_3,int param_4,int param_5)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int iVar7;
  ulonglong uVar4;
  int iVar8;
  longlong lVar5;
  ulonglong uVar6;
  
  iVar7 = FUN_82efc900();
  iVar3 = param_3 * 0xd8 + param_2;
  uVar4 = 0xffffffffffffffff;
  if (*(int *)(iVar3 + 0xb0) != 0) {
    if (param_4 == 0) {
      if (param_3 == 1) {
        if (param_5 == 4) {
          uVar4 = func_0x82bc3f20((double)*(float *)(param_2 + 0x180));
          uVar4 = (uVar4 & 0x7fffffff) << 1;
        }
        else if (param_5 == 8) {
          uVar4 = func_0x82bc3fb0((double)*(float *)(param_2 + 0x180));
        }
      }
      else {
        uVar4 = func_0x82bc3fb0((double)*(float *)(iVar3 + 0xa8));
      }
    }
    else if (param_3 == 1) {
      if (param_5 == 4) {
        uVar4 = ((ulonglong)*(uint *)(param_2 + 0x2e0) & 0x7fffffff) << 1;
      }
      else if (param_5 == 8) {
        uVar4 = (ulonglong)*(uint *)(param_2 + 0x2e4);
      }
    }
    else {
      uVar4 = (ulonglong)*(uint *)(param_3 * 0x2c + param_2 + 0x2b8);
    }
  }
  iVar2 = (param_4 * 0x104 + param_3 + 10) * 4;
  iVar8 = (int)uVar4;
  uVar6 = 0x2a;
  if (*(int *)(iVar2 + iVar7) != iVar8) {
    if (iVar8 == -1) {
      uVar4 = 0x2a;
    }
    else if (param_3 != 0) {
      uVar4 = uVar4 + 0x10;
    }
    *(int *)(iVar2 + iVar7) = iVar8;
    uVar6 = uVar4;
  }
  if ((iRam8333a59c == 0) || (iRam8333a59c == 2)) {
    iVar7 = *(int *)(iVar3 + 200);
  }
  else {
    if (iRam8333a59c != 1) {
      return uVar6;
    }
    iVar7 = *(int *)(iVar3 + 0xd8);
  }
  if (iVar7 != 0) {
    if (param_4 == 0) {
      fVar1 = *(float *)(iVar3 + 0xcc);
    }
    else {
      fVar1 = *(float *)(param_3 * 0x2c + param_2 + 0x2c8);
    }
    func_0x827a47f8((double)fVar1);
    if (param_3 == 1) {
      uVar4 = func_0x82bc3f20();
      lVar5 = (uVar4 & 0x7fffffff) << 1;
    }
    else {
      lVar5 = func_0x82bc3fb0();
      if (param_3 == 0) {
        return lVar5 + 8;
      }
    }
    uVar6 = lVar5 + 0x18;
  }
  return uVar6;
}

