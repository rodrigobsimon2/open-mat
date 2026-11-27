// rea decompile_all
// name: FUN_82be0dd0
// address: 0x82be0dd0
// body: available
// range: 0x82be0dd0-0x82be0f27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be0dd0(undefined8 param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar2;
  undefined4 *puVar3;
  ulonglong uVar1;
  undefined4 uVar4;
  int iVar5;
  undefined4 local_a0;
  int local_9c;
  undefined4 local_98;
  undefined1 auStack_90 [8];
  byte local_88;
  byte local_87;
  byte local_86;
  undefined1 auStack_60 [8];
  undefined1 auStack_58 [88];
  
  piVar2 = (int *)FUN_82efc904();
  if ((piVar2[4] != 0) && ((param_2 & 0xffffffff) != 0)) {
    iVar5 = *piVar2 * 0x300 + piVar2[1];
    func_0x8224a4d8(param_2,param_3,auStack_60);
    func_0x82249c28(param_2,param_3,param_4,auStack_90);
    if ((DAT_8335645c & 1) == 0) {
      DAT_8335645c = DAT_8335645c | 1;
      DAT_83356458 = 0xffffffff;
    }
    puVar3 = (undefined4 *)func_0x8223c430(auStack_58);
    uVar4 = *puVar3;
    *(uint *)(iVar5 + 0x2f0) = (uint)local_88 * 10 + (uint)local_87 + -0x210;
    *(uint *)(iVar5 + 0x2f4) = local_86 - 0x41;
    *(undefined4 *)(iVar5 + 0x2ec) = uVar4;
    uVar1 = func_0x8224c598(param_2,auStack_90,0);
    if ((uVar1 & 0xffffffff) != 0) {
      uVar4 = func_0x8224bd78();
      func_0x82236308((double)(float)piVar2[5],iVar5);
      local_a0 = uVar4;
      local_9c = iVar5;
      local_98 = func_0x8279c6c8();
      func_0x827a4ea0(DAT_833deea8,0xffffffff82be0c70,&local_a0,0xc);
      func_0x8224bc88(param_2,uVar1);
    }
    *piVar2 = *piVar2 + 1;
  }
  return;
}

