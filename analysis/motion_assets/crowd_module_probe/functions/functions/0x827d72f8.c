// rea decompile_all
// name: FUN_827d72f8
// address: 0x827d72f8
// body: available
// range: 0x827d72f8-0x827d73db inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_827d72f8(undefined8 param_1,longlong param_2)

{
  uint uVar1;
  uint *puVar3;
  ulonglong uVar2;
  ulonglong uVar4;
  uint uVar5;
  longlong lVar6;
  ulonglong uVar7;
  longlong lVar8;
  
  puVar3 = (uint *)FUN_82efc8f8();
  uVar4 = param_2 + (ulonglong)puVar3[2];
  uVar2 = func_0x82f910e8(uRam833458ec,(uVar4 + (uVar4 & 0x3fffffff) * 4 & 0x3fffffff) << 2);
  if ((uVar2 & 0xffffffff) != 0) {
    uVar1 = (int)(puVar3[1] - *puVar3) / 0x14;
    if (*puVar3 != 0) {
      if (uVar1 != 0) {
        lVar8 = 0;
        lVar6 = (longlong)(int)uVar1;
        uVar7 = uVar2;
        do {
          if ((uVar7 & 0xffffffff) != 0) {
            func_0x82f19f88(uVar7);
          }
          func_0x82f1a028(uVar7,lVar8 + (ulonglong)*puVar3);
          func_0x82f19fa0(lVar8 + (ulonglong)*puVar3);
          lVar6 = lVar6 + -1;
          lVar8 = lVar8 + 0x14;
          uVar7 = uVar7 + 0x14;
        } while (lVar6 != 0);
      }
      func_0x82f91218(uRam833458ec,*puVar3);
    }
    uVar5 = (uint)uVar2;
    *puVar3 = uVar5;
    puVar3[2] = (uint)uVar4;
    uVar2 = 1;
    puVar3[1] = (int)(((longlong)(int)uVar1 + ((ulonglong)uVar1 & 0x3fffffff) * 4 & 0xffffffff) << 2
                     ) + uVar5;
  }
  return uVar2;
}

