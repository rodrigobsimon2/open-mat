// rea decompile_all
// name: entry
// address: 0x82be1c00
// body: available
// range: 0x82be1c00-0x82be1d5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0b811dc9ad92b7e742e9febfca7e669f092472fe70f7828d945dfd77e3d968e7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82be1d5c to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure7_probe/seeds.tsv (sha256 5b9e899c2743ae59d4713b56beffd0d3871eb25eb69445a9a8aeaa33abf00147: 1 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 0 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  float *pfVar4;
  longlong lVar5;
  longlong lVar6;
  float *pfVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  
  FUN_82efc8fc();
  iVar1 = FUN_82efd1b0();
  dVar8 = 1.7999999523162842;
  dVar9 = 1.399999976158142;
  lVar5 = 1;
  dVar10 = 0.10000000149011612;
  pfVar4 = (float *)(iVar1 + 0x1f8);
  dVar11 = 0.800000011920929;
  lVar3 = 0x1f;
  dVar12 = 0.5;
  dVar13 = 0.0;
  iVar1 = iRam83574a58;
  do {
    if ((iVar1 != 0) && (iVar2 = func_0x82be13b8(iVar1,lVar5,0), iVar2 != 0)) {
      lVar6 = 0;
      pfVar7 = pfVar4;
      do {
        iVar1 = func_0x82be13b8(iVar1,lVar5,lVar6);
        if (iVar1 == 0) {
          pfVar7[-1] = (float)dVar13;
          *pfVar7 = (float)dVar13;
          pfVar7[1] = (float)dVar12;
          pfVar7[2] = (float)dVar11;
          pfVar7[3] = (float)dVar10;
          pfVar7[4] = (float)dVar9;
          pfVar7[5] = (float)dVar8;
          pfVar7[6] = (float)dVar13;
          pfVar7[7] = (float)dVar13;
          pfVar7[8] = (float)dVar13;
          pfVar7[9] = (float)dVar13;
          pfVar7[10] = (float)dVar13;
        }
        else {
          pfVar7[-1] = *(float *)(iVar1 + 4);
          *pfVar7 = *(float *)(iVar1 + 8);
          pfVar7[1] = *(float *)(iVar1 + 0xc);
          pfVar7[2] = *(float *)(iVar1 + 0x10);
          pfVar7[3] = *(float *)(iVar1 + 0x14);
          pfVar7[4] = *(float *)(iVar1 + 0x18);
          pfVar7[5] = *(float *)(iVar1 + 0x1c);
          pfVar7[6] = *(float *)(iVar1 + 0x20);
          pfVar7[7] = *(float *)(iVar1 + 0x24);
          pfVar7[8] = *(float *)(iVar1 + 0x28);
          pfVar7[9] = *(float *)(iVar1 + 0x2c);
          pfVar7[10] = *(float *)(iVar1 + 0x30);
        }
        lVar6 = lVar6 + 1;
        pfVar7 = pfVar7 + 0xe;
        iVar1 = iRam83574a58;
      } while ((int)lVar6 < 0xd);
    }
    lVar3 = lVar3 + -1;
    pfVar4 = pfVar4 + 0xb6;
    lVar5 = lVar5 + 1;
  } while (lVar3 != 0);
  FUN_82efd1fc();
  FUN_82efc94c();
  return;
}

