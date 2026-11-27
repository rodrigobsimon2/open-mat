// rea decompile_all
// name: FUN_82b9a478
// address: 0x82b9a478
// body: available
// range: 0x82b9a478-0x82b9a5af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8461920107c6f3ed9fd68a676155a83c135b246d99704ebf7b64b95358379af6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_cycle_events_probe/seeds.tsv (sha256 2b80a958e3ecfd524608f41c73e6fb978c28ff17b728464aecd5f65ee674b420: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82b9a478(undefined8 param_1,int param_2)

{
  int *piVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar1;
  longlong lVar5;
  int iVar6;
  
  piVar2 = (int *)FUN_82efc908();
  if ((param_2 == 1) &&
     (((piVar2[0x1b0e] != 0 || (*(char *)(piVar2[0x1bb9] + 0x4d1) != '\0')) &&
      (*(int *)(piVar2[0x1bb9] + 0x580) != 0)))) {
    iVar6 = piVar2[0x1bb9] + 0x24;
    iVar3 = func_0x82235cb0(iVar6,0x92,0);
    iVar4 = func_0x82235cb0(iVar6,0xdf,0);
    uVar1 = (ulonglong)(iVar4 == 0);
    if (iVar4 == 0) {
      iVar4 = func_0x82235cb0(iVar6,2,0);
      uVar1 = (ulonglong)(iVar4 == 0);
      if (((iVar4 == 0) && (iVar4 = (**(code **)(*piVar2 + 0xbc))(piVar2), -1 < iVar4)) &&
         ((iVar4 < 10 && (iVar4 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08), iVar4 != 0)))) {
        iVar3 = func_0x82235cb0((ulonglong)*(uint *)(iVar4 + 0x6ee4) + 0x24,0x92,0);
      }
    }
    if ((iVar3 != 0) && (*(int *)(iVar3 + 4) == 1)) {
      uVar1 = (ulonglong)((int)uVar1 == 0);
    }
  }
  else {
    lVar5 = (ulonglong)(uint)piVar2[0x1b18] + 1;
    uVar1 = lVar5 - ((ulonglong)(uint)piVar2[0x1b18] + (ulonglong)(lVar5 == 0));
  }
  return uVar1;
}

