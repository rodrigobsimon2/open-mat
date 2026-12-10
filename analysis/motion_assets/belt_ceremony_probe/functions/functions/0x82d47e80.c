// rea decompile_all
// name: FUN_82d47e80
// address: 0x82d47e80
// body: available
// range: 0x82d47e80-0x82d48027 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2ccd0fd19ba23515b96764295a833cdf4d06fa2b18313812175df08ee803f29e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony_probe/seeds.tsv (sha256 deba3ed3c2dbfb4da001c7df174b4fd8d4d31873044c3b997cb89273927cf519: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82d47e80(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  int extraout_r4;
  
  FUN_82efc90c();
  if (param_3 == 0) {
    uVar1 = *(uint *)(extraout_r4 + 8) & 0xfffffffe;
    if ((uVar1 != 0) && (iVar2 = func_0x824c0620(uVar1,"trunks"), iVar2 == 0)) {
      func_0x8279fe68(param_4,0x20,"trunks");
    }
  }
  else if (param_3 == 1) {
    iVar2 = func_0x827a03f0("shirt",*(uint *)(extraout_r4 + 8) & 0xfffffffe);
    if (iVar2 == 0) {
      func_0x8279fe68(param_4,0x20,"shirt");
    }
    else {
      iVar2 = func_0x827a03f0("S_cloth",*(uint *)(extraout_r4 + 8) & 0xfffffffe);
      if (iVar2 == 0) {
        func_0x8279fe68(param_4,0x20,"S_cloth");
      }
      else {
        iVar2 = func_0x827a03f0("G_cloth",*(uint *)(extraout_r4 + 8) & 0xfffffffe);
        if (iVar2 == 0) {
          func_0x8279fe68(param_4,0x20,"G_cloth");
        }
        else {
          iVar2 = func_0x827a03f0("B_cloth",*(uint *)(extraout_r4 + 8) & 0xfffffffe);
          if (iVar2 == 0) {
            func_0x8279fe68(param_4,0x20,"B_cloth");
          }
        }
      }
    }
  }
  else if ((param_3 == 4) &&
          (iVar2 = func_0x827a03f0(&DAT_820f2fa8,*(uint *)(extraout_r4 + 8) & 0xfffffffe),
          iVar2 == 0)) {
    func_0x8279fe68(param_4,0x20,"cloth_hair");
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

