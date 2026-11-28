// rea decompile_all
// name: entry
// address: 0x8222b7b8
// body: available
// range: 0x8222b7b8-0x8222b9b3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void entry(void)

{
  bool bVar1;
  int iVar2;
  byte bVar5;
  undefined8 uVar3;
  int iVar4;
  char *pcVar6;
  char acStack_b0 [176];
  
  iVar2 = DAT_8344ac7c;
  if (DAT_8344ac7c == 0) {
    return;
  }
  bVar5 = func_0x82ee8980(DAT_83574a00);
  iVar4 = iRam8335e8a4;
  if (bVar5 < 0xb) {
    if (bVar5 == 10) {
      if (iRam8335d4a0 != 0) {
        func_0x82b6df18(iVar2,4,0xffffffff82001058);
        func_0x82b6df18(iVar2,5,0xffffffff8200103c);
        uVar3 = 6;
        pcVar6 = "giwy/giwy_gameplan.bin";
        goto LAB_8222b900;
      }
    }
    else if (bVar5 == 7) {
      if (*(int *)(iRam8335d5b0 + 4) == 1) {
        uVar3 = 2;
        pcVar6 = "giwy/giwy_title_defense.bin";
        goto LAB_8222b900;
      }
    }
    else if (((bVar5 == 9) && (iRam8335e8a4 != 0)) && (iRam8335e8a8 != 0)) {
      uVar3 = func_0x82345a58();
      if (((int)uVar3 == 0) || ((int)uVar3 == 1)) {
        iVar4 = func_0x82344b68(iVar4);
        func_0x827a0878(acStack_b0,0x80,0xffffffff8200108c,*(undefined4 *)(iVar4 + 0x38),uVar3);
        pcVar6 = acStack_b0;
        uVar3 = 1;
        goto LAB_8222b900;
      }
    }
  }
  else if ((bVar5 == 0x1e) && (_DAT_83574900 == 0xe)) {
    uVar3 = 0xc;
    pcVar6 = "giwy/giwy_script.bin";
LAB_8222b900:
    func_0x82b6df18(iVar2,uVar3,pcVar6);
  }
  iVar4 = func_0x82ecf7c0();
  if ((iVar4 != 0) || (iRam8335d4a0 != 0)) {
    func_0x82b6df18(iVar2,0xb,0xffffffff82000ff0);
  }
  if (bVar5 != 9) {
    func_0x82b6df18(iVar2,9,0xffffffff82000fd4);
  }
  if (bVar5 < 0x12) {
    if (0xf < bVar5) goto LAB_8222b984;
    bVar1 = bVar5 == 9;
  }
  else {
    bVar1 = bVar5 == 0x1e;
  }
  if (!bVar1) {
    func_0x82b6df18(iVar2,10,0xffffffff82000fb4);
  }
LAB_8222b984:
  func_0x82b6df18(iVar2,8,0xffffffff82000fa0);
  func_0x82b6df18(iVar2,0xd,0xffffffff82000f88);
  return;
}

