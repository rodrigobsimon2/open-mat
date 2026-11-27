// rea decompile_all
// name: FUN_83124f80
// address: 0x83124f80
// body: available
// range: 0x83124f80-0x8312513b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_83124f80(undefined8 param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  longlong lVar6;
  undefined4 local_60;
  undefined1 local_5c;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  int local_3c;
  undefined4 *local_38;
  
  iVar5 = FUN_82efc908();
  *(undefined4 *)(iVar5 + 0x4054) = *param_2;
  *(undefined4 *)(iVar5 + 0x405c) = param_2[1];
  iVar1 = param_2[3];
  *(int *)(iVar5 + 0x4060) = iVar1;
  uVar2 = param_2[2];
  local_60 = 0;
  *(undefined4 *)(iVar5 + 0x404c) = uVar2;
  uVar3 = param_2[4];
  local_5c = 0;
  *(undefined4 *)(iVar5 + 0x4050) = uVar3;
  if (iVar1 == 8) {
    func_0x83124b60(iVar5,uVar3,param_2[1],uVar2);
  }
  uVar4 = *(uint *)(iVar5 + 0x404c);
  if ((((DAT_8357498c == 0) || (*(int *)(DAT_8357498c + 4) <= (int)uVar4)) ||
      (*(uint *)(DAT_8357498c + 8) == 0)) || ((*(int *)(DAT_8357498c + 4) == 0 || ((int)uVar4 < 0)))
     ) {
    lVar6 = 0;
  }
  else {
    lVar6 = ((ulonglong)uVar4 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
  }
  FUN_82907890(&local_60,5,lVar6,*(undefined4 *)(iVar5 + 0x405c));
  local_50 = *(undefined4 *)(iVar5 + 0x405c);
  local_4c = *(undefined4 *)(iVar5 + 0x4050);
  local_48 = param_2[5];
  local_40 = 0xffffffff;
  local_44 = 0;
  local_3c = 0;
  local_38 = (undefined4 *)0x0;
  uVar4 = *(uint *)(iVar5 + 0x404c);
  if (*(uint *)(DAT_8357498c + 8) != 0) {
    if (((*(int *)(DAT_8357498c + 4) != 0) && (-1 < (int)uVar4)) &&
       ((int)uVar4 < *(int *)(DAT_8357498c + 4))) {
      lVar6 = ((ulonglong)uVar4 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
      goto LAB_831250b4;
    }
  }
  lVar6 = 0;
LAB_831250b4:
  local_44 = FUN_829076f8(local_50,lVar6);
  iVar1 = *(int *)(iVar5 + 0x404c);
  if ((((DAT_8357498c == 0) || (*(int *)(DAT_8357498c + 4) <= iVar1)) ||
      (*(int *)(DAT_8357498c + 8) == 0)) || ((*(int *)(DAT_8357498c + 4) == 0 || (iVar1 < 0)))) {
    local_3c = 0;
  }
  else {
    local_3c = iVar1 * 8 + *(int *)(DAT_8357498c + 8);
  }
  local_40 = param_2[6];
  local_38 = &local_60;
  func_0x83128d70(iVar5 + 0x20,&local_50);
  *(undefined4 *)(iVar5 + 0x4064) = 0;
  *(undefined4 *)(iVar5 + 0x10) = 1;
  return;
}

