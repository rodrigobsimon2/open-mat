// rea decompile_all
// name: FUN_82cee268
// address: 0x82cee268
// body: available
// range: 0x82cee268-0x82cee3ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cee268(int *param_1)

{
  uint uVar1;
  float fVar2;
  char cVar4;
  int iVar3;
  bool bVar5;
  
  if (*(int *)(*param_1 + 0x3e28) != 0) {
    *(undefined4 *)(*(int *)(*param_1 + 0x3e28) + 4) = 0;
  }
  uVar1 = param_1[0x16];
  if (uVar1 == 0) {
    if ((((iRam8335e8ac != 0) && (cVar4 = func_0x82ee8980(DAT_83574a00), cVar4 == '\v')) &&
        ((int)(*(ushort *)(iRam8335e8ac + 0xa4) >> 4 & 0xf) <= (int)cRam83574944)) &&
       (iVar3 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x26), iVar3 != 0)) {
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x26,0);
      uVar1 = uRam833c80c0;
      param_1[0x16] = 1;
      param_1[0x17] = (int)(float)(((ulonglong)uVar1 & 0x7fffffff) << 1);
    }
    bVar5 = param_1[0x16] == 0;
  }
  else {
    if (uVar1 != 1) {
      if (2 < uVar1) {
        return 0;
      }
      iVar3 = *param_1;
      *(undefined4 *)(iVar3 + 0x3d10) = 0xffffffff;
      *(undefined4 *)(iVar3 + 0x3d14) = 0;
      return 0;
    }
    fVar2 = -(DAT_833c80f0 * DAT_8333a044 - (float)param_1[0x17]);
    param_1[0x17] = (int)fVar2;
    bVar5 = fVar2 == 0.0;
  }
  if (bVar5) {
    param_1[0x16] = 2;
  }
  return 0;
}

