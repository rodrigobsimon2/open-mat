// rea decompile_all
// name: FUN_82cd16a8
// address: 0x82cd16a8
// body: available
// range: 0x82cd16a8-0x82cd1837 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 737627bb57122d4426fb292faee46e117c34f7c5bf77480ce60d5c042943aa06
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam2/seeds.tsv (sha256 45db74bb7b93003870adca6a570e7227843cabae00259b6685655c588e08da08: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cd16a8(undefined8 param_1,int param_2,longlong param_3,longlong param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar4;
  int *piVar5;
  longlong lVar3;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar4 = FUN_82efc8fc();
  if (*(int *)(iVar4 + 0x250) < 4) {
    iVar6 = (*(int *)(iVar4 + 800) == 1) + 1;
  }
  else {
    iVar6 = 1;
  }
  if (((((int)*(char *)(param_2 + 8) << 8 | (int)*(char *)(param_2 + 9)) << 8 |
       (int)*(char *)(param_2 + 10)) << 8 | (int)*(char *)(param_2 + 0xb)) == 0x41303000) {
    iVar8 = 0;
    do {
      piVar5 = (int *)FUN_82eda978(*(undefined4 *)(iVar4 + 0x254));
      iVar7 = *(int *)(*piVar5 + iVar6 * 0xc);
      piVar5 = (int *)FUN_82eda978(*(undefined4 *)(iVar4 + 0x254));
      uVar2 = *(uint *)((iVar6 + 0x262) * 4 + iVar4);
      iVar7 = iVar8 + iVar7 + *piVar5;
      uVar1 = *(uint *)(iVar7 + 0x78);
      FUN_82efcac0(param_4,(((ulonglong)(uVar1 >> 0x1f) -
                             ((ulonglong)(uVar2 >> 0x1f) +
                             (ulonglong)((ulonglong)uVar2 < (ulonglong)uVar1)) & (ulonglong)uVar2) +
                           (ulonglong)*(uint *)(iVar7 + 0x74)) * 0x68 + param_3,0x68);
      iVar8 = iVar8 + 8;
      param_4 = param_4 + 0x68;
    } while (iVar8 < 0x20);
  }
  else {
    lVar3 = func_0x82cd0e30(iVar4,iVar6,(int)*(float *)(param_2 + 4),0xffffffffffffffff);
    param_3 = lVar3 * 0x68 + param_3;
    FUN_82efcac0(param_4,param_3,0x68);
    FUN_82efcac0(param_4 + 0x68,param_3,0x68);
    FUN_82efcac0(param_4 + 0xd0,param_3,0x68);
    FUN_82efcac0(param_4 + 0x138,param_3,0x68);
  }
  return;
}

