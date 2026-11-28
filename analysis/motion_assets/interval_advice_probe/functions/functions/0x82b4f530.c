// rea decompile_all
// name: FUN_82b4f530
// address: 0x82b4f530
// body: available
// range: 0x82b4f530-0x82b4fd2f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82b4f530(int param_1)

{
  bool bVar1;
  int iVar3;
  longlong lVar2;
  undefined8 uVar4;
  
  iVar3 = func_0x82ed1010();
  if (iVar3 == 0) {
    iVar3 = func_0x82ecea00(DAT_835748f4);
    if (iVar3 == 0) {
      iVar3 = func_0x82ecea20(DAT_835748f4);
      if (iVar3 == 0) {
        iVar3 = func_0x82ece9c0(DAT_835748f4);
        if (iVar3 != 0) {
          iVar3 = func_0x82ed0ac0();
          lVar2 = (ulonglong)*(uint *)(param_1 + 8) + 0x240;
          if (iVar3 == 0) {
            uVar4 = 0xffffffff82133ea4;
          }
          else {
            uVar4 = 0xffffffff82133eb4;
          }
          goto LAB_82b4f63c;
        }
        iVar3 = func_0x82ed0ac0();
        if (iVar3 == 0) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            uVar4 = 0xffffffff82133e90;
          }
          else {
            uVar4 = 0xffffffff82133ea4;
          }
        }
        else {
          uVar4 = 0xffffffff82133eb4;
        }
      }
      else {
        uVar4 = 0xffffffff82133ec8;
      }
    }
    else {
      uVar4 = 0xffffffff82133ed8;
    }
  }
  else {
    uVar4 = 0xffffffff82133ee8;
  }
  lVar2 = (ulonglong)*(uint *)(param_1 + 8) + 0x240;
LAB_82b4f63c:
  func_0x8279fe68(lVar2,0x100,uVar4);
  iVar3 = func_0x82ecea00(DAT_835748f4);
  if (iVar3 == 0) {
    iVar3 = func_0x82ecea20(DAT_835748f4);
    if (iVar3 == 0) {
      if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x900,0x100,0xffffffff82133c5c);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x6c0,0x100,0xffffffff82133c44);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x1440,0x100,0xffffffff82133d2c);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x1680,0x100,0xffffffff82133d10);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x18c0,0x100,0xffffffff82133cf0);
        func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x2640,0x100,0xffffffff82133cd8);
        func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x2880,0x100,0xffffffff82133c24);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0xb40,0x100,0xffffffff82133c0c);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0xfc0,0x100,0xffffffff82133bf0);
        func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x1200,0x100,0xffffffff82133c90);
        uVar4 = 0xffffffff82133bd8;
      }
      else {
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x900,0x100,0xffffffff82133c5c);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x6c0,0x100,0xffffffff82133bc0);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x1440,0x100,0xffffffff82133d2c);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x1680,0x100,0xffffffff82133d10);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x18c0,0x100,0xffffffff82133cf0);
        func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x2640,0x100,0xffffffff82133cd8);
        func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x2880,0x100,0xffffffff82133c24);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0xb40,0x100,0xffffffff82133ba8);
        func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0xfc0,0x100,0xffffffff82133b90);
        func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x1200,0x100,0xffffffff82133c90);
        uVar4 = 0xffffffff82133b78;
      }
    }
    else {
      func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x900,0x100,0xffffffff82133d5c);
      func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x6c0,0x100,0xffffffff82133d44);
      func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x1440,0x100,0xffffffff82133d2c);
      func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x1680,0x100,0xffffffff82133d10);
      func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x18c0,0x100,0xffffffff82133cf0);
      func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x2640,0x100,0xffffffff82133cd8);
      func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x2880,0x100,0xffffffff82133dd4);
      func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0xb40,0x100,0xffffffff82133cc0);
      func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0xfc0,0x100,0xffffffff82133ca8);
      func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x1200,0x100,0xffffffff82133c90);
      uVar4 = 0xffffffff82133c78;
    }
  }
  else {
    func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x900,0x100,0xffffffff82133e74);
    func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x6c0,0x100,0xffffffff82133e5c);
    func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x1440,0x100,0xffffffff82133e44);
    func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x1680,0x100,0xffffffff82133e2c);
    func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x18c0,0x100,0xffffffff82133e0c);
    func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x2640,0x100,0xffffffff82133df4);
    func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x2880,0x100,0xffffffff82133dd4);
    func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0xb40,0x100,0xffffffff82133dbc);
    func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0xfc0,0x100,0xffffffff82133da4);
    func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x1200,0x100,0xffffffff82133d90);
    uVar4 = 0xffffffff82133d78;
  }
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0xd80,0x100,uVar4);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x1b00,0x100,0xffffffff82133b54);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x1d40,0x100,0xffffffff82133b3c);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x1f80,0x100,0xffffffff82133b18);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x2400,0x100,0xffffffff82133afc);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x3a80,0x100,0xffffffff82133ae8);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x3cc0,0x100,0xffffffff82133ad4);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x3f00,0x100,0xffffffff82133abc);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x4140,0x100,0xffffffff82133aa8);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x4380,0x100,0xffffffff82133a94);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x45c0,0x100,0xffffffff82133a7c);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x4800,0x100,0xffffffff82133a68);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x4a40,0x100,0xffffffff82133a50);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x4c80,0x100,0xffffffff82133a40);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x4ec0,0x100,0xffffffff82133a30);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x5100,0x100,0xffffffff82133a1c);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x5340,0x100,0xffffffff82133a08);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x5580,0x100,0xffffffff821339f4);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x57c0,0x100,0xffffffff821339e0);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x5a00,0x100,0xffffffff821339cc);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x5c40,0x100,0xffffffff821339b8);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x5e80,0x100,0xffffffff821339a4);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x6780,0x100,0xffffffff82133988);
  func_0x827a0878((ulonglong)*(uint *)(param_1 + 8) + 0x72c0,0x100,0xffffffff8213396c);
  if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x3840,0x100,0xffffffff82133958);
  func_0x8279fe68((ulonglong)*(uint *)(param_1 + 8) + 0x480,0x100,0xffffffff82133944);
  lVar2 = func_0x82ecf450();
  if ((lVar2 - 1U & 0xffffffff) < 8) {
    bVar1 = (int)(lVar2 - 1U) != 0;
    if (lVar2 == 2 && bVar1) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if (lVar2 == 3 && bVar1) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if (lVar2 == 4 && bVar1) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if (((lVar2 != 5 || !bVar1) && (lVar2 != 6 || !bVar1)) && (lVar2 != 7 || !bVar1)) {
      if (!bVar1) {
                    /* WARNING: Bad instruction - Truncating control flow here */
        halt_baddata();
      }
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

