// rea decompile_all
// name: FUN_82d53a78
// address: 0x82d53a78
// body: available
// range: 0x82d53a78-0x82d53bc7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82d53a78(void)

{
  undefined8 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  float *pfVar5;
  longlong lVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  undefined4 auStack_7e4 [5];
  undefined1 local_7d0 [24];
  float local_7b8 [494];
  
  uVar1 = FUN_82efc900();
  puVar3 = auStack_7e4;
  lVar6 = 0x1e;
  dVar9 = 0.0;
  dVar8 = 1.0;
  do {
    puVar3[0xd] = 0;
    puVar3[0xe] = 0;
    puVar3[0xf] = 0;
    puVar3 = puVar3 + 0x10;
    *puVar3 = 0x3f800000;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  pfVar5 = local_7b8;
  lVar6 = 0x1e;
  dVar7 = 10.0;
  do {
    pfVar5[-6] = -NAN;
    pfVar5[-5] = -NAN;
    pfVar5[-4] = 0.0;
    pfVar5[-3] = 0.0;
    pfVar5[-2] = (float)dVar9;
    pfVar5[-1] = (float)dVar9;
    *pfVar5 = (float)dVar9;
    pfVar5[1] = (float)dVar8;
    func_0x827a46c8(dVar9,dVar9,dVar9,pfVar5 + 2);
    pfVar5[6] = (float)dVar7;
    pfVar5[7] = (float)dVar9;
    lVar6 = lVar6 + -1;
    pfVar5[8] = (float)dVar9;
    pfVar5[9] = (float)dVar8;
    pfVar5 = pfVar5 + 0x10;
  } while (lVar6 != 0);
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    puVar3 = (undefined4 *)func_0x8279dd90(0x19,1);
  }
  else {
    puVar3 = (undefined4 *)func_0x8279cf88(400);
  }
  if (puVar3 == (undefined4 *)0x0) {
    puVar3 = (undefined4 *)0x0;
  }
  else {
    FUN_82d536d8(puVar3,uVar1,local_7d0,0x1e,8);
    puVar4 = puVar3 + 0x45;
    *puVar3 = &PTR_FUN_8214f50c;
    lVar6 = 0x1e;
    do {
      puVar4[-0x1d] = 0xffffffff;
      puVar4 = puVar4 + 1;
      *puVar4 = 0xffffffff;
      lVar6 = lVar6 + -1;
    } while (lVar6 != 0);
  }
  return puVar3;
}

