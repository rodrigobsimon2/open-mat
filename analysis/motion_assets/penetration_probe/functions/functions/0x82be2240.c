// rea decompile_all
// name: FUN_82be2240
// address: 0x82be2240
// body: available
// range: 0x82be2240-0x82be230f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 9da06d3652ae53b5cc0a51b0f474cd2dd33122c3033e09ccb8025e43767025da
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/penetration_probe/seeds.tsv (sha256 3228f7879ae22b636d1429da6281cf3bc021569f1263fa86b1cc61e94a661072: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82be2240(void)

{
  undefined4 uVar1;
  undefined8 uVar2;
  int iVar4;
  ulonglong uVar3;
  uint *puVar5;
  ulonglong uVar6;
  int iVar7;
  uint local_70;
  int local_6c [3];
  undefined1 auStack_60 [96];
  
  uVar2 = FUN_82efc904();
  uVar1 = DAT_835749c4;
  iVar7 = 0;
  iVar4 = func_0x8224a5b8(DAT_835749c4,0xffffffff82136db8,auStack_60);
  if ((iVar4 != 0) && (uVar3 = func_0x8224c598(uVar1,auStack_60,0), (uVar3 & 0xffffffff) != 0)) {
    puVar5 = (uint *)func_0x82249e18();
    func_0x82be2118(local_6c,uVar2,&local_70);
    uVar6 = (ulonglong)*puVar5;
    if (uVar6 != 0) {
      iVar4 = 0;
      do {
        if (*(int *)((int)puVar5 + iVar4 + 4) == local_6c[0]) {
          iVar7 = (int)puVar5 + local_70 * 0x14 + iVar4 + 8;
        }
        iVar4 = iVar4 + 0x2c;
        uVar6 = uVar6 - 1;
      } while (uVar6 != 0);
    }
    func_0x8224bc88(DAT_835749c4,uVar3);
  }
  return iVar7;
}

