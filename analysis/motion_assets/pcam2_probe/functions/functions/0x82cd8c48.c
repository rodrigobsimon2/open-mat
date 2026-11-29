// rea decompile_all
// name: FUN_82cd8c48
// address: 0x82cd8c48
// body: available
// range: 0x82cd8c48-0x82cd8d0b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 737627bb57122d4426fb292faee46e117c34f7c5bf77480ce60d5c042943aa06
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam2/seeds.tsv (sha256 45db74bb7b93003870adca6a570e7227843cabae00259b6685655c588e08da08: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cd8c48(int param_1)

{
  ulonglong uVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 0x97c) == 0) {
    iVar2 = *(int *)(param_1 + 0x95c);
    if (iVar2 == 0x41303000) {
      if (*(int *)(param_1 + 0x9d0) == *(int *)(param_1 + 0x340)) goto LAB_82cd8ce0;
    }
    else if (*(int *)(param_1 + 0x9d0) == iVar2) goto LAB_82cd8ce0;
    if (iVar2 == 0x41303000) {
      uVar1 = (ulonglong)*(uint *)(param_1 + 0x340) + 1;
    }
    else {
      uVar1 = (ulonglong)(uint)(int)*(float *)(param_1 + 0x464);
    }
    FUN_82cd3c20(param_1,*(undefined4 *)(param_1 + 0x250),uVar1,0xffffffffffffffff);
  }
  else {
    func_0x82cd7ea8();
  }
LAB_82cd8ce0:
  iVar2 = *(int *)(param_1 + 0x95c);
  if (iVar2 == 0x41303000) {
    iVar2 = *(int *)(param_1 + 0x340);
  }
  *(int *)(param_1 + 0x9d0) = iVar2;
  return;
}

