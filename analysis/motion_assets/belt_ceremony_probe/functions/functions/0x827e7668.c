// rea decompile_all
// name: FUN_827e7668
// address: 0x827e7668
// body: available
// range: 0x827e7668-0x827e76af inclusive
// range: 0x827e76ec-0x827e7baf inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2ccd0fd19ba23515b96764295a833cdf4d06fa2b18313812175df08ee803f29e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony_probe/seeds.tsv (sha256 deba3ed3c2dbfb4da001c7df174b4fd8d4d31873044c3b997cb89273927cf519: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_827e7668(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined1 auStack_b8 [128];
  undefined4 local_38;
  undefined4 local_34;
  
  iVar1 = FUN_82efc908();
  uVar4 = *(undefined4 *)(iVar1 + 0x100);
  uVar2 = func_0x8279c6c8();
  func_0x8279d358(uVar4);
  switch(*(undefined4 *)(iVar1 + 0x104)) {
  case 0:
    uVar5 = *(undefined4 *)(iVar1 + 0xfc);
    uVar4 = func_0x8279c6c8();
    func_0x8279d358(uVar5);
    iVar3 = func_0x827ee588(*(undefined4 *)(iVar1 + 0x108));
    func_0x8279d358(uVar4);
    if (iVar3 == 0) goto switchD_827e76ac_default;
    if (*(int *)(iVar1 + 0x110) != 0) break;
    if (*(int *)(iVar1 + 0xc4) != 0) goto LAB_827e7734;
    iVar3 = (-(uint)(*(int *)(iVar1 + 0x18) != 0) & 5) + 1;
    goto LAB_827e7768;
  case 1:
    if (*(int *)(iVar1 + 0x110) == 0) {
      if (*(int *)(iVar1 + 0xc4) == 0) {
        iVar3 = func_0x827e38d8(iVar1);
        if (iVar3 != 0) {
          func_0x827e5038(iVar1);
          func_0x827e5360(iVar1);
          *(undefined4 *)(iVar1 + 0x104) = 2;
          func_0x8279d358(uVar2);
          halt_baddata();
        }
        *(undefined4 *)(iVar1 + 0x104) = 3;
        func_0x8279d358(uVar2);
        halt_baddata();
      }
LAB_827e7734:
      *(undefined4 *)(iVar1 + 0x104) = 4;
      func_0x8279d358(uVar2);
      halt_baddata();
    }
    break;
  case 2:
    func_0x827e54f8(iVar1);
    iVar3 = func_0x827e39b8(iVar1);
    if (iVar3 == 0) goto switchD_827e76ac_default;
    iVar3 = (-(uint)(*(int *)(iVar1 + 0x110) != 0) & 10) + 3;
    goto LAB_827e7768;
  case 3:
    iVar3 = (-(uint)(*(int *)(iVar1 + 0x110) != 0) & 9) + 4;
    goto LAB_827e7768;
  case 4:
    if (*(int *)(iVar1 + 0x110) == 0) {
      if (*(int *)(iVar1 + 0x16c) == 0) {
        iVar3 = func_0x82220188(0x1c);
        if (iVar3 == 0) {
          uVar4 = 0;
        }
        else {
          uVar4 = func_0x827f8b00(iVar3,iVar1,*(undefined4 *)(iVar1 + 0x10c));
        }
        *(undefined4 *)(iVar1 + 0x16c) = uVar4;
      }
      func_0x827f9900(*(undefined4 *)(iVar1 + 0x16c),*(undefined4 *)(iVar1 + 0xe8));
      *(undefined4 *)(iVar1 + 0x104) = 5;
      func_0x8279d358(uVar2);
      halt_baddata();
    }
    break;
  case 5:
    iVar3 = func_0x827f8bf0(*(undefined4 *)(iVar1 + 0x16c));
    if (iVar3 != 0) {
      if (*(int *)(iVar1 + 0x110) == 0) {
        func_0x827e6618(iVar1);
        *(undefined4 *)(iVar1 + 0x104) = 6;
        func_0x8279d358(uVar2);
        halt_baddata();
      }
      break;
    }
    goto switchD_827e76ac_default;
  case 6:
    func_0x827ee690(*(undefined4 *)(iVar1 + 0x108));
    if (*(int *)(iVar1 + 0x110) == 0) {
      func_0x827e4820(iVar1,*(undefined4 *)(iVar1 + 0x10c));
LAB_827e7908:
      *(undefined4 *)(iVar1 + 0x104) = 7;
      func_0x8279d358(uVar2);
      halt_baddata();
    }
    break;
  case 7:
    if (*(int *)(iVar1 + 0x1c4) != 0) {
      func_0x827f5e80(*(undefined4 *)((*(int *)(iVar1 + 0x1c8) + 100) * 4 + iVar1));
      *(undefined4 *)(iVar1 + 0x104) = 8;
      func_0x8279d358(uVar2);
      halt_baddata();
    }
    break;
  case 8:
    iVar3 = func_0x827f6d00(*(undefined4 *)((*(int *)(iVar1 + 0x1c8) + 100) * 4 + iVar1));
    if (iVar3 == 0) goto switchD_827e76ac_default;
    func_0x827f57a8(*(undefined4 *)((*(int *)(iVar1 + 0x1c8) + 100) * 4 + iVar1));
    func_0x827f6f48(*(undefined4 *)((*(int *)(iVar1 + 0x1c8) + 100) * 4 + iVar1));
    iVar3 = *(int *)(iVar1 + 0x1c8) + 1;
    *(int *)(iVar1 + 0x1c8) = iVar3;
    if (*(int *)(iVar1 + 0x110) != 0) break;
    if (iVar3 != *(int *)(iVar1 + 0x1c4)) goto LAB_827e7908;
    if (*(int *)(iVar1 + 0x18) != 0) break;
    iVar3 = (-(uint)(*(int *)(iVar1 + 0x14) != 0) & 2) + 9;
    goto LAB_827e7768;
  case 9:
    if (*(int *)(iVar1 + 0x110) == 0) {
      iVar3 = func_0x827e63f8(iVar1);
      *(uint *)(iVar1 + 0x104) = (-(uint)(iVar3 != 0) & 0xfffffffd) + 0xd;
      func_0x8279d358(uVar2);
      halt_baddata();
    }
    break;
  case 10:
    iVar3 = func_0x827e6538(iVar1);
    if (iVar3 == 0) goto switchD_827e76ac_default;
    iVar3 = (-(uint)(*(int *)(iVar1 + 0x110) != 0) & 2) + 0xb;
LAB_827e7768:
    *(int *)(iVar1 + 0x104) = iVar3;
switchD_827e76ac_default:
    func_0x8279d358(uVar2);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xb:
    func_0x827ee690(*(undefined4 *)(iVar1 + 0x108));
    if (*(int *)(iVar1 + 0x110) == 0) {
      if ((*(uint *)(iVar1 + 0x10c) & 4) != 0) {
        local_c4 = 0;
        local_bc = 0;
        local_38 = 0;
        local_34 = 0xffffffff;
        FUN_82efca20(auStack_b8,0,0x80);
        local_d0 = 1;
        local_cc = 1;
        local_c0 = 0x1b;
        local_c8 = 8;
        func_0x8279fe68(auStack_b8,0x80,"caf/belt.pac");
        uVar4 = func_0x82b293c8(DAT_8344a8a8,&local_d0);
        *(undefined4 *)(iVar1 + 0x21c) = uVar4;
        *(undefined4 *)(iVar1 + 0x104) = 0xc;
        func_0x8279d358(uVar2);
        halt_baddata();
      }
      *(undefined4 *)(iVar1 + 0x21c) = 0xffffffff;
      *(undefined4 *)(iVar1 + 0x104) = 0xc;
      func_0x8279d358(uVar2);
      halt_baddata();
    }
    break;
  case 0xc:
    if (*(int *)(iVar1 + 0x21c) != -1) {
      iVar3 = func_0x82b29638(DAT_8344a8a8);
      if (iVar3 != 1) goto switchD_827e76ac_default;
      entry(iVar1);
    }
    break;
  case 0xd:
    if (*(int *)(iVar1 + 0x14) == 0) {
      func_0x827e2c78(iVar1);
    }
    func_0x827e6fd0(iVar1);
    *(undefined4 *)(iVar1 + 0x104) = 0xe;
    func_0x8279d358(uVar2);
    halt_baddata();
  case 0xe:
    func_0x8279d358(uVar2);
    halt_baddata();
  default:
    goto switchD_827e76ac_default;
  }
  *(undefined4 *)(iVar1 + 0x104) = 0xd;
  func_0x8279d358(uVar2);
  halt_baddata();
}

