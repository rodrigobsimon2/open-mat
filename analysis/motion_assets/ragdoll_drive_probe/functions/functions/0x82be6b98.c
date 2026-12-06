// rea decompile_all
// name: FUN_82be6b98
// address: 0x82be6b98
// body: available
// range: 0x82be6b98-0x82be6c63 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be6b98(undefined8 param_1,longlong param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,ulonglong param_6)

{
  longlong lVar1;
  ulonglong uVar2;
  int *piVar3;
  int iVar4;
  longlong lVar5;
  longlong lVar6;
  uint in_stack_0000005c;
  int iStack_604;
  undefined1 local_600 [96];
  undefined1 auStack_5a0 [1384];
  int local_38;
  int local_34;
  
  lVar1 = FUN_82efc90c();
  if ((int)in_stack_0000005c < 2) {
    piVar3 = &iStack_604;
    lVar5 = 0;
    iVar4 = 0;
    uVar2 = 1;
    lVar6 = 0x17;
    do {
      if ((uVar2 & param_6) != 0) {
        piVar3 = piVar3 + 1;
        *piVar3 = iVar4;
        lVar5 = lVar5 + 1;
      }
      iVar4 = iVar4 + 1;
      uVar2 = (uVar2 & 0x7fffffff) << 1 | uVar2 >> 0x1f;
      lVar6 = lVar6 + -1;
    } while (lVar6 != 0);
    FUN_82be2ac0(auStack_5a0,param_3,local_600,lVar5,param_4,param_5);
    lVar1 = (ulonglong)in_stack_0000005c * 0x3094 + lVar1 + 0x5a14;
    FUN_82efcac0(param_2 * 0x57c + lVar1 + 0xa14,auStack_5a0,0x57c);
    *(float *)((int)((param_2 + 0xc1eU & 0xffffffff) << 2) + (int)lVar1) =
         (float)(longlong)(local_34 + local_38);
  }
  return;
}

