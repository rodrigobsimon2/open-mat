// rea decompile_all
// name: FUN_82d4f800
// address: 0x82d4f800
// body: available
// range: 0x82d4f800-0x82d4f943 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 201db6aba16643c94bcfba3be3db7e63d1b26e78c7ff87a06b73b1676c31e01c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure6_probe/seeds.tsv (sha256 2b68eec111438a1e559b43eaea7b1b6f168fb0f96a2d825a22a18574ba5c1339: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d4f800(void)

{
  uint uVar1;
  bool bVar2;
  int iVar3;
  uint *puVar4;
  longlong lVar5;
  int *piVar6;
  double dVar7;
  double dVar8;
  undefined1 auStack_580 [16];
  undefined1 auStack_570 [1296];
  undefined4 local_60;
  
  iVar3 = FUN_82efc8f8();
  uVar1 = *(uint *)(iVar3 + 0xbb4);
  func_0x82b57278(auStack_580);
  local_60 = 0;
  func_0x82b57278(auStack_580);
  FUN_82efcac0(auStack_580,(ulonglong)*(uint *)(iVar3 + 0x6ee4) + 0x10c0,0x530);
  lVar5 = 0;
  puVar4 = (uint *)(iVar3 + 0x6eec);
  piVar6 = (int *)(iVar3 + 0x56b4);
  dVar8 = 0.0;
  do {
    if (piVar6[1] == 1) {
      if ((DAT_8335645c & 1) == 0) {
        DAT_83356458 = -1;
        DAT_8335645c = DAT_8335645c | 1;
      }
      if (*piVar6 == DAT_83356458) goto LAB_82d4f8ac;
LAB_82d4f8d8:
      bVar2 = true;
    }
    else {
LAB_82d4f8ac:
      if (((piVar6[1] == 2) && (*piVar6 != -1)) || ((piVar6[1] == 3 && (*piVar6 != 0))))
      goto LAB_82d4f8d8;
      bVar2 = false;
    }
    if ((bVar2) && (dVar7 = (double)func_0x82b98d58(iVar3,lVar5), dVar8 < dVar7)) {
      func_0x82d4f4b8(auStack_580,(ulonglong)*puVar4 + 0x10c0);
    }
    lVar5 = lVar5 + 1;
    puVar4 = puVar4 + 1;
    piVar6 = piVar6 + 0x14;
    if (0xf < (int)lVar5) {
      FUN_82efcac0((ulonglong)uVar1 + 0xc4a0,auStack_570,0x510);
      return;
    }
  } while( true );
}

