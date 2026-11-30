// rea decompile_all
// name: FUN_82cbe808
// address: 0x82cbe808
// body: available
// range: 0x82cbe808-0x82cbe933 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: deb6270f9a8fabb44af109ee7162433fa9167b436133dbc9147f4fed4699be30
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cbe930 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/announce_place_probe/seeds.tsv (sha256 a162a8d62a0191a6bd8935a84f9326e021026bfd5540421e2c95d595b9b66354: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cbe808(undefined8 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  longlong lVar5;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54 [21];
  
  iVar3 = FUN_82efc904();
  if ((*(int *)(iVar3 + 0x74d4) != -1) &&
     (*(undefined4 *)(iVar3 + 0x74d4) = 0xffffffff, *(int *)(iVar3 + 0x74d8) != 0)) {
    *(undefined4 *)(iVar3 + 0x74d8) = 0;
    *(undefined4 *)(iVar3 + 0x68dc) = 0x3f800000;
    *(undefined4 *)(iVar3 + 0x7564) = 0;
    *(undefined4 *)(iVar3 + 0x7568) = 0;
    *(undefined4 *)(iVar3 + 0x756c) = 0;
    *(undefined4 *)(iVar3 + 0x7684) = 1;
    *(undefined4 *)(iVar3 + 0x7570) = 0;
  }
  if (param_2 != 0) {
    func_0x82c4fd70(*(undefined4 *)(iVar3 + 0x77d0),0xb);
    func_0x82b33760();
    func_0x82b39fb8();
    iVar2 = DAT_835329a0;
    if (DAT_835329a0 != 0) {
      local_5c = 0xffffffff;
      puVar4 = &local_58;
      local_58 = 0;
      lVar5 = 8;
      do {
        puVar4 = puVar4 + 1;
        *puVar4 = 0;
        lVar5 = lVar5 + -1;
      } while (lVar5 != 0);
      puVar4 = local_54;
      local_54[0] = 0xffffffff;
      local_60 = 0x2b;
      lVar5 = 7;
      do {
        puVar4 = puVar4 + 1;
        *puVar4 = 0;
        lVar5 = lVar5 + -1;
      } while (lVar5 != 0);
      iVar1 = *(int *)(iVar3 + 0x76ac);
      if (iVar1 == 1) {
        local_54[0] = 0;
      }
      else if (iVar1 == 2) {
        local_54[0] = 2;
      }
      else if (iVar1 == 3) {
        local_54[0] = 1;
      }
      func_0x82d53c70(iVar2,&local_60);
    }
  }
  *(undefined4 *)(iVar3 + 0x76a8) = 0;
  *(undefined4 *)(iVar3 + 0x76ac) = 0;
  *(undefined4 *)(iVar3 + 0x76a0) = 0;
  if (param_2 == 0) {
    *(undefined4 *)(iVar3 + 0x76a4) = 1;
  }
  FUN_82efc954();
  return;
}

