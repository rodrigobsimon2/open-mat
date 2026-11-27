// rea decompile_all
// name: FUN_82be2118
// address: 0x82be2118
// body: available
// range: 0x82be2118-0x82be223f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 * FUN_82be2118(undefined8 param_1,int *param_2,int *param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined2 *puVar5;
  longlong lVar6;
  int iVar7;
  undefined4 local_40;
  
  puVar4 = (undefined1 *)FUN_82efc904();
  iVar2 = *param_2;
  *puVar4 = 0;
  puVar4[1] = 0;
  iVar3 = DAT_83574a08;
  iVar2 = *(int *)(iVar2 + 0xe0);
  puVar4[2] = 0;
  puVar4[3] = 0;
  iVar7 = *(int *)(iVar3 + 0x17c);
  if ((((iVar7 != iVar2) && (iVar7 = *(int *)(iVar3 + 0x180), iVar7 != iVar2)) || (iVar7 == 0)) ||
     (puVar5 = (undefined2 *)func_0x822c2840(iVar7), puVar5 == (undefined2 *)0x0)) {
    puVar4[3] = 0;
    *puVar4 = 0x3f;
    puVar4[1] = 0x3f;
    puVar4[2] = 0x3f;
    return puVar4;
  }
  local_40 = 0;
  func_0x82edb008(DAT_83576fe8,&local_40,*puVar5,iVar7,puVar5);
  sVar1 = puVar5[5];
  *puVar4 = local_40._0_1_;
  puVar4[1] = local_40._1_1_;
  puVar4[2] = local_40._2_1_;
  if ((sVar1 == 0x25e) || (sVar1 == 0x26e)) {
    puVar4[3] = 1;
  }
  else {
    puVar4[3] = 0;
  }
  if (*(int *)(iVar7 + 0x6c38) == 0) {
    *param_3 = 0;
    return puVar4;
  }
  lVar6 = (ulonglong)*(uint *)(iVar7 + 0x6c60) + 1;
  *param_3 = (int)lVar6 - (*(uint *)(iVar7 + 0x6c60) + (uint)(lVar6 == 0));
  return puVar4;
}

