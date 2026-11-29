// rea decompile_all
// name: FUN_82cd7d68
// address: 0x82cd7d68
// body: available
// range: 0x82cd7d68-0x82cd7ea7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 737627bb57122d4426fb292faee46e117c34f7c5bf77480ce60d5c042943aa06
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam2/seeds.tsv (sha256 45db74bb7b93003870adca6a570e7227843cabae00259b6685655c588e08da08: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cd7d68(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar6;
  int *piVar7;
  undefined8 uVar5;
  uint *puVar8;
  longlong lVar9;
  undefined8 uVar10;
  longlong lVar11;
  
  iVar6 = FUN_82efc900();
  piVar7 = (int *)FUN_82eda978(*(undefined4 *)(iVar6 + 0x254));
  iVar4 = (int)((param_2 + (param_2 & 0x7fffffff) * 2 & 0xffffffff) << 2);
  iVar2 = *(int *)(iVar4 + *piVar7);
  piVar7 = (int *)FUN_82eda978(*(undefined4 *)(iVar6 + 0x254));
  lVar11 = (param_3 & 0x1fffffff) * 8;
  iVar2 = *piVar7 + (int)lVar11 + iVar2;
  if (7 < (param_2 - 1 & 0xffffffff)) {
    return 0;
  }
  if (((int)(param_2 - 1) != 0) && (param_2 != 2)) {
    if (param_2 == 3) {
      uVar10 = 0x3c;
      goto LAB_82cd7e00;
    }
    if ((param_2 == 4) || (param_2 == 5)) {
      uVar10 = 0x5c;
      goto LAB_82cd7e00;
    }
  }
  uVar10 = 0x68;
LAB_82cd7e00:
  uVar5 = func_0x82cd0dc0(iVar6,param_2);
  piVar7 = (int *)FUN_82eda978(*(undefined4 *)(iVar6 + 0x254));
  uVar3 = *(uint *)(*piVar7 + iVar4);
  puVar8 = (uint *)FUN_82eda978(*(undefined4 *)(iVar6 + 0x254));
  lVar9 = (ulonglong)*puVar8 + lVar11 + (ulonglong)uVar3;
  lVar11 = lVar9 + 0x6c;
  uVar1 = *(undefined4 *)((int)lVar9 + 0x6c);
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    uVar10 = func_0x82cd0f18(uVar5,*(undefined4 *)(iVar2 + 0x70),uVar10,uVar1,2,0x30000,lVar11);
  }
  else {
    uVar10 = func_0x82cd0f18(uVar5,*(undefined4 *)(iVar2 + 0x70),uVar10,uVar1,1,0x30000,lVar11);
  }
  return uVar10;
}

