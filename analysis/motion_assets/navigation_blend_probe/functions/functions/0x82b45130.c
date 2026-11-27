// rea decompile_all
// name: FUN_82b45130
// address: 0x82b45130
// body: available
// range: 0x82b45130-0x82b452eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b22f5b7901afb08f9fd5763ad0ebb14d5a7aeb2015094d4ab79f684aab17c108
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_probe/seeds.tsv (sha256 65a5e2bafb7b731416bf1a1b77e82f05ae1ed14f36b9bfa30a9696cda2f113c2: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b45130(void)

{
  int *piVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  int iVar4;
  double dVar5;
  
  FUN_82efc90c();
  if (DAT_83574a48 == 0) {
    uVar2 = func_0x82220188(0x30);
    if ((uVar2 & 0xffffffff) == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = entry(uVar2,2);
    }
    DAT_83574a48 = (int)uVar3;
    func_0x8223c8a8(uVar3,DAT_835749e0,0);
  }
  dVar5 = 0.0;
  if (DAT_83574a4c == (int *)0x0) {
    iVar4 = func_0x82220188(0x2d0);
    if (iVar4 == 0) {
      DAT_83574a4c = (int *)0x0;
    }
    else {
      DAT_83574a4c = (int *)func_0x8223eb28();
    }
    (**(code **)(*DAT_83574a4c + 0xc))(DAT_83574a4c,0,0,0);
    func_0x8223f540(DAT_83574a4c,0xffffffff820121d8);
    func_0x8223c0f8(DAT_83574a4c,DAT_83574a48);
    piVar1 = DAT_83574a4c;
    DAT_83574a4c[0x71] = (int)(float)dVar5;
    piVar1[0x72] = (int)(float)dVar5;
    piVar1[0x78] = piVar1[0x78] | 2;
  }
  if (DAT_83574a50 == (int *)0x0) {
    iVar4 = func_0x82220188(0x2d0);
    if (iVar4 == 0) {
      DAT_83574a50 = (int *)0x0;
    }
    else {
      DAT_83574a50 = (int *)func_0x8223eb28();
    }
    (**(code **)(*DAT_83574a50 + 0xc))(DAT_83574a50,0,0,0);
    func_0x8223f540(DAT_83574a50,0xffffffff820121c8);
    func_0x8223c0f8(DAT_83574a50,DAT_83574a48);
    piVar1 = DAT_83574a50;
    DAT_83574a50[0x71] = (int)(float)dVar5;
    piVar1[0x72] = (int)(float)dVar5;
    piVar1[0x78] = piVar1[0x78] | 2;
  }
  if (DAT_83574a54 == 0) {
    iVar4 = func_0x82220188(0x380);
    if (iVar4 == 0) {
      DAT_83574a54 = 0;
    }
    else {
      DAT_83574a54 = func_0x82bc2d28();
    }
    func_0x82bc2ce0(DAT_83574a54,1);
    iVar4 = DAT_83574a54;
    piVar1 = DAT_83574a4c;
    *(int **)(DAT_83574a54 + 0x254) = DAT_83574a50;
    *(int **)(iVar4 + 0x250) = piVar1;
  }
  return;
}

