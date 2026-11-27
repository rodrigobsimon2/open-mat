// rea decompile_all
// name: FUN_82c87d50
// address: 0x82c87d50
// body: available
// range: 0x82c87d50-0x82c87e17 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c87d50(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  int iVar3;
  undefined8 uVar1;
  int iVar4;
  undefined8 uVar2;
  longlong lVar5;
  undefined4 local_50 [20];
  
  iVar3 = FUN_82efc908();
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(param_3);
  FUN_82efcac0(local_50,param_2,0x20);
  *(undefined4 *)(iVar3 + 4) = local_50[0];
  if (*(int *)(iVar3 + 8) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 8),2);
    *(undefined4 *)(iVar3 + 8) = 0;
  }
  lVar5 = ((ulonglong)*(uint *)(iVar3 + 4) & 0x1fffffff) << 3;
  if (0x1fffffff < *(uint *)(iVar3 + 4)) {
    lVar5 = -1;
  }
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar2 = func_0x8279dd90((lVar5 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar2 = func_0x8279cf88(lVar5);
  }
  *(int *)(iVar3 + 8) = (int)uVar2;
  FUN_82efcac0(uVar2,param_2 + 0x20,*(int *)(iVar3 + 4) << 3);
  func_0x8279d358(uVar1);
  return;
}

