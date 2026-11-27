// rea decompile_all
// name: entry
// address: 0x82d8af28
// body: available
// range: 0x82d8af28-0x82d8b0df inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: bedc63f0e7944ecf028eda00b15ab1d409dfacf888932f09c099f2f1aea83d2d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_and_reversal_probe/seeds.tsv (sha256 0e8eddfc4b120f0b18d5296a24432d09765d84431f6c041ecc50f0397a9f20ee: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined8 entry(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  iVar2 = func_0x822c2840();
  iVar3 = DAT_8333afb0;
  if ((iVar2 != 0) &&
     ((((sVar1 = *(short *)(iVar2 + 2), iVar2 = DAT_8333afb8, sVar1 == 8 || (sVar1 == 9)) ||
       (iVar2 = DAT_8333afb4, sVar1 == 6)) || (sVar1 == 7)))) {
    iVar3 = iVar2;
  }
  if ((iVar3 != 0) && (iVar3 = func_0x82ba5228(param_1), iVar3 != 0)) {
    if (*(int *)(iVar3 + 0x334) == 2) {
      uStack_60 = *(undefined4 *)(iVar3 + 0x330);
    }
    else {
      uStack_60 = 0xffffffff;
    }
    uStack_54 = 0xffffffff;
    uStack_34 = 0xffffffff;
    uStack_58 = 0;
    uStack_5c = 2;
    uStack_4c = 0;
    uStack_50 = 0;
    uStack_48 = 0;
    uStack_44 = 0;
    uStack_40 = 8;
    uStack_3c = 1;
    uStack_38 = 0;
    uStack_30 = 0;
    uStack_2c = 0;
    uStack_28 = 0;
    uStack_24 = 0xffffffff;
    uStack_20 = 0xffffffff;
    uStack_1c = 0xffffffff;
    uStack_18 = 0;
    uStack_14 = 0;
    iVar3 = func_0x82b9c870(param_1,&uStack_60);
    if ((iVar3 != 0) &&
       (iVar3 = func_0x82eddee0(DAT_83576ff4,*(byte *)(iVar3 + 0x24) & 0x1f,&uStack_70), iVar3 != 0)
       ) {
      func_0x82efa230(*(undefined4 *)(param_1 + 0x3040));
      iVar3 = *(int *)(param_1 + 0x6ecc);
      *(undefined8 *)(iVar3 + 0x120) = uStack_70;
      *(undefined8 *)(iVar3 + 0x128) = uStack_68;
      return 1;
    }
  }
  return 0;
}

