// rea decompile_all
// name: FUN_82cbf6c0
// address: 0x82cbf6c0
// body: available
// range: 0x82cbf6c0-0x82cbf81b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cbf6c0(void)

{
  float fVar1;
  int iVar2;
  undefined4 uVar3;
  double dVar4;
  ulonglong local_30;
  undefined8 local_28;
  
  iVar2 = FUN_82efc90c();
  if (*(int *)(iVar2 + 0x76e4) == 0) {
    uVar3 = FUN_82cbd678(iVar2,iVar2 + 0x76f0,*(undefined4 *)(iVar2 + 0x76e0));
    local_28 = *(undefined8 *)(iVar2 + 0x76f8);
    local_30 = *(ulonglong *)(iVar2 + 0x76f0) & 0xffffffff00000000;
    FUN_82cbde20(iVar2,&local_30,1);
    *(ulonglong *)(iVar2 + 0x7580) = local_30;
    *(undefined8 *)(iVar2 + 0x7588) = local_28;
    *(ulonglong *)(iVar2 + 0x76f0) = local_30;
    *(undefined8 *)(iVar2 + 0x76f8) = local_28;
    dVar4 = (double)func_0x8279e090(iVar2 + 0x76f0,iVar2 + 0x50);
    if ((double)*(float *)(iVar2 + 0x7700) <= dVar4) {
      fVar1 = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar2 + 0x7660);
      *(float *)(iVar2 + 0x7660) = fVar1;
      if (DAT_8333ab90 < fVar1) {
        *(undefined4 *)(iVar2 + 0x7664) = 1;
      }
      if (*(int *)(iVar2 + 0x7664) == 0) {
        dVar4 = (double)FUN_82cb7a50(iVar2);
        *(undefined4 *)(iVar2 + 0x7524) = *(undefined4 *)(iVar2 + 0x7520);
        *(float *)(iVar2 + 0x7520) = (float)dVar4;
        return 0;
      }
    }
    else {
      *(uint *)(iVar2 + 0x7668) = (uint)LZCOUNT(uVar3) >> 5;
    }
    *(undefined4 *)(iVar2 + 0x74dc) = 9;
    if (*(int *)(iVar2 + 0x76e0) == 0xf) {
      *(undefined4 *)(iVar2 + 0x770c) = 0;
    }
    *(undefined4 *)(iVar2 + 0x7524) = *(undefined4 *)(iVar2 + 0x7520);
    *(undefined4 *)(iVar2 + 0x7520) = 0xc2c80000;
    FUN_82cb9f10(iVar2,1);
  }
  return 0;
}

