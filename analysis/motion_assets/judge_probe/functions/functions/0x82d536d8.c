// rea decompile_all
// name: FUN_82d536d8
// address: 0x82d536d8
// body: available
// range: 0x82d536d8-0x82d53853 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82d536d8(undefined8 param_1,int param_2)

{
  uint uVar1;
  undefined4 *puVar4;
  longlong lVar2;
  int iVar5;
  undefined8 uVar3;
  undefined4 uVar6;
  float *pfVar7;
  uint *puVar8;
  int iVar9;
  ulonglong uVar10;
  uint *puVar11;
  double dVar12;
  
  puVar4 = (undefined4 *)FUN_82efc904();
  dVar12 = 1.0;
  func_0x82d00470(0x3ff0000000000000);
  puVar4[0x24] = param_2;
  iVar9 = 0;
  puVar4[0x25] = 0;
  *puVar4 = &PTR_FUN_8214f4e8;
  puVar4[0x26] = 0;
  puVar11 = *(uint **)(*(int *)(param_2 + 0x68c) + 0x244);
  if (puVar11 != (uint *)0x0) {
    uVar1 = *puVar11;
    uVar10 = (ulonglong)uVar1;
    lVar2 = ((ulonglong)uVar1 & 0x3ffffff) << 6;
    puVar4[0x25] = uVar1;
    if (0x3ffffff < uVar10) {
      lVar2 = -1;
    }
    iVar5 = func_0x827a9df0(lVar2);
    if (iVar5 == 0) {
      iVar5 = 0;
    }
    else if (-1 < (longlong)(uVar10 - 1)) {
      pfVar7 = (float *)(iVar5 + -0x14);
      do {
        pfVar7[0xd] = 0.0;
        pfVar7[0xe] = 0.0;
        pfVar7[0xf] = 0.0;
        pfVar7 = pfVar7 + 0x10;
        *pfVar7 = (float)dVar12;
        uVar10 = uVar10 - 1;
      } while (uVar10 != 0);
    }
    puVar4[0x26] = iVar5;
    if (0 < (int)puVar4[0x25]) {
      iVar5 = -4 - (int)(puVar11 + 4);
      puVar11 = puVar11 + 5;
      do {
        puVar8 = (uint *)((int)puVar11 + puVar4[0x26] + iVar5);
        *puVar8 = puVar11[-1];
        puVar8[1] = *puVar11;
        puVar8[2] = puVar11[1];
        puVar8[3] = puVar11[2];
        *(undefined8 *)(puVar8 + 4) = *(undefined8 *)(puVar11 + 3);
        *(undefined8 *)(puVar8 + 6) = *(undefined8 *)(puVar11 + 5);
        *(undefined8 *)(puVar8 + 8) = *(undefined8 *)(puVar11 + 7);
        *(undefined8 *)(puVar8 + 10) = *(undefined8 *)(puVar11 + 9);
        *(undefined8 *)(puVar8 + 0xc) = *(undefined8 *)(puVar11 + 0xb);
        *(undefined8 *)(puVar8 + 0xe) = *(undefined8 *)(puVar11 + 0xd);
        uVar3 = func_0x82bfe260(*(undefined4 *)((int)puVar11 + puVar4[0x26] + iVar5));
        uVar6 = func_0x82754e90(puVar4[0x24],uVar3);
        iVar9 = iVar9 + 1;
        *(undefined4 *)((int)puVar11 + puVar4[0x26] + iVar5) = uVar6;
        puVar11 = puVar11 + 0x10;
      } while (iVar9 < (int)puVar4[0x25]);
    }
  }
  return puVar4;
}

