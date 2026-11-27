// rea decompile_all
// name: FUN_829076f8
// address: 0x829076f8
// body: available
// range: 0x829076f8-0x8290788f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_829076f8(undefined8 param_1,ulonglong param_2)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  char *pcVar4;
  ulonglong uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint local_60 [24];
  
  uVar5 = FUN_82efc8f8();
  local_60[0] = 0;
  local_60[1] = 0;
  iVar7 = 0;
  local_60[2] = 0;
  local_60[3] = 0;
  iVar8 = 0;
  do {
    if ((-1 < iVar7) && (iVar7 < 10)) {
      piVar3 = *(int **)((int)local_60 + iVar8 + DAT_83574a08 + (0x17c - (int)local_60));
      if (piVar3 != (int *)0x0) {
        if (piVar3[0x3de] == 0) {
          uVar6 = (uint)LZCOUNT(piVar3[0x3dc] + -1) >> 5;
        }
        else {
          uVar6 = (**(code **)(*piVar3 + 0x180))(piVar3);
        }
        iVar2 = piVar3[0x3dd];
        *(uint *)((int)local_60 + iVar8) = uVar6;
        *(uint *)((int)local_60 + iVar8 + 8) = (uint)LZCOUNT(iVar2 + -1) >> 5;
      }
    }
    iVar8 = iVar8 + 4;
    iVar7 = iVar7 + 1;
  } while (iVar8 < 8);
  pcVar4 = (char *)param_2;
  if ((param_2 & 0xffffffff) == 0) {
LAB_82907828:
    if (pcVar4[7] != '\0') {
      if (*pcVar4 == 'A') goto LAB_829077e4;
      if (pcVar4[3] == '0') {
        return *(undefined4 *)((int)local_60 + (int)((uVar5 & 0xffffffff) << 2) + 8);
      }
      if (pcVar4[3] == '1') {
        return *(undefined4 *)((int)local_60 + ((uint)LZCOUNT((int)uVar5) >> 3 & 4) + 8);
      }
    }
  }
  else {
    cVar1 = pcVar4[5];
    if (cVar1 != '\x01') {
      if (cVar1 == '\0') goto LAB_829077e4;
      if (cVar1 != '\x02') goto LAB_82907828;
    }
    if (pcVar4[3] == '0') {
LAB_829077e4:
      return *(undefined4 *)((int)local_60 + (int)((uVar5 & 0xffffffff) << 2));
    }
    if (pcVar4[3] == '1') {
      return *(undefined4 *)((int)local_60 + ((uint)LZCOUNT((int)uVar5) >> 3 & 4));
    }
  }
  return 0;
}

