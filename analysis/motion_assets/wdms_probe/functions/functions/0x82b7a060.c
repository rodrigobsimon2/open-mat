// rea decompile_all
// name: FUN_82b7a060
// address: 0x82b7a060
// body: available
// range: 0x82b7a060-0x82b7a1a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c97e1aba3cbb9bc182d7d643536dda0225bc998f9c5fb49a9de91c362b9d3cb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdms_probe/seeds.tsv (sha256 16592469dc2eb7dcaaa351b94cecc9fc36f71c912a03b37cb8824b0fd8a4ff4d: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82b7a060(int param_1,int param_2)

{
  ulonglong uVar1;
  int *piVar2;
  int iVar5;
  ulonglong uVar3;
  ulonglong uVar4;
  int iVar6;
  
  if (*(uint *)(param_1 + 0x294) != 0xffffffff) {
    return (ulonglong)*(uint *)(param_1 + 0x294);
  }
  uVar3 = 0;
  piVar2 = (int *)(DAT_83574a08 + 0x17c);
  while( true ) {
    uVar1 = uVar3;
    iVar5 = (int)uVar1;
    if ((iVar5 < 0) || (9 < iVar5)) {
      iVar6 = 0;
    }
    else {
      iVar6 = *piVar2;
    }
    if (*(int *)(*(int *)(iVar6 + 0x426c) + 0x414) == iRam8333a048) break;
    uVar3 = uVar1 + 1;
    piVar2 = piVar2 + 1;
    uVar1 = 0xffffffffffffffff;
    if (1 < (int)uVar3) {
LAB_82b7a0e0:
      iVar5 = *(int *)(DAT_83574a08 + 0x17c);
      uVar3 = 0xffffffffffffffff;
      uVar4 = 0xffffffffffffffff;
      if (-1 < *(int *)(iVar5 + 0x670)) {
        uVar3 = (ulonglong)*(uint *)(*(int *)(iVar5 + 0x426c) + 0x414);
      }
      if (-1 < *(int *)(*(int *)(DAT_83574a08 + 0x180) + 0x670)) {
        uVar4 = (ulonglong)*(uint *)(*(int *)(*(int *)(DAT_83574a08 + 0x180) + 0x426c) + 0x414);
      }
      if ((int)uVar3 < 0) {
        if (-1 < (int)uVar4) {
          uVar1 = 1;
        }
      }
      else if ((int)uVar4 < 0) {
        uVar1 = 0;
      }
      else {
        uVar1 = ((uVar4 & 0xffffffff) >> 0x1f) + (longlong)((int)uVar3 >> 0x1f) +
                (ulonglong)(uVar4 <= uVar3);
      }
LAB_82b7a150:
      if ((param_2 != 0) && ((int)uVar1 < 0)) {
        if ((cRam83574902 == '\x01') || (cRam83574902 == '\x02')) {
          *(undefined4 *)(param_1 + 0x294) = 1;
          return 1;
        }
        uVar1 = 0;
        *(undefined4 *)(param_1 + 0x294) = 0;
      }
      return uVar1;
    }
  }
  if (-1 < iVar5) goto LAB_82b7a150;
  goto LAB_82b7a0e0;
}

