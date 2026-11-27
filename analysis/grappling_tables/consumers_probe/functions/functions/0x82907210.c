// rea decompile_all
// name: FUN_82907210
// address: 0x82907210
// body: available
// range: 0x82907210-0x82907313 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82907210(undefined8 param_1,undefined8 param_2,longlong param_3,undefined8 param_4)

{
  bool bVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = (int)param_4;
  uVar4 = (undefined4)((ulonglong)param_4 >> 0x20);
  uVar2 = FUN_82efc908();
  if (7 < (param_3 - 1U & 0xffffffff)) {
    return 0;
  }
  bVar1 = (int)(param_3 - 1U) != 0;
  if (param_3 == 2 && bVar1) {
LAB_82907260:
    iVar6 = 2;
  }
  else {
    if (param_3 != 3 || !bVar1) {
      if (param_3 == 4 && bVar1) goto LAB_82907260;
      if (param_3 == 5 && bVar1) {
        iVar6 = 4;
        goto LAB_8290727c;
      }
      if (param_3 != 6 || !bVar1) {
        if (param_3 == 7 && bVar1) {
          iVar6 = 3;
          goto LAB_8290727c;
        }
        if (!bVar1) {
          iVar6 = 0xb;
          goto LAB_8290727c;
        }
      }
    }
    iVar6 = 5;
  }
LAB_8290727c:
  if ((((iVar5 < iVar6) && (DAT_83577004 != 0)) &&
      (uVar3 = func_0x82edbb18(DAT_83577004,param_3,CONCAT44(uVar4,iVar5)), iVar5 = DAT_8344a8ac,
      (uVar3 & 0xffffffff) != 0)) && (DAT_8344a8ac != 0)) {
    func_0x82b29b88(DAT_8344a8ac,2);
    func_0x82b29c10(iVar5,0x5e77116f);
    uVar3 = func_0x82b29cb0(iVar5,uVar3,0);
    if ((uVar3 & 0xffffffff) != 0) {
      func_0x827a0a78(uVar2,param_2,uVar3);
      return 1;
    }
  }
  return 0;
}

