// rea decompile_all
// name: FUN_82e97160
// address: 0x82e97160
// body: available
// range: 0x82e97160-0x82e9721b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_82e97160(uint param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  ulonglong uVar3;
  int iStack_30;
  byte *pbStack_2c;
  int aiStack_28 [4];
  
  iStack_30 = 0;
  pbStack_2c = (byte *)0x0;
  aiStack_28[0] = 0;
  iVar1 = FUN_82e96f10(&iStack_30,&pbStack_2c,aiStack_28);
  if (iVar1 != 0) {
    uVar2 = 0xffffffff;
    uVar3 = (ulonglong)*(uint *)(iStack_30 + 0xc);
    if (uVar3 != 0) {
      do {
        if (*pbStack_2c == param_1) {
          uVar2 = (uint)pbStack_2c[1];
        }
        pbStack_2c = pbStack_2c + 4;
        uVar3 = uVar3 - 1;
      } while (uVar3 != 0);
      if ((-1 < (int)uVar2) && (uVar2 + param_2 < *(uint *)(iStack_30 + 0x10))) {
        return *(undefined4 *)((uVar2 + param_2) * 4 + aiStack_28[0]);
      }
    }
  }
  return 0;
}

