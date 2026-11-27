// rea decompile_all
// name: FUN_82d5e220
// address: 0x82d5e220
// body: available
// range: 0x82d5e220-0x82d5e313 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d5e220(undefined8 param_1,ulonglong param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  
  piVar4 = (int *)FUN_82efc908();
  if (0x15555555 < (param_2 & 0xffffffff)) {
    func_0x823cadf8(0xffffffff82002124);
  }
  if ((ulonglong)(uint)((piVar4[2] - *piVar4) / 0xc) < (param_2 & 0xffffffff)) {
    puVar5 = (undefined4 *)FUN_82d5e0a8(piVar4 + 3,param_2);
    puVar1 = (undefined4 *)piVar4[1];
    puVar6 = puVar5;
    for (puVar7 = (undefined4 *)*piVar4; puVar7 != puVar1; puVar7 = puVar7 + 3) {
      if (puVar6 != (undefined4 *)0x0) {
        *puVar6 = *puVar7;
        puVar6[1] = puVar7[1];
        puVar6[2] = puVar7[2];
      }
      puVar6 = puVar6 + 3;
    }
    iVar2 = *piVar4;
    iVar3 = piVar4[1];
    if (iVar2 != 0) {
      func_0x8279dfd0(iVar2,1);
    }
    *piVar4 = (int)puVar5;
    piVar4[1] = (int)(puVar5 + ((iVar3 - iVar2) / 0xc) * 3);
    piVar4[2] = (int)((param_2 + (param_2 & 0x7fffffff) * 2 & 0xffffffff) << 2) + (int)puVar5;
  }
  return;
}

