// rea decompile_all
// name: FUN_829f10f8
// address: 0x829f10f8
// body: available
// range: 0x829f10f8-0x829f11d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a96dd742fea14ec12719f593355c3e8ce0c53eb8f6604db7b57c2c046421a4ee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_tec_probe/seeds.tsv (sha256 6349034c551bbdfa6bde9ee37bdb753d7fa07d6ffd2be5948f93ab41582b718a: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829f10f8(undefined8 param_1,ulonglong param_2)

{
  undefined8 uVar1;
  int iVar2;
  undefined4 uVar3;
  ulonglong uVar4;
  char **ppcVar5;
  ulonglong uVar6;
  uint local_50;
  undefined4 local_4c;
  char *local_48 [18];
  
  uVar1 = FUN_82efc900();
  local_48[3] = (char *)0x0;
  local_48[0] = "CAF_TEC_CUSTOM";
  local_48[1] = "CAF_TEC_LIST";
  uVar4 = 0;
  local_48[2] = (char *)0x1;
  uVar3 = 0;
  if ((int)param_2 < 0) {
    uVar6 = 0;
    ppcVar5 = local_48;
    do {
      func_0x82a98278(uVar1,*ppcVar5);
      iVar2 = func_0x82921260();
      if (iVar2 != 0) {
        uVar3 = *(undefined4 *)((int)local_48 + (int)((uVar6 & 0xffffffff) << 2) + 8);
        uVar4 = uVar6;
        break;
      }
      uVar6 = uVar6 + 1;
      ppcVar5 = ppcVar5 + 1;
    } while ((int)uVar6 < 2);
  }
  else {
    uVar3 = 1;
    uVar4 = param_2;
  }
  local_50 = 0;
  local_4c = 0;
  func_0x82a99a48(uVar1,*(undefined4 *)((int)local_48 + (int)((uVar4 & 0xffffffff) << 2)),uVar3,
                  &local_50,&local_4c);
  uVar4 = (ulonglong)local_50;
  local_50 = (uint)(uVar4 + 1);
  func_0x82a999a0(uVar1,uVar4 + 1,local_4c);
  return;
}

