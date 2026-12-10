// rea decompile_all
// name: FUN_822c1e08
// address: 0x822c1e08
// body: available
// range: 0x822c1e08-0x822c2183 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6d72d855cd4293c21836daa270cbe807907e5e873e81f890e5cc9e8156048c83
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony6_probe/seeds.tsv (sha256 7e7896bb7aeb9a98731b49ec2149e5ea2b3f4dbd9ebab2e1fe0bef52c58baaa3: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_822c1e08(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  double dVar6;
  double dVar7;
  uint local_6c;
  
  iVar1 = FUN_82efc8f8();
  iVar5 = -1;
  uVar2 = func_0x82ecf7e8(0x16,0);
  if (uVar2 % 100 < (*(uint *)(iVar1 + 0x1c) & 0x7f)) {
    uVar2 = *(uint *)(iVar1 + 0x14);
  }
  else {
    uVar2 = *(uint *)(iVar1 + 0x10) >> 0x12;
  }
  if ((uVar2 & 0xf) < 5) {
    uVar3 = func_0x82ecf7e8(0x16,0);
    if (uVar3 % 100 < (*(uint *)(iVar1 + 0x58) & 0x7f)) {
      local_6c = *(uint *)(iVar1 + 0x50);
    }
    else {
      local_6c = *(uint *)(iVar1 + 0x4c) >> 0x12;
    }
    local_6c = local_6c & 0xf;
    if (4 < local_6c) {
      iVar5 = 1;
    }
    goto LAB_822c1f60;
  }
  iVar5 = 0;
  local_6c = *(uint *)(iVar1 + 0x50) & 0xf;
  if (local_6c < 5) {
    if ((*(uint *)(iVar1 + 0x4c) & 0x3c0000) < 0x140000) {
      uVar3 = func_0x82ecf7e8(0x16,0);
      if (uVar3 % 100 < (*(uint *)(iVar1 + 0x58) & 0x7f)) {
        local_6c = *(uint *)(iVar1 + 0x50) & 0xf;
        goto LAB_822c1f60;
      }
    }
    else if (local_6c < 5) goto LAB_822c1f60;
  }
  local_6c = *(uint *)(iVar1 + 0x4c) >> 0x12 & 0xf;
LAB_822c1f60:
  iVar4 = *(int *)(iVar1 + 0x9c);
  dVar7 = 180.0;
  if ((iVar4 < 0x4b0) || (0x4d7 < iVar4)) {
    dVar6 = (double)func_0x82bcc880(DAT_83574a7c);
  }
  else {
    uVar3 = iVar4 - 0x4b0;
    dVar6 = dVar7;
    if (((-1 < (int)uVar3) && (uVar3 < 0x28)) && (*(char *)(DAT_83577444 + uVar3 + 0x40) == '\0')) {
      dVar6 = (double)(*(float *)(uVar3 * 0x22a0 + DAT_83577444 + 0x1f8) * 185.0);
    }
  }
  iVar1 = *(int *)(iVar1 + 0xa0);
  if ((iVar1 < 0x4b0) || (0x4d7 < iVar1)) {
    dVar7 = (double)func_0x82bcc880(DAT_83574a7c);
  }
  else {
    uVar3 = iVar1 - 0x4b0;
    if (((-1 < (int)uVar3) && (uVar3 < 0x28)) && (*(char *)(DAT_83577444 + uVar3 + 0x40) == '\0')) {
      dVar7 = (double)(*(float *)(uVar3 * 0x22a0 + DAT_83577444 + 0x1f8) * 185.0);
    }
  }
  if (((iVar5 < 0) &&
      (iVar1 = (int)((float)(dVar6 - dVar7) * 0.2) * 4,
      uVar2 = 1 << ((uVar2 & 0xf) * 5 + local_6c & 0x3f),
      (*(uint *)(&DAT_8200f538 + iVar1) & uVar2) == 0)) &&
     ((*(uint *)(&DAT_8200f56c + iVar1) & uVar2) == 0)) {
    func_0x82ecf7e8(0x16,0);
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

