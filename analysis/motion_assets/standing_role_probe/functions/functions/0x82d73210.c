// rea decompile_all
// name: FUN_82d73210
// address: 0x82d73210
// body: available
// range: 0x82d73210-0x82d73353 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af72e3baa40aa3153619e598a2eff0e2fcb7ef3b7936a29ce2fdb5c0b5161a59
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_role_probe/seeds.tsv (sha256 af85dcb7cb629f2d22cd25d565646c41e237cb97fae54e7a6c47eaf3230629ac: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d73210(int *param_1,int param_2)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  if (*param_1 == 0) {
    return 0;
  }
  if (param_2 == 0) {
    return 0;
  }
  iVar3 = func_0x82ba4bd8();
  if (iVar3 != 0) {
    return 0;
  }
  iVar3 = *param_1;
  uVar2 = *(uint *)(*(int *)(iVar3 + 0x426c) + 0x2a8);
  if (((uVar2 & 0x20000000) != 0) || ((uVar2 & 0x10000000) != 0)) {
    if (param_1[0x89] == 0) {
      return 0;
    }
    iVar4 = func_0x82efa298(*(undefined4 *)(param_2 + 0x3040));
    iVar3 = *param_1;
    uVar2 = *(uint *)(*(int *)(iVar3 + 0x426c) + 0x2a8);
    if (iVar4 == 0) {
      uVar2 = uVar2 & 0x20000000;
    }
    else {
      uVar2 = uVar2 & 0x10000000;
    }
    if (uVar2 != 0) {
      return 0;
    }
  }
  iVar3 = func_0x822c1278(iVar3,(ulonglong)*(uint *)(iVar3 + 0x6ee4) + 0x330);
  if (iVar3 != 0) {
    iVar4 = func_0x82b7ac40();
    if (iVar4 == 0) {
      sVar1 = *(short *)(iVar3 + 2);
      if ((sVar1 == 6) || (sVar1 == 7)) {
        iVar3 = param_1[0x86];
      }
      else if ((sVar1 == 8) || (sVar1 == 9)) {
        iVar3 = param_1[0x87];
      }
      else {
        if (sVar1 != 5) {
          return 1;
        }
        iVar3 = param_1[0x88];
      }
    }
    else {
      iVar3 = param_1[0x85];
    }
    if (iVar3 != 0) {
      return 1;
    }
  }
  return 0;
}

