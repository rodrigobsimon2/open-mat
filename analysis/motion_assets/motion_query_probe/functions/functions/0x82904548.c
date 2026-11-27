// rea decompile_all
// name: FUN_82904548
// address: 0x82904548
// body: available
// range: 0x82904548-0x8290465b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82904548(undefined8 param_1,ulonglong param_2)

{
  uint uVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  undefined1 auStack_3b0 [944];
  
  lVar2 = FUN_82efc8f0();
  lVar6 = 0;
  uVar1 = *(uint *)((int)((param_2 + 1 & 0xffffffff) << 2) + (int)lVar2);
  lVar4 = (ulonglong)uVar1 - 1;
  iVar5 = (int)lVar4;
  if (0 < iVar5) {
    do {
      if ((int)lVar6 < iVar5) {
        lVar7 = lVar4 - lVar6;
        lVar8 = lVar4;
        do {
          lVar3 = ((param_2 & 0x1ffffff) * 0x80 + lVar8) * 0x354 + lVar2;
          if (*(int *)((int)lVar3 + 0xc) < *(int *)((int)lVar3 + -0x348)) {
            FUN_82efcac0(auStack_3b0,lVar3 + -0x348,0x354);
            FUN_82efcac0(lVar3 + -0x348,lVar3 + 0xc,0x354);
            FUN_82efcac0(lVar3 + 0xc,auStack_3b0,0x354);
          }
          lVar7 = lVar7 + -1;
          lVar8 = lVar8 + -1;
        } while (lVar7 != 0);
      }
      lVar6 = lVar6 + 1;
    } while ((int)lVar6 < iVar5);
  }
  lVar4 = 0;
  if (0 < (int)uVar1) {
    do {
      lVar6 = ((param_2 & 0x1ffffff) * 0x80 + lVar4) * 0x354 + lVar2;
      func_0x82903600(lVar2,*(undefined4 *)((int)lVar6 + 0x358),lVar6 + 0x18,lVar6 + 0x98,
                      lVar6 + 0x138);
      func_0x82903600(lVar2,*(undefined4 *)((int)lVar6 + 0x35c),lVar6 + 0x1b8,lVar6 + 0x238,
                      lVar6 + 0x2d8);
      lVar4 = lVar4 + 1;
    } while ((int)lVar4 < (int)uVar1);
  }
  return;
}

