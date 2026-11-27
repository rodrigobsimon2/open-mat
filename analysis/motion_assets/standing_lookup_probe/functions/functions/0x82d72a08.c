// rea decompile_all
// name: FUN_82d72a08
// address: 0x82d72a08
// body: available
// range: 0x82d72a08-0x82d72bfb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82d72a08(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  uint uVar1;
  int iVar2;
  longlong lVar3;
  ulonglong uVar4;
  
  uVar1 = (int)param_1 / 10 + ((int)param_1 >> 0x1f);
  uVar4 = (longlong)(int)uVar1 + (ulonglong)(uVar1 >> 0x1f);
  uVar4 = uVar4 + (uVar4 & 0x3fffffff) * 4 & 0x7fffffff;
  lVar3 = param_1 + uVar4 * -2;
  iVar2 = FUN_82d71a10(param_1,0xd80000,param_3,uVar4 * 2,lVar3);
  if (iVar2 != 0) {
    return lVar3;
  }
  iVar2 = func_0x82d726f8(param_1,0xd80000);
  if (iVar2 == 0) {
    iVar2 = func_0x82d72898(param_1,0xd80000);
    if (iVar2 == 0) {
      return param_1;
    }
    iVar2 = (int)param_1;
    if (iVar2 < 0) goto LAB_82d72be8;
    if ((0x83d < iVar2) && (iVar2 < 0x848)) {
      return param_1;
    }
    if (iVar2 < 0x816) {
      if (0x81f < iVar2) goto LAB_82d72b88;
      if (0x829 < iVar2) goto LAB_82d72bac;
      if (0x833 < iVar2) goto LAB_82d72bd0;
    }
    else {
      if (iVar2 < 0x820) {
        return param_1;
      }
LAB_82d72b88:
      if (iVar2 < 0x82a) {
        return param_1;
      }
LAB_82d72bac:
      if (iVar2 < 0x834) {
        return param_1;
      }
LAB_82d72bd0:
      if (iVar2 < 0x83e) {
        return param_1;
      }
    }
    if ((0x80b < iVar2) && (iVar2 < 0x816)) {
      return param_1;
    }
LAB_82d72be8:
    return lVar3 + 2000;
  }
  iVar2 = (int)param_1;
  if (iVar2 < 0) goto LAB_82d72b1c;
  if ((0x455 < iVar2) && (iVar2 < 0x460)) {
    return param_1;
  }
  if (iVar2 < 0x42e) {
    if (0x437 < iVar2) goto LAB_82d72abc;
    if (0x441 < iVar2) goto LAB_82d72ae0;
    if (1099 < iVar2) goto LAB_82d72b04;
  }
  else {
    if (iVar2 < 0x438) {
      return param_1;
    }
LAB_82d72abc:
    if (iVar2 < 0x442) {
      return param_1;
    }
LAB_82d72ae0:
    if (iVar2 < 0x44c) {
      return param_1;
    }
LAB_82d72b04:
    if (iVar2 < 0x456) {
      return param_1;
    }
  }
  if ((0x423 < iVar2) && (iVar2 < 0x42e)) {
    return param_1;
  }
LAB_82d72b1c:
  return lVar3 + 1000;
}

