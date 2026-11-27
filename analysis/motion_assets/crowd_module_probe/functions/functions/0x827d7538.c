// rea decompile_all
// name: FUN_827d7538
// address: 0x827d7538
// body: available
// range: 0x827d7538-0x827d764b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_827d7538(undefined8 param_1,ulonglong param_2,undefined8 param_3,int param_4)

{
  int iVar1;
  int *piVar2;
  ulonglong uVar3;
  int iVar4;
  int *piVar5;
  ulonglong uVar6;
  
  FUN_82efc904();
  if ((param_2 & 0xffffffff) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x82f14d78(param_3,0xe,0xffffffff827d70b0,0,0);
    if ((uVar3 & 0xffffffff) != 0) {
      piVar2 = (int *)param_2;
      iVar4 = func_0x82f18a78(*piVar2,param_2 + 8,piVar2[1],0);
      if (iVar4 == 0) {
        func_0x82f190d8(uVar3);
      }
      else {
        func_0x82f190e8();
        iVar1 = *piVar2;
        uVar6 = (ulonglong)fRam833c80f8;
        trapWord(6,uVar6 & 0xffffffff,0);
        piVar5 = (int *)FUN_827d74a0();
        if (piVar5 != (int *)0x0) {
          *piVar5 = iVar4;
          piVar5[1] = (int)(1000 / (uVar6 & 0xffffffff)) * param_4;
          piVar5[2] = 0;
          piVar5[3] = iVar1;
          func_0x82f19fb8(piVar5,0,0);
        }
        func_0x82f19160(uVar3);
        func_0x82f18d90(uVar3,0,4);
        func_0x827d59e8(*piVar2,uVar3,1);
      }
    }
  }
  return uVar3;
}

