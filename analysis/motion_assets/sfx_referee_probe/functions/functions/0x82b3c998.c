// rea decompile_all
// name: FUN_82b3c998
// address: 0x82b3c998
// body: available
// range: 0x82b3c998-0x82b3cbb7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b3c998(undefined8 param_1,ulonglong param_2)

{
  uint uVar1;
  int iVar3;
  int iVar4;
  undefined8 uVar2;
  char cVar5;
  int iVar6;
  longlong lVar7;
  uint *puVar8;
  
  iVar3 = FUN_82efc900();
  if ((((-1 < DAT_835748f4) && (DAT_835748f4 < 0x14)) && (DAT_83574928 != 7)) &&
     (iVar4 = func_0x82cce0f8(iVar3 + 0x80,0x28), iVar4 != 0)) {
    lVar7 = 0;
    puVar8 = (uint *)(iVar3 + 0x378);
    uVar1 = *(uint *)(DAT_83574a08 + 0x2dc);
    do {
      if ((uVar1 == puVar8[-1]) && ((param_2 & 0xffffffff) == (ulonglong)*puVar8)) {
        uVar2 = func_0x82babc18();
        FUN_82bace70(uVar2,lVar7,1,0);
      }
      lVar7 = lVar7 + 1;
      puVar8 = puVar8 + 2;
    } while ((int)lVar7 < 2);
  }
  iVar6 = iVar3 + 0x80;
  cVar5 = func_0x82cce0e8(iVar6,4);
  iVar4 = FUN_827d6698(0xfffffffff10fc489);
  if (iVar4 == 0) {
    return;
  }
  if (cVar5 == -1) {
    return;
  }
  func_0x82c398f8(iVar3,cVar5);
  iVar3 = func_0x82cce0f8(iVar6,0x19);
  iVar4 = func_0x82cce0f8(iVar6,0x1a);
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    if ((iVar3 == 0) && (iVar4 == 0)) {
      uVar2 = 0xffffffff84409554;
    }
    else if (((cVar5 == '\x01') && (iVar4 == 0)) || ((cVar5 == '\0' && (iVar3 == 0)))) {
      uVar2 = 0x1c7998f2;
    }
    else {
      uVar2 = 0xffffffffbe89dafa;
    }
  }
  else if ((iVar3 == 0) && (iVar4 == 0)) {
    uVar2 = 0x14077ce3;
  }
  else if (((cVar5 == '\x01') && (iVar4 == 0)) || ((cVar5 == '\0' && (iVar3 == 0)))) {
    uVar2 = 0x51a4ac71;
  }
  else {
    uVar2 = 0x305fdbb9;
  }
  FUN_827d7440(*(undefined4 *)(DAT_833dfa84 + 0x48),uVar2,0xf0);
  if (cVar5 == '\0') {
    uVar2 = 0x19;
  }
  else {
    if (cVar5 != '\x01') goto LAB_82b3cba0;
    uVar2 = 0x1a;
  }
  func_0x82cce190(iVar6,uVar2,1);
LAB_82b3cba0:
  func_0x82cce168(iVar6,4,0xffffffffffffffff);
  return;
}

