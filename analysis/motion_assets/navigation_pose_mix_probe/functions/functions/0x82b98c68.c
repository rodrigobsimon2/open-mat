// rea decompile_all
// name: entry
// address: 0x82b98c68
// body: available
// range: 0x82b98c68-0x82b98d17 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 232e1261e6283b4507afb924d72ce0628293b257ea37a7ad58578f3f1f3fef5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_pose_mix_probe/seeds.tsv (sha256 e0b84cfdbfcbc15831360c6986e0703fbdf7ada3a1a1cc00cb1c618ca9a7301c: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(int param_1,longlong param_2,int param_3)

{
  int iVar1;
  int iVar2;
  ulonglong uVar3;
  int iVar4;
  
  iVar2 = (int)param_2;
  if (((iRam8333a548 == -1) || (iRam8333a548 == *(int *)(param_1 + 0x664))) &&
     (uVar3 = param_2 - 8, (uVar3 & 0xffffffff) < 4)) {
    iVar4 = iRam8333a558;
    if ((((int)uVar3 != 0) && (iVar4 = iRam8333a550, param_2 != 9)) &&
       (iVar4 = iRam8333a554, uVar3 == 2)) {
      iVar4 = iRam8333a54c;
    }
    if (-1 < iVar4) {
      param_3 = iVar4;
    }
  }
  iVar1 = (iVar2 + 0x177d) * 4;
  iVar4 = *(int *)(iVar1 + param_1);
  *(int *)(iVar1 + param_1) = param_3;
  *(int *)((iVar2 + 0x178d) * 4 + param_1) = *(int *)(param_1 + 0x6ec0) + param_3 * 0x38;
  if (param_3 != iVar4) {
    if (iVar2 == 0xb) {
      *(undefined4 *)(param_1 + 0x5ee0) = 0x3dcccccd;
      return;
    }
    return;
  }
  return;
}

