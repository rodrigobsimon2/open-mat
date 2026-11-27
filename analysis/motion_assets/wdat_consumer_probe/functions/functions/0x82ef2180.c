// rea decompile_all
// name: FUN_82ef2180
// address: 0x82ef2180
// body: available
// range: 0x82ef2180-0x82ef22f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef2180(undefined8 param_1,char *param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int *piVar4;
  longlong lVar3;
  int iVar5;
  uint uVar6;
  
  piVar4 = (int *)FUN_82efc900();
  iVar1 = piVar4[1];
  if (iVar1 == *piVar4) {
    if (iVar1 == 0) {
      uVar6 = 0x10;
    }
    else {
      uVar6 = iVar1 + 0x10;
    }
    piVar4[1] = uVar6;
    iVar1 = piVar4[2];
    iVar2 = piVar4[3];
    lVar3 = ((ulonglong)uVar6 & 0x1fffffff) << 3;
    if (0x1fffffff < (ulonglong)uVar6) {
      lVar3 = -1;
    }
    iVar5 = func_0x827a9df0(lVar3);
    piVar4[2] = iVar5;
    lVar3 = ((ulonglong)(uint)piVar4[1] & 0x3fffffff) << 2;
    if (0x3fffffff < (uint)piVar4[1]) {
      lVar3 = -1;
    }
    iVar5 = func_0x827a9df0(lVar3);
    piVar4[3] = iVar5;
    if (0 < *piVar4) {
      FUN_82efcac0(piVar4[2],iVar1,*piVar4 << 3);
      FUN_82efcac0(piVar4[3],iVar2,*piVar4 << 2);
      if (iVar1 != 0) {
        func_0x8279dfd0(iVar1,2);
      }
      if (iVar2 != 0) {
        func_0x8279dfd0(iVar2,2);
      }
    }
  }
  *(longlong *)(*piVar4 * 8 + piVar4[2]) =
       (((((longlong)*param_2 << 8 | (longlong)param_2[1]) << 8 | (longlong)param_2[2]) << 8 |
        (longlong)param_2[3]) << 8 | (longlong)param_2[4]) << 8 | (longlong)param_2[5];
  *(undefined4 *)(*piVar4 * 4 + piVar4[3]) = param_3;
  *piVar4 = *piVar4 + 1;
  return;
}

