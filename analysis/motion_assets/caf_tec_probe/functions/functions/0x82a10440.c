// rea decompile_all
// name: FUN_82a10440
// address: 0x82a10440
// body: available
// range: 0x82a10440-0x82a1051b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a96dd742fea14ec12719f593355c3e8ce0c53eb8f6604db7b57c2c046421a4ee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_tec_probe/seeds.tsv (sha256 6349034c551bbdfa6bde9ee37bdb753d7fa07d6ffd2be5948f93ab41582b718a: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82a10440(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  int iVar3;
  undefined8 uVar2;
  int iVar4;
  undefined2 *puVar5;
  
  iVar3 = FUN_82efc90c();
  if (*(int *)(iVar3 + 0x40c) != 0) {
    uVar2 = func_0x82a98278(iVar3,0xffffffff821033d4);
    func_0x82921030(uVar2,0);
    uVar2 = func_0x829741b0();
    iVar3 = func_0x82927978(*(undefined4 *)(iVar3 + 0x40c),uVar2);
    if (((iVar3 != 0) && (DAT_83450200 != 0)) &&
       (iVar4 = func_0x82c802c8(), iVar1 = DAT_83450204, iVar4 == 3)) {
      if (DAT_83450204 != 0) {
        if (*(int *)(DAT_83450204 + 0xfc) != 0) {
          func_0x82c85dc8(DAT_83450204);
        }
        puVar5 = (undefined2 *)
                 func_0x82ef45b8(DAT_83577bac,
                                 *(undefined2 *)((int)((param_2 & 0xffffffff) << 1) + iVar3));
        func_0x828fa780();
        uVar2 = func_0x827ecdd8();
        func_0x82c864b8(iVar1,*puVar5,uVar2,0,1);
        func_0x82c842d0(iVar1);
      }
    }
  }
  return;
}

