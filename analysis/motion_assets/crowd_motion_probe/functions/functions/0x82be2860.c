// rea decompile_all
// name: FUN_82be2860
// address: 0x82be2860
// body: available
// range: 0x82be2860-0x82be299b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be2860(undefined8 param_1,longlong param_2,int param_3,undefined8 param_4,
                 undefined8 param_5)

{
  longlong lVar1;
  longlong lVar2;
  undefined4 uVar3;
  int iVar4;
  double extraout_f1;
  double dVar5;
  undefined1 auStack_f60 [1296];
  undefined1 auStack_a50 [1296];
  undefined1 auStack_540 [1344];
  
  iVar4 = (int)param_5;
  uVar3 = (undefined4)((ulonglong)param_5 >> 0x20);
  lVar2 = FUN_82efc908();
  lVar1 = CONCAT44(uVar3,iVar4);
  if (iVar4 < 2) {
    dVar5 = extraout_f1;
    func_0x82be1e48(auStack_f60);
    if ((int)param_2 == -1) {
      FUN_82efcac0(auStack_f60,lVar1 * 0x3094 + lVar2 + 0x5a14,0x508);
      func_0x82e164d8(auStack_f60);
    }
    else {
      func_0x82e16058(auStack_f60,param_2 * 0x2d8 + lVar2 + 0x1ec,0xffffffffffffffff);
    }
    *(int *)((int)((lVar1 + 0x35e0U & 0xffffffff) << 2) + (int)lVar2) = (int)param_2;
    if (param_3 < 0) {
      param_3 = 1;
    }
    if (dVar5 < 1.0) {
      func_0x82be1e48(auStack_a50);
      func_0x82e16058(auStack_a50,lVar2 + 0x1ec,0xffffffffffffffff);
      func_0x82be1e48(auStack_540);
      func_0x82e16148(dVar5,auStack_540,auStack_a50,auStack_f60);
      lVar2 = lVar1 * 0x3094 + lVar2;
      FUN_82efcac0(lVar2 + 0x5f1c,auStack_540,0x508);
    }
    else {
      lVar2 = lVar1 * 0x3094 + lVar2;
      FUN_82efcac0(lVar2 + 0x5f1c,auStack_f60,0x508);
    }
    *(float *)((int)lVar2 + 0x6424) = (float)(longlong)param_3;
  }
  return;
}

