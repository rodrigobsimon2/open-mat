// rea decompile_all
// name: FUN_82960490
// address: 0x82960490
// body: available
// range: 0x82960490-0x829605df inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a96dd742fea14ec12719f593355c3e8ce0c53eb8f6604db7b57c2c046421a4ee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_tec_probe/seeds.tsv (sha256 6349034c551bbdfa6bde9ee37bdb753d7fa07d6ffd2be5948f93ab41582b718a: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82960490(void)

{
  int iVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  ulonglong uVar9;
  uint uVar10;
  uint uVar11;
  int local_60 [4];
  int local_50;
  int local_4c;
  
  uVar2 = FUN_82efc8fc();
  uVar3 = func_0x828fa760();
  if ((uVar3 & 0xffffffff) != 0) {
    uVar4 = func_0x82921838(uVar2,0xffffffff8210031c);
    uVar9 = 0;
    do {
      uVar5 = func_0x82a21690(uVar2,uVar4,uVar9);
      iVar1 = DAT_8344a8ac;
      if (DAT_8344a8ac != 0) {
        func_0x82b29b88(DAT_8344a8ac,4);
        func_0x82b29c10(iVar1,0x3a97a3a9);
        uVar5 = func_0x82b29fe8(iVar1,uVar5,0);
        func_0x82962010(uVar3,uVar9,uVar5);
      }
      uVar9 = uVar9 + 1;
    } while ((uVar9 & 0xffffffff) < 3);
    sVar6 = func_0x827edf38(DAT_83574a28,0);
    sVar7 = func_0x827ee008(DAT_83574a28,0);
    sVar8 = func_0x827ee160(DAT_83574a28);
    local_60[2] = (int)sVar7;
    local_60[0] = (int)sVar6;
    local_60[3] = sVar7 + 0x11c6;
    local_60[1] = sVar6 + 0x41a;
    uVar10 = 0;
    local_50 = (int)sVar8;
    local_4c = sVar8 + 2000;
    do {
      uVar11 = 0;
      do {
        func_0x82962028(uVar3,uVar11,uVar10,local_60[uVar10 * 2 + uVar11]);
        uVar11 = uVar11 + 1;
      } while (uVar11 < 2);
      uVar10 = uVar10 + 1;
    } while (uVar10 < 3);
  }
  return;
}

