// rea decompile_all
// name: FUN_82cd1218
// address: 0x82cd1218
// body: available
// range: 0x82cd1218-0x82cd12d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 737627bb57122d4426fb292faee46e117c34f7c5bf77480ce60d5c042943aa06
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam2/seeds.tsv (sha256 45db74bb7b93003870adca6a570e7227843cabae00259b6685655c588e08da08: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cd1218(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  int *piVar4;
  uint *puVar5;
  int iVar6;
  
  piVar3 = (int *)FUN_82efc904();
  if (piVar3[0x94] < 4) {
    iVar6 = (piVar3[200] == 1) + 1;
  }
  else {
    iVar6 = 1;
  }
  piVar4 = (int *)FUN_82eda978(piVar3[0x95]);
  uVar1 = *(uint *)(*piVar4 + iVar6 * 0xc + 8);
  piVar4 = (int *)FUN_82eda978(piVar3[0x95]);
  uVar2 = *(uint *)(*piVar4 + iVar6 * 0xc);
  puVar5 = (uint *)FUN_82eda978(piVar3[0x95]);
  (**(code **)(*piVar3 + 0x30))
            (piVar3,param_2,
             ((ulonglong)uVar1 & 0x1fffffff) * 8 + (ulonglong)*puVar5 + (ulonglong)uVar2 + 0x6c,
             param_3);
  return;
}

