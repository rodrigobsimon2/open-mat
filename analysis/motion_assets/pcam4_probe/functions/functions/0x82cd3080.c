// rea decompile_all
// name: FUN_82cd3080
// address: 0x82cd3080
// body: available
// range: 0x82cd3080-0x82cd3147 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f17ed084479d905892c20e2ccf421ca34ca8184ad59b4ac513f7d3b7085740f0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam4_probe/seeds.tsv (sha256 e6d2337e54b889657ccf4f53c3cd48b4f1cc0a7614952a5ac33df61b30c3fbd3: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cd3080(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = FUN_82efc908();
  iVar3 = func_0x82b7b3a8(DAT_83574a08,param_3);
  iVar4 = *(int *)(DAT_83574a08 + 0x310);
  iVar5 = (int)param_2;
  *(int *)(iVar2 + 0x230) = iVar5;
  *(undefined4 *)(iVar2 + 0x1f8) = 1;
  *(undefined4 *)(iVar2 + 0x234) = *(undefined4 *)(&DAT_8333a5f4 + iVar4 * 4);
  if ((-1 < iVar5) && (iVar5 < 10)) {
    piVar1 = *(int **)((int)((param_2 + 0x5fU & 0xffffffff) << 2) + DAT_83574a08);
    if (piVar1 != (int *)0x0) {
      iVar4 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x16b]);
      *(undefined8 *)(iVar2 + 0x210) = *(undefined8 *)(iVar4 + 0x30);
      *(undefined8 *)(iVar2 + 0x218) = *(undefined8 *)(iVar4 + 0x38);
    }
  }
  *(undefined8 *)(iVar2 + 0x220) = *(undefined8 *)(iVar3 + 0x300);
  *(undefined8 *)(iVar2 + 0x228) = *(undefined8 *)(iVar3 + 0x308);
  return;
}

