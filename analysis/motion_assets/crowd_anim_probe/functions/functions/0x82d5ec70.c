// rea decompile_all
// name: FUN_82d5ec70
// address: 0x82d5ec70
// body: available
// range: 0x82d5ec70-0x82d5ed3b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d5ec70(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  int iVar2;
  int *piVar4;
  undefined8 uVar3;
  int iVar5;
  int *piVar6;
  undefined1 local_40;
  
  piVar4 = (int *)FUN_82efc904();
  if (0xfffffff < (param_2 & 0xffffffff)) {
    func_0x823cadf8(0xffffffff82002124);
  }
  if ((ulonglong)(uint)(piVar4[2] - *piVar4 >> 4) < (param_2 & 0xffffffff)) {
    piVar6 = piVar4 + 3;
    uVar3 = func_0x82de58a8(piVar6,param_2);
    func_0x82ea9738(*piVar4,piVar4[1],uVar3,piVar6,0,local_40);
    iVar1 = *piVar4;
    iVar2 = piVar4[1];
    if (iVar1 != 0) {
      FUN_82d5ebb8(iVar1,iVar2,piVar6,local_40);
      func_0x8279dfd0(*piVar4,1);
    }
    iVar5 = (int)uVar3;
    *piVar4 = iVar5;
    piVar4[2] = (int)((param_2 & 0xffffffff) << 4) + iVar5;
    piVar4[1] = (iVar2 - iVar1 >> 4) * 0x10 + iVar5;
  }
  return;
}

