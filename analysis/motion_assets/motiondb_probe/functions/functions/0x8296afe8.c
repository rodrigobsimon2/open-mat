// rea decompile_all
// name: FUN_8296afe8
// address: 0x8296afe8
// body: available
// range: 0x8296afe8-0x8296b0eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_8296afe8(undefined8 param_1,undefined8 param_2,ulonglong param_3)

{
  undefined1 *puVar3;
  undefined8 uVar1;
  ulonglong uVar2;
  int iVar4;
  undefined1 *puVar5;
  undefined *puVar6;
  ulonglong uVar7;
  longlong lVar8;
  undefined1 uStack_31;
  undefined1 local_30;
  undefined1 local_2f;
  undefined1 local_2e;
  undefined1 local_2d;
  
  puVar3 = (undefined1 *)FUN_82efc90c();
  if ((param_3 & 0xffffffff) != 0) {
    puVar5 = &uStack_31;
    puVar6 = &UNK_82100b53;
    lVar8 = 7;
    do {
      puVar6 = puVar6 + 1;
      puVar5 = puVar5 + 1;
      *puVar5 = *puVar6;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
    local_30 = *puVar3;
    local_2f = puVar3[1];
    local_2e = puVar3[2];
    local_2d = puVar3[3];
    uVar1 = FUN_82ef17a8(DAT_83577768,&local_30,param_3);
    uVar2 = func_0x82ef10e8(DAT_83577768,uVar1,param_3);
    if ((((uVar2 & 0xffffffff) != 0) &&
        (uVar7 = ((ulonglong)*(uint *)param_3 & 0x7ffffff) * 0x20 + param_3 + 4, uVar7 != 0)) &&
       ((uVar2 & 0xffffffff) != (uVar7 & 0xffffffff))) {
      do {
        if ((*(int *)((int)uVar2 + 0x1c) != 0) &&
           (iVar4 = func_0x827a0308(param_2,uVar2 + 8,6), iVar4 == 0)) {
          return uVar2;
        }
        uVar2 = uVar2 + 0x20;
      } while ((uVar2 & 0xffffffff) != (uVar7 & 0xffffffff));
    }
  }
  return 0;
}

