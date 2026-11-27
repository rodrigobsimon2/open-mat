// rea decompile_all
// name: FUN_8223c920
// address: 0x8223c920
// body: available
// range: 0x8223c920-0x8223cb2f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_8223c920(undefined8 param_1,undefined8 param_2,int param_3,char param_4)

{
  int iVar2;
  undefined8 uVar1;
  int iVar3;
  ulonglong uVar4;
  uint uVar5;
  int iVar6;
  longlong lVar7;
  int iVar8;
  char local_40;
  char local_3f;
  char local_3e;
  undefined1 local_3d;
  uint local_3c [15];
  
  iVar2 = FUN_82efc904();
  if ((*(int *)(iVar2 + 0x18) == *(int *)(iVar2 + 0x10)) || (*(int *)(iVar2 + 8) == 0)) {
    *(undefined4 *)(iVar2 + 0x24) = 0;
  }
  else {
    if ((DAT_8335645c & 1) == 0) {
      DAT_8335645c = DAT_8335645c | 1;
      DAT_83356458 = -1;
    }
    if ((int)param_2 != DAT_83356458) {
      func_0x82239e30(local_3c,*(undefined4 *)(iVar2 + 0xc),param_2);
      local_3d = 0;
      uVar5 = param_3 / 10 + (param_3 >> 0x1f);
      local_40 = (char)(param_3 / 10) + '0';
      local_3e = param_4 + 'A';
      uVar4 = (longlong)(int)uVar5 + (ulonglong)(uVar5 >> 0x1f);
      local_3f = ((char)param_3 - (char)((uVar4 + (uVar4 & 0x3fffffff) * 4 & 0xffffffff) << 1)) +
                 '0';
      uVar5 = local_3c[0] >> 0xf & 0xfff;
      if (local_3c[0] >> 0x1b != 0x1f) {
        iVar8 = (local_3c[0] >> 0x1b) * 4;
        iVar3 = *(int *)(iVar8 + *(int *)(iVar2 + 4));
        if (*(int *)(iVar3 + 0x24) == 0) {
          uVar5 = *(uint *)(*(int *)(iVar3 + 0x2c) + uVar5 * 0xc + 8);
        }
        else {
          uVar5 = *(uint *)(*(int *)(iVar3 + 0x2c) + uVar5 * 0x28 + 0x24);
        }
        lVar7 = (ulonglong)uVar5 + ((ulonglong)(local_3c[0] >> 3) & 0xfff);
        uVar1 = func_0x822499e8(iVar3,lVar7,&local_40);
        *(uint *)(iVar2 + 0x24) = *(uint *)(iVar2 + 0x28) | *(uint *)(iVar2 + 0x24);
        iVar3 = FUN_8223a6b8(*(undefined4 *)(iVar8 + *(int *)(iVar2 + 4)),lVar7,uVar1);
        *(undefined4 *)(iVar2 + 0x24) = 0;
        if ((iVar3 != 0) && (iVar8 = 0, 0 < *(int *)(iVar2 + 0x10))) {
          iVar6 = 0;
          do {
            if (*(int *)(iVar6 + *(int *)(iVar2 + 8)) == 0) {
              *(int *)(iVar8 * 4 + *(int *)(iVar2 + 8)) = iVar3;
              *(int *)(iVar2 + 0x18) = *(int *)(iVar2 + 0x18) + 1;
              if (*(int *)(iVar2 + 0x2c) == 0) {
                return iVar8;
              }
              if (DAT_8344adb0 == 0) {
                return iVar8;
              }
              func_0x82bd5388(DAT_8344adb0,param_2);
              return iVar8;
            }
            iVar8 = iVar8 + 1;
            iVar6 = iVar6 + 4;
          } while (iVar8 < *(int *)(iVar2 + 0x10));
        }
      }
    }
    *(undefined4 *)(iVar2 + 0x24) = 0;
  }
  return -1;
}

