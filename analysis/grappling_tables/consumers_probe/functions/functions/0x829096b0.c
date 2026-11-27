// rea decompile_all
// name: FUN_829096b0
// address: 0x829096b0
// body: available
// range: 0x829096b0-0x829098ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829096b0(undefined8 param_1,int param_2,int param_3)

{
  bool bVar1;
  int iVar3;
  undefined8 uVar2;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  iVar3 = FUN_82efc8f4();
  uVar2 = func_0x82322688();
  bVar1 = false;
  iVar4 = func_0x82324658();
  iVar5 = func_0x82324620(uVar2);
  if (((iVar5 == 1) || (iVar5 == 4)) || (DAT_8344a150 != 0)) {
    DAT_8344a150 = 0;
  }
  else {
    if (iVar4 != 1) goto LAB_82909748;
    iVar5 = func_0x823246c8(uVar2);
    uVar6 = *(int *)(iVar3 + 0x18) + 1;
    *(uint *)(iVar3 + 0x18) = uVar6;
    if ((uVar6 < 0x1e) || (iVar5 == 0)) goto LAB_82909748;
  }
  bVar1 = true;
LAB_82909748:
  if (DAT_8344a154 != 0) {
    *(undefined4 *)(iVar3 + 0xc) = 1;
  }
  if (!bVar1) {
    if (DAT_83574a00 == 0) {
      return;
    }
    if (iVar4 != 0) {
      return;
    }
    *(undefined4 *)(iVar3 + 8) = 0;
    *(undefined4 *)(iVar3 + 4) = 1;
    *(undefined4 *)(iVar3 + 0xc) = 0;
    DAT_8344a150 = 0;
    DAT_8344a154 = 0;
    *(undefined4 *)(iVar3 + 0x18) = 0;
    iVar4 = func_0x82ee9608(DAT_83574a00);
    if (iVar4 == 0) {
      return;
    }
    *(undefined4 *)(iVar3 + 0x10) = 0;
    return;
  }
  if (param_2 == -0x5bc5c73d) {
    if (*(int *)(iVar3 + 0xc) != 0) {
      return;
    }
    if (param_3 == -0x49c4b67f) {
      if (*(int *)(iVar3 + 4) == 0) {
        return;
      }
      *(undefined4 *)(iVar3 + 8) = 1;
      *(undefined4 *)(iVar3 + 4) = 0;
      return;
    }
  }
  else {
    if (param_2 == -0x50f35a5) {
      iVar4 = *(int *)(iVar3 + 0xc);
      if (param_3 == -0x543fd9d) {
        if (iVar4 != 0) {
          return;
        }
        if (*(int *)(iVar3 + 4) == 0) {
          return;
        }
        *(undefined4 *)(iVar3 + 8) = 1;
        *(undefined4 *)(iVar3 + 4) = 0;
        return;
      }
    }
    else {
      if ((param_2 != -0x5509c20b) && (param_2 != -0x6c8f6e60)) {
        if (*(int *)(iVar3 + 0xc) != 0) {
          return;
        }
        if (*(int *)(iVar3 + 4) == 0) {
          return;
        }
        *(undefined4 *)(iVar3 + 8) = 1;
        *(undefined4 *)(iVar3 + 4) = 0;
        return;
      }
      iVar4 = *(int *)(iVar3 + 0xc);
    }
    if (iVar4 != 0) {
      return;
    }
  }
  *(undefined4 *)(iVar3 + 8) = 1;
  *(undefined4 *)(iVar3 + 4) = 0;
  return;
}

