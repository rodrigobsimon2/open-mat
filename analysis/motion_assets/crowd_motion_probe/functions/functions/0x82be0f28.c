// rea decompile_all
// name: FUN_82be0f28
// address: 0x82be0f28
// body: available
// range: 0x82be0f28-0x82be1073 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be0f28(undefined8 param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4)

{
  undefined4 uVar1;
  int *piVar4;
  undefined4 *puVar5;
  ulonglong uVar2;
  undefined8 uVar3;
  int iVar6;
  undefined4 local_a0;
  undefined4 local_9c [3];
  undefined1 auStack_90 [8];
  byte local_88;
  byte local_87;
  byte local_86;
  undefined1 auStack_60 [8];
  undefined1 auStack_58 [88];
  
  piVar4 = (int *)FUN_82efc904();
  if ((param_2 & 0xffffffff) != 0) {
    iVar6 = *piVar4 * 0x300 + piVar4[1];
    func_0x8224a4d8(param_2,param_3,auStack_60);
    func_0x82249c28(param_2,param_3,param_4,auStack_90);
    if ((DAT_8335645c & 1) == 0) {
      DAT_8335645c = DAT_8335645c | 1;
      DAT_83356458 = 0xffffffff;
    }
    puVar5 = (undefined4 *)func_0x8223c430(auStack_58);
    uVar1 = *puVar5;
    *(uint *)(iVar6 + 0x2f0) = (uint)local_88 * 10 + (uint)local_87 + -0x210;
    *(uint *)(iVar6 + 0x2f4) = local_86 - 0x41;
    *(undefined4 *)(iVar6 + 0x2ec) = uVar1;
    uVar2 = func_0x8224c598(param_2,auStack_90,0);
    if ((uVar2 & 0xffffffff) != 0) {
      uVar3 = func_0x82249e18();
      local_a0 = 0;
      local_9c[0] = 0xffffffff;
      uVar3 = func_0x827a4b28(uVar3,local_9c,0,&local_a0);
      func_0x82236308((double)(float)piVar4[5],iVar6);
      func_0x82237548(iVar6,uVar3);
      func_0x8224bc88(param_2,uVar2);
    }
    *piVar4 = *piVar4 + 1;
  }
  return;
}

