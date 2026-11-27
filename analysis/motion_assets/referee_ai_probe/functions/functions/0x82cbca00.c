// rea decompile_all
// name: FUN_82cbca00
// address: 0x82cbca00
// body: available
// range: 0x82cbca00-0x82cbcbd3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cbca00(void)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  double dVar7;
  
  iVar5 = FUN_82efc90c();
  iVar2 = *(int *)(iVar5 + 0x7518);
  uVar3 = *(uint *)(iVar5 + 0x7754);
  iVar4 = *(int *)(iVar5 + 0x751c);
  if (uVar3 == 0) {
    dVar7 = (double)func_0x82cbbf40(iVar5,*(undefined8 *)(iVar2 + 0x50),
                                    *(undefined8 *)(iVar2 + 0x58),*(undefined8 *)(iVar4 + 0x50),
                                    *(undefined8 *)(iVar4 + 0x58));
    if (dVar7 <= 200.0) {
      if (((iVar2 != -0x563e) && (*(short *)(iVar2 + 0x5642) == 1)) && (iVar4 != -0x563e)) {
        bVar1 = *(short *)(iVar4 + 0x5642) == 1;
        goto LAB_82cbcbac;
      }
      goto LAB_82cbcbc4;
    }
LAB_82cbcbb0:
    *(int *)(iVar5 + 0x7554) = *(int *)(iVar5 + 0x7554) + 1;
  }
  else {
    if (uVar3 == 1) {
      if ((((iVar2 != -0x563e) &&
           ((*(short *)(iVar2 + 0x5640) == 8 || (*(short *)(iVar2 + 0x5640) == 9)))) ||
          ((iVar4 != -0x563e &&
           ((*(short *)(iVar4 + 0x5640) == 8 || (*(short *)(iVar4 + 0x5640) == 9)))))) &&
         (((iVar2 != -0x563e &&
           (((*(short *)(iVar2 + 0x5648) == 600 && (iVar4 != -0x563e)) &&
            (*(short *)(iVar4 + 0x5648) == 600)))) &&
          (cVar6 = func_0x82904660(iVar2 + 0x59d4), cVar6 == '\0')))) {
        cVar6 = func_0x82904660((ulonglong)*(uint *)(iVar5 + 0x751c) + 0x59d4);
        bVar1 = cVar6 == '\0';
        goto LAB_82cbcbac;
      }
    }
    else if ((uVar3 < 3) &&
            ((((iVar2 != -0x563e &&
               ((*(short *)(iVar2 + 0x5640) == 6 || (*(short *)(iVar2 + 0x5640) == 7)))) ||
              ((iVar4 != -0x563e &&
               ((*(short *)(iVar4 + 0x5640) == 6 || (*(short *)(iVar4 + 0x5640) == 7)))))) &&
             ((iVar2 != -0x563e &&
              ((((*(short *)(iVar2 + 0x5646) == 500 && (iVar4 != -0x563e)) &&
                (*(short *)(iVar4 + 0x5646) == 500)) &&
               (cVar6 = func_0x82904660(iVar2 + 0x59d4), cVar6 == '\0')))))))) {
      cVar6 = func_0x82904660((ulonglong)*(uint *)(iVar5 + 0x751c) + 0x59d4);
      bVar1 = cVar6 == '\0';
LAB_82cbcbac:
      if (bVar1) goto LAB_82cbcbb0;
    }
LAB_82cbcbc4:
    *(undefined4 *)(iVar5 + 0x7554) = 0;
  }
  return;
}

