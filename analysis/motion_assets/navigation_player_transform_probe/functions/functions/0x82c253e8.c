// rea decompile_all
// name: FUN_82c253e8
// address: 0x82c253e8
// body: available
// range: 0x82c253e8-0x82c255d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cb09a7b6ca18cab77f522e465fb84b8fff331e64d64777d91c399f0ab4b2901d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_player_transform_probe/seeds.tsv (sha256 e1e569c5f61999cd45e2776c351f24417eb5fa2e00834272af8ecd92f1817e27: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82c255b4) */

void FUN_82c253e8(double param_1,int *param_2)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  if (DAT_8333a140 == 0) {
    if (param_2[0x39] == 0) {
      (**(code **)(*param_2 + 0x20))();
    }
    if (param_2[0x3a] != 0) {
      param_1 = (double)(float)param_2[0x3b];
    }
    param_2[0x133] = (int)(float)param_1;
    func_0x8223e380(param_1,param_2);
    func_0x82c1f3a8(param_2);
    func_0x82c1f550(param_2);
    if (param_2[0x11] != 0) {
      if (param_2[0x131] == 0x10) {
        iVar3 = ((uint)LZCOUNT(*(undefined4 *)(*(int *)(param_2[8] + 0x130) + 0x6c38)) >> 5 ^ 1) + 1
        ;
      }
      else {
        iVar3 = 2;
      }
      iVar5 = param_2[8];
      iVar4 = *(int *)(iVar5 + 200);
      fVar1 = *(float *)(*(int *)(iVar5 + 0x130) + 0x120);
      if ((iVar4 < 0) || (*(int *)(iVar5 + 0xbc) <= iVar4)) {
        iVar5 = 0;
      }
      else {
        iVar5 = *(int *)(iVar5 + 0xb8) + iVar4 * 0x50;
      }
      iVar4 = iVar4 * 0x50;
      iVar2 = iVar4 + param_2[0x14];
      if (((*(uint *)(iVar2 + 0x40) & 2) != 0) &&
         (*(float *)(iVar2 + 0x14) =
               (*(float *)(iVar2 + 0x14) - *(float *)(iVar5 + 0x14)) * fVar1 +
               *(float *)(iVar5 + 0x14), iVar3 != 2)) {
        *(float *)(iVar4 + param_2[0x14] + 0x10) = fVar1 * *(float *)(iVar4 + param_2[0x14] + 0x10);
        *(float *)(iVar4 + param_2[0x14] + 0x18) = fVar1 * *(float *)(iVar4 + param_2[0x14] + 0x18);
      }
    }
    if ((param_2[0x2f5] != -1) &&
       (fVar1 = (float)param_2[0x2f6], param_2[0x2f6] = (int)(float)(param_1 + (double)fVar1),
       32767.0 < (float)(param_1 + (double)fVar1))) {
      param_2[0x2f6] = 0x46fffe00;
    }
    param_2[0x33a] = param_2[0x33a] + 1;
  }
  return;
}

