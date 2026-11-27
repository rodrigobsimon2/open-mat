// rea decompile_all
// name: FUN_82906bb0
// address: 0x82906bb0
// body: available
// range: 0x82906bb0-0x82906dc3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82906bb0(undefined8 param_1,undefined8 param_2,int param_3)

{
  int iVar1;
  undefined8 uVar2;
  int iVar3;
  undefined1 auStack_30 [48];
  
  uVar2 = FUN_82efc908();
  func_0x8279fe68(auStack_30,5,uVar2);
  iVar3 = func_0x827a0308(auStack_30,0xffffffff820f9fd0,3);
  iVar1 = (int)param_2;
  if ((iVar3 == 0) && (param_3 == 1)) {
    func_0x8279fe68(param_2,4,0xffffffff820f9fcc);
  }
  else {
    iVar3 = func_0x827a0308(auStack_30,0xffffffff820f9fcc,3);
    if ((iVar3 == 0) && (param_3 == 0)) {
      func_0x8279fe68(param_2,4,0xffffffff820f9fd0);
      *(undefined1 *)(iVar1 + 3) = 0x30;
      goto LAB_82906d78;
    }
    iVar3 = func_0x827a0308(auStack_30,0xffffffff820f9fc8,3);
    if ((iVar3 == 0) && (param_3 == 1)) {
      func_0x8279fe68(param_2,4,0xffffffff820f9fc4);
    }
    else {
      iVar3 = func_0x827a0308(auStack_30,0xffffffff820f9fc4,3);
      if ((iVar3 == 0) && (param_3 == 0)) {
        func_0x8279fe68(param_2,4,0xffffffff820f9fc8);
        *(undefined1 *)(iVar1 + 3) = 0x30;
        goto LAB_82906d78;
      }
      iVar3 = func_0x827a0308(auStack_30,0xffffffff820f9fc0,3);
      if ((iVar3 == 0) && (param_3 == 1)) {
        func_0x8279fe68(param_2,4,0xffffffff820f9fbc);
      }
      else {
        iVar3 = func_0x827a0308(auStack_30,0xffffffff820f9fc0,3);
        if ((iVar3 == 0) && (param_3 == 0)) {
          func_0x8279fe68(param_2,4,0xffffffff820f9fc0);
          *(undefined1 *)(iVar1 + 3) = 0x30;
          goto LAB_82906d78;
        }
        func_0x8279fe68(param_2,4,auStack_30);
        if (param_3 == 0) {
          *(undefined1 *)(iVar1 + 3) = 0x30;
          goto LAB_82906d78;
        }
        if (param_3 != 1) goto LAB_82906d78;
      }
    }
  }
  *(undefined1 *)(iVar1 + 3) = 0x31;
LAB_82906d78:
  iVar3 = func_0x827a0308(auStack_30,0xffffffff820f9fd8,3);
  if ((iVar3 == 0) || (iVar3 = func_0x827a0308(auStack_30,0xffffffff820f9fd4,3), iVar3 == 0)) {
    *(undefined1 *)(iVar1 + 3) = 0x30;
  }
  *(undefined1 *)(iVar1 + 4) = 0;
  return;
}

