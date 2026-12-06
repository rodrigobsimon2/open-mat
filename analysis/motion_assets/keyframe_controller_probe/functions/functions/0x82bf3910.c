// rea decompile_all
// name: FUN_82bf3910
// address: 0x82bf3910
// body: available
// range: 0x82bf3910-0x82bf3a57 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bf3910(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int *piVar5;
  uint uVar6;
  int *piVar7;
  int iVar8;
  int *piVar9;
  longlong lVar10;
  
  piVar4 = (int *)FUN_82efc900();
  piVar7 = piVar4 + 0x89;
  lVar10 = 6;
  piVar9 = piVar4 + 0x88;
  do {
    piVar5 = piVar9;
    piVar5[1] = 0;
    lVar10 = lVar10 + -1;
    piVar9 = piVar5 + 1;
  } while (lVar10 != 0);
  *(undefined2 *)(piVar5 + 2) = 0;
  *(undefined1 *)((int)piVar5 + 10) = 0;
  FUN_82efca20(piVar4 + 0x90,0xff,0x6c);
  piVar9 = piVar4 + 1;
  lVar10 = 4;
  do {
    func_0x82bf3410(piVar7,piVar9);
    lVar10 = lVar10 + -1;
    piVar9 = piVar9 + 0x22;
  } while (lVar10 != 0);
  iVar8 = 0;
  piVar9 = piVar4 + 0xab;
  do {
    if (((-1 < iVar8) && (iVar8 < 0x1b)) &&
       (iVar2 = *(int *)((int)piVar9 + *piVar4 + (-0x198 - (int)piVar4)), iVar2 != -1)) {
      iVar1 = *(int *)(*piVar4 + 0xc);
      iVar2 = *(int *)(*(int *)(iVar1 + 0x20) + iVar2 * 4);
      if ((-1 < iVar2) && (iVar2 = *(int *)(iVar2 * 4 + *(int *)(iVar1 + 8)), iVar2 != 0)) {
        uVar6 = *(uint *)(iVar2 + 0x2c);
        uVar3 = uVar6 >> 0x1e & 1;
        iVar1 = *(int *)((-0x290 - (int)piVar4) + (int)piVar9 + (int)piVar7);
        if (*(char *)((int)piVar7 + iVar8) == '\0') {
          if (uVar3 == 0) goto LAB_82bf3a0c;
LAB_82bf3a24:
          uVar6 = uVar6 & 0xbfffffff;
        }
        else {
          if (uVar3 != 0) {
LAB_82bf3a0c:
            if (iVar1 == *piVar9) goto LAB_82bf3a40;
          }
          if (*(char *)((int)piVar7 + iVar8) == '\0') goto LAB_82bf3a24;
          uVar6 = uVar6 | 0x40000000;
        }
        *(uint *)(iVar2 + 0x2c) = uVar6;
        *piVar9 = iVar1;
        func_0x8259a468(*(undefined4 *)(iVar2 + 8),iVar2,0,1);
      }
    }
LAB_82bf3a40:
    iVar8 = iVar8 + 1;
    piVar9 = piVar9 + 1;
    if (0x1a < iVar8) {
      return;
    }
  } while( true );
}

