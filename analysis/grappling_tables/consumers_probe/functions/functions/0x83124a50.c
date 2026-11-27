// rea decompile_all
// name: FUN_83124a50
// address: 0x83124a50
// body: available
// range: 0x83124a50-0x83124b5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_83124a50(int param_1,undefined4 param_2,int param_3,undefined4 param_4,int param_5,
                 int param_6)

{
  bool bVar1;
  int iVar2;
  undefined3 uVar3;
  undefined4 uVar4;
  undefined3 *puVar5;
  undefined4 local_10;
  
  *(undefined4 *)(param_1 + 0x4038) = param_2;
  *(int *)(param_1 + 0x4034) = param_5;
  *(undefined4 *)(param_1 + 0x4030) = param_4;
  *(int *)(param_1 + 0x4048) = param_3;
  *(undefined4 *)(param_1 + 0x4040) = 0;
  *(undefined4 *)(param_1 + 0x10) = 2;
  iVar2 = *(int *)((param_5 + 2) * 4 + param_3);
  if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) || (iVar2 < 0)) ||
     (*(int *)(DAT_8357498c + 4) <= iVar2)) {
    puVar5 = (undefined3 *)0x0;
  }
  else {
    puVar5 = (undefined3 *)(iVar2 * 8 + *(int *)(DAT_8357498c + 8));
  }
  uVar3 = *puVar5;
  local_10 = CONCAT31(uVar3,(param_6 != 0) + '0');
  uVar4 = local_10;
  local_10._0_1_ = (char)((uint3)uVar3 >> 0x10);
  bVar1 = local_10._0_1_ == 'M';
  local_10 = uVar4;
  if (((bVar1) && (local_10._1_1_ = (char)((uint3)uVar3 >> 8), bVar1 = local_10._1_1_ == '1', bVar1)
      ) && (local_10._2_1_ = (char)uVar3, bVar1 = local_10._2_1_ == '5', bVar1)) {
    local_10 = CONCAT31(uVar3,0x30);
  }
  if (DAT_8344ad8c != 0) {
    func_0x82bc9118(DAT_8344ad8c,local_10);
  }
  return;
}

