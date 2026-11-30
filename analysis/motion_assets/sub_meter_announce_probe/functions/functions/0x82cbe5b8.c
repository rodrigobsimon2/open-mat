// rea decompile_all
// name: FUN_82cbe5b8
// address: 0x82cbe5b8
// body: available
// range: 0x82cbe5b8-0x82cbe803 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cbe5b8(void)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  
  iVar1 = FUN_82efc904();
  if (*(int *)(iVar1 + 0x74d8) != 5) {
    *(undefined4 *)(iVar1 + 0x76a8) = 0;
    *(undefined4 *)(iVar1 + 0x76a4) = 0;
    *(undefined4 *)(iVar1 + 0x74e8) = 0;
    iVar2 = func_0x822c2840(*(undefined4 *)(iVar1 + 0x7518));
    if (((iVar2 == 0) || (*(short *)(iVar2 + 2) != 5)) &&
       ((iVar2 = func_0x822c2840(*(undefined4 *)(iVar1 + 0x751c)), iVar2 == 0 ||
        (*(short *)(iVar2 + 2) != 5)))) {
      iVar2 = func_0x822c2840(*(undefined4 *)(iVar1 + 0x7518));
      if (((iVar2 == 0) || ((*(short *)(iVar2 + 2) != 6 && (*(short *)(iVar2 + 2) != 7)))) &&
         ((iVar2 = func_0x822c2840(*(undefined4 *)(iVar1 + 0x751c)), iVar2 == 0 ||
          ((*(short *)(iVar2 + 2) != 6 && (*(short *)(iVar2 + 2) != 7)))))) {
        iVar2 = func_0x822c2840(*(undefined4 *)(iVar1 + 0x7518));
        if (((iVar2 != 0) && ((*(short *)(iVar2 + 2) == 8 || (*(short *)(iVar2 + 2) == 9)))) ||
           ((iVar2 = func_0x822c2840(*(undefined4 *)(iVar1 + 0x751c)), iVar2 != 0 &&
            ((*(short *)(iVar2 + 2) == 8 || (*(short *)(iVar2 + 2) == 9)))))) {
          *(undefined4 *)(iVar1 + 0x74e8) = 2;
          *(undefined4 *)(iVar1 + 0x76a8) = 3;
        }
      }
      else {
        *(undefined4 *)(iVar1 + 0x76a8) = 1;
        *(undefined4 *)(iVar1 + 0x74e8) = 1;
      }
    }
    else {
      *(undefined4 *)(iVar1 + 0x76a8) = 2;
      *(undefined4 *)(iVar1 + 0x74e8) = 3;
    }
    *(int *)(iVar1 + 0x76ac) = *(int *)(iVar1 + 0x76a8);
    *(uint *)(iVar1 + 0x76a0) = (uint)(*(int *)(iVar1 + 0x76a8) != 0);
    iVar2 = DAT_8344ac98;
    if (DAT_8344ac98 != 0) {
      func_0x82b8c638(DAT_8344ac98);
      func_0x8324bda4(iVar2);
      *(undefined4 *)(iVar2 + 0x4e08) = 0;
      *(undefined4 *)(iVar2 + 0x1c) = 0;
      func_0x8324bdb4(iVar2);
      func_0x8324bda4(iVar2);
      *(undefined4 *)(iVar2 + 0x4e0c) = 0;
      *(undefined4 *)(iVar2 + 0x1c) = 0;
      func_0x8324bdb4(iVar2);
      func_0x82b8c680(iVar2);
      func_0x82b8c6c8(iVar2);
      func_0x82b8c710(iVar2);
      func_0x82b8c758(iVar2);
    }
    if (*(int *)(iVar1 + 0x76a0) != 0) {
      uVar3 = func_0x82c5d3e8(*(undefined4 *)(iVar1 + 0x7518));
      *(undefined2 *)(iVar1 + 0x76b0) = uVar3;
      *(undefined4 *)(iVar1 + 0x7710) = DAT_833c80d4;
      if ((*(int *)(iVar1 + 0x74d4) != 2) &&
         (*(undefined4 *)(iVar1 + 0x74d4) = 2, *(int *)(iVar1 + 0x74d8) != 0)) {
        *(undefined4 *)(iVar1 + 0x74d8) = 0;
        *(undefined4 *)(iVar1 + 0x68dc) = 0x3f800000;
        *(undefined4 *)(iVar1 + 0x7564) = 0;
        *(undefined4 *)(iVar1 + 0x7568) = 0;
        *(undefined4 *)(iVar1 + 0x756c) = 0;
        *(undefined4 *)(iVar1 + 0x7684) = 1;
        *(undefined4 *)(iVar1 + 0x7570) = 0;
      }
      if (*(int *)(iVar1 + 0x74d8) != 5) {
        *(undefined4 *)(iVar1 + 0x74d8) = 5;
        *(undefined4 *)(iVar1 + 0x68dc) = 0x3f800000;
        *(undefined4 *)(iVar1 + 0x7564) = 0;
        *(undefined4 *)(iVar1 + 0x7568) = 0;
        *(undefined4 *)(iVar1 + 0x756c) = 0;
        *(undefined4 *)(iVar1 + 0x7684) = 1;
        *(undefined4 *)(iVar1 + 0x7570) = 0;
      }
    }
  }
  return;
}

