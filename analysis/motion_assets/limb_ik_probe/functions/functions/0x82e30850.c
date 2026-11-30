// rea decompile_all
// name: FUN_82e30850
// address: 0x82e30850
// body: available
// range: 0x82e30850-0x82e309a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0530d65d02b0d1ffc0597cffc97e7f1064e07c598c3304b2d4040188dd9c509e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/limb_ik_probe/seeds.tsv (sha256 46890a32751cea1e9eb32d2e9be911c7f14806accd341b62bb550085465a20d2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e30850(undefined8 param_1,ulonglong param_2,uint *param_3,undefined4 param_4,int param_5)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  float fVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  iVar4 = FUN_82efc900();
  if ((param_2 & 0xffffffff) != 0) {
    uVar5 = (uint)*(ushort *)(param_3 + 1);
    uVar6 = param_3[1] & 0xffff;
    fVar3 = 1.0;
    if (param_5 != 0) {
      uVar5 = FUN_82e16eb0(*(ushort *)(param_3 + 1));
      uVar6 = FUN_82e16eb0(uVar6);
      fVar3 = -1.0;
    }
    uVar1 = *(undefined4 *)((param_3[3] >> 0x17 & 0x3c) + iVar4);
    puVar2 = (undefined4 *)param_2;
    puVar2[1] = uVar5;
    puVar2[2] = uVar6;
    *puVar2 = uVar1;
    puVar2[3] = param_3[3] >> 0x1f;
    puVar2[4] = param_3[3] >> 0x1e & 1;
    puVar2[5] = param_3[3] >> 0x1d & 1;
    puVar2[6] = param_3[3] >> 0xf & 0x3ff;
    puVar2[7] = param_3[2] >> 0x19;
    puVar2[8] = param_3[3] >> 5 & 0x3ff;
    puVar2[9] = param_3[2] >> 0x12 & 0x7f;
    puVar2[10] = (float)(longlong)((int)(*param_3 << 0x10 | *param_3 >> 0x10) >> 0x18) * 0.017453292
    ;
    puVar2[0xb] = (float)(longlong)(char)*param_3 * fVar3 * 0.017453292;
    uVar6 = param_3[2];
    puVar2[0xd] = param_4;
    puVar2[0xc] = (float)(uVar6 >> 4 & 0x7f) * 0.01;
  }
  return;
}

