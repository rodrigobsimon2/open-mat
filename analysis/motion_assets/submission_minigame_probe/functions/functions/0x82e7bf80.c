// rea decompile_all
// name: FUN_82e7bf80
// address: 0x82e7bf80
// body: available
// range: 0x82e7bf80-0x82e7c3f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 681294ed3f6a79f7ff3c7bb5e395d5f4217630a6c8e367528cca2b6a5cafe2c3
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e7c3f4 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_minigame_probe/seeds.tsv (sha256 7bbb13b22fa1bd96b9b75c6f1125c9d2ba8c10dd9418b042ec02c667af2075bc: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e7bf80(void)

{
  int iVar1;
  
  iVar1 = FUN_82efc8d0();
  if ((DAT_8353ffb8 & 1) == 0) {
    DAT_833389d4 = *(undefined4 *)(iVar1 + 4);
    DAT_8353ffb8 = DAT_8353ffb8 | 1;
    DAT_833389d8 = *(undefined4 *)(iVar1 + 8);
    DAT_833389dc = 1000;
    DAT_833389e0 = 0x36;
    DAT_833389e4 = *(undefined4 *)(iVar1 + 0x14);
    DAT_833389e8 = 1;
    DAT_833389ec = 0x96;
    DAT_83338a30 = 0;
    DAT_833389f0 = 300;
    DAT_833389f4 = 1;
    DAT_833389f8 = 0x46;
    DAT_83338a34 = 6;
    DAT_833389fc = 8;
    DAT_83338a00 = 0x78;
    DAT_83338a04 = 0;
    DAT_83338a08 = 1;
    DAT_83338a0c = 0;
    DAT_83338a10 = 0;
    DAT_83338a14 = 0;
    DAT_83338a18 = 0;
    DAT_83338a1c = 0;
    DAT_83338a20 = 0;
    DAT_83338a24 = 1;
    DAT_83338a28 = 0xc;
    DAT_83338a2c = 0;
    DAT_83338a38 = 10;
    DAT_83338a40 = 0x1e;
    DAT_83338a44 = 0x32;
    DAT_83338a3c = 0x14;
    DAT_83338a48 = *(undefined4 *)(iVar1 + 0x14);
    DAT_83338a4c = 1;
    DAT_83338a5c = 4;
    DAT_83338a60 = 0x5a;
    DAT_83338a64 = 100;
    DAT_83338a68 = 6;
    DAT_83338a6c = 0xfffffc19;
    DAT_83338a70 = 0x46;
    DAT_83338a74 = 400;
    DAT_83338a78 = 0x28;
    DAT_83338a80 = 1;
    DAT_83338a58 = 0;
    DAT_83338a7c = 0;
    DAT_83338a50 = 0;
    DAT_83338a54 = 0;
    DAT_83338a84 = 1;
    DAT_83338a88 = 5;
    DAT_83338a8c = 0;
    FUN_82efca20(0xffffffff83338a8d,0,0x1ff,0x32,0,0);
    DAT_83338c8c = 0;
    FUN_82efca20(0xffffffff83338c8d,0,0x1ff);
    DAT_83338e8c = 0;
    FUN_82efca20(0xffffffff83338e8d,0,0x1ff);
    DAT_833390a4 = 0;
    DAT_833390a8 = 0;
    DAT_833390ac = 0;
    DAT_8333908c = 0;
    DAT_83339090 = 0;
    DAT_83339094 = 0;
    DAT_833390b4 = 1;
    DAT_833390b8 = 0x200;
    DAT_83339098 = 0;
    DAT_8333909c = 0;
    DAT_833390a0 = 0;
    DAT_833390b0 = 0x32365056;
    DAT_833390bc = *(undefined4 *)(iVar1 + 4);
    DAT_833390c0 = *(undefined4 *)(iVar1 + 8);
    DAT_833390c4 = 2000;
    DAT_833390c8 = 0x28;
    DAT_833390cc = *(undefined4 *)(iVar1 + 0x14);
    DAT_833390f8 = 0;
    DAT_833390d4 = 0x78;
    DAT_833390d8 = 0x50;
    DAT_833390e0 = 0x46;
    DAT_833390ec = 1;
    DAT_833390d0 = 1;
    DAT_833390dc = 1;
    DAT_833390e4 = 8;
    DAT_833390e8 = 0x78;
    DAT_833390f0 = 1;
    DAT_833390f4 = 1;
    DAT_8333910c = 0xfffffc19;
    DAT_83339110 = 0xc;
    DAT_833390fc = 0;
    DAT_8333911c = 6;
    DAT_83339100 = 0;
    DAT_83339120 = 6;
    DAT_83339128 = 0x14;
    DAT_83339124 = 0x14;
    DAT_8333912c = 0x23;
    DAT_83339104 = 0;
    DAT_83339108 = 0;
    DAT_83339118 = 0;
    DAT_83339114 = 0;
    DAT_83339130 = *(undefined4 *)(iVar1 + 0x14);
    DAT_83339134 = 1;
    DAT_83339138 = 0;
    DAT_8333913c = 0;
    DAT_83339140 = 0;
    DAT_83339144 = 4;
    DAT_83339148 = 0x55;
    DAT_8333914c = 0x7d;
    DAT_83339150 = 6;
    DAT_83339154 = 0xfffffc19;
    DAT_83339158 = 0x46;
    DAT_8333915c = 400;
    DAT_83339160 = 0x28;
    DAT_83339164 = 0;
    DAT_83339168 = 1;
    DAT_8333916c = 1;
    DAT_83339170 = 0;
    DAT_83339174 = 0;
    FUN_82efca20(0xffffffff83339175,0,0x1ff,4,0,0,0);
    DAT_83339374 = 0;
    FUN_82efca20(0xffffffff83339375,0,0x1ff);
    DAT_83339574 = 0;
    FUN_82efca20(0xffffffff83339575,0,0x1ff);
    DAT_83339774 = 0;
    DAT_83339778 = 0;
    DAT_8333977c = 0;
    DAT_83339780 = 0;
    DAT_83339784 = 0;
    DAT_83339788 = 0;
    DAT_8333978c = 0;
    DAT_83339790 = 0;
    DAT_83339794 = 0;
  }
  FUN_82efcac0(iVar1 + 0x74,(ulonglong)*(uint *)(iVar1 + 0x10) * 0x6e8 + -0x7ccc7638,0x6e8);
  FUN_82efc920();
  return;
}

