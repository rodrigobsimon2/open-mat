// rea decompile_all
// name: FUN_8223a790
// address: 0x8223a790
// body: available
// range: 0x8223a790-0x8223a91f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_8223a790(undefined8 param_1,int param_2,int param_3)

{
  uint uVar1;
  byte bVar2;
  int iStack0000001c;
  char acStack_20 [2];
  char cStack_1e;
  byte bStack_1d;
  char cStack_1c;
  undefined1 uStack_1b;
  
  cStack_1c = '\0';
  uStack_1b = 0;
  iStack0000001c._3_1_ = (char)param_2;
  bStack_1d = (byte)((uint)param_2 >> 0x18);
  iStack0000001c = param_2;
  if ((char)iStack0000001c == '@') {
    uVar1 = param_2 >> 8 & 0x3f;
    bVar2 = (char)bStack_1d >> 4;
    if (0x23 < uVar1) {
      uVar1 = param_2 >> 0xe & 0x3f;
      acStack_20[0] = (char)uVar1;
      if (uVar1 < 10) {
        acStack_20[0] = acStack_20[0] + '0';
      }
      else {
        acStack_20[0] = acStack_20[0] + '7';
      }
      cStack_1e = (bStack_1d & 0xf) + 0x30;
      bStack_1d = (bVar2 & 0xf) + 0x30;
      goto LAB_8223a8d4;
    }
    if (uVar1 < 10) {
      acStack_20[0] = (char)uVar1 + '0';
    }
    else {
      acStack_20[0] = (char)uVar1 + '7';
    }
    cStack_1e = ((byte)(param_2 >> 0x14) & 0xf) + 0x30;
    bStack_1d = (bStack_1d & 0xf) + 0x30;
    cStack_1c = (bVar2 & 0xf) + 0x30;
    if (param_3 < 6) goto LAB_8223a8dc;
LAB_8223a8fc:
    entry(param_1,acStack_20);
  }
  else {
    iStack0000001c._1_1_ = (char)((uint)param_2 >> 0x10);
    acStack_20[0] = (char)iStack0000001c;
    cStack_1e = iStack0000001c._1_1_;
LAB_8223a8d4:
    if (param_3 < 5) {
LAB_8223a8dc:
      if (param_3 != 4) {
        if (param_3 != 5) {
          return param_1;
        }
        goto LAB_8223a8fc;
      }
    }
    func_0x8223a528(param_1,acStack_20);
  }
  return param_1;
}

