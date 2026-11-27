// rea decompile_all
// name: FUN_82243378
// address: 0x82243378
// body: available
// range: 0x82243378-0x82243607 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82243378(undefined8 param_1,undefined8 param_2,int *param_3,int param_4,int *param_5,
                 int param_6)

{
  ushort uVar1;
  uint uVar2;
  float *pfVar3;
  undefined4 *puVar4;
  int in_r0;
  short *psVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  ushort *puVar10;
  int *piVar11;
  int iVar12;
  short sVar13;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs43 [16];
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103f0;
  int iStack_70;
  int iStack_6c;
  int iStack_68;
  
  psVar5 = (short *)FUN_82efc8f0();
  iStack_70 = param_3[3];
  iStack_6c = param_3[4];
  uVar2 = param_3[1];
  iStack_68 = param_3[5];
  iVar12 = *param_3;
  uVar7 = 0;
  *psVar5 = 0;
  psVar5[1] = 0;
  uVar6 = 0;
  if (param_6 != 0) {
    uVar1 = *(ushort *)(param_3 + 7);
    if (uVar1 != 0) {
      iVar9 = param_4 >> (*(ushort *)((int)param_3 + 0x1e) & 0x3f);
      if ((int)(uint)uVar1 <= iVar9) {
        iVar9 = uVar1 - 1;
      }
      puVar10 = (ushort *)(iVar9 * 4 + param_3[6]);
      if (puVar10 != (ushort *)0x0) {
        uVar6 = (uint)*puVar10;
        uVar7 = (uint)puVar10[1];
        iVar12 = uVar6 * 8 + iVar12;
        piVar11 = (int *)(((int)puVar10 - param_3[6] >> 2) * 0xc + param_3[8]);
        iStack_70 = *piVar11;
        iStack_6c = piVar11[1];
        iStack_68 = piVar11[2];
      }
    }
  }
  if ((int)uVar6 < (int)uVar2) {
    iVar12 = iVar12 + 2;
    do {
      uVar8 = *(ushort *)(iVar12 + 4) + uVar7;
      sVar13 = (short)uVar6;
      if (param_4 <= (int)uVar8) {
        if (uVar6 == 0) {
          *psVar5 = 0;
          psVar5[1] = (short)uVar8;
        }
        else {
          psVar5[1] = (short)uVar7;
          *psVar5 = sVar13 + -1;
        }
        break;
      }
      uVar6 = uVar6 + 1;
      if (uVar6 == uVar2) {
        *psVar5 = sVar13;
        psVar5[1] = (short)uVar8;
        break;
      }
      iVar12 = iVar12 + 8;
      uVar7 = uVar8;
    } while ((int)uVar6 < (int)uVar2);
  }
  altv300_21(in_vs32,in_vs40);
  altv207_13(in_vs32,in_vs36);
  altv207_13(in_vs32,in_vs38);
  pfVar3 = (float *)((int)&iStack_70 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103c0 * in_register_000103f0;
  pfVar3[1] = in_register_000103c4 * in_register_000103f0;
  pfVar3[2] = in_register_000103c8 * in_register_000103f0;
  pfVar3[3] = in_vr60 * in_register_000103f0;
  altv207_13(in_vs32,in_vs43);
  pfVar3 = (float *)((int)&iStack_70 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103a0 + in_register_000103d0;
  pfVar3[1] = in_register_000103a4 + in_register_000103d4;
  pfVar3[2] = in_register_000103a8 + in_register_000103d8;
  pfVar3[3] = in_vr58 + in_vr61;
  altv207_13(in_vs32,in_vs41);
  puVar4 = (undefined4 *)((int)&iStack_70 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_00010380;
  puVar4[1] = in_register_00010384;
  puVar4[2] = in_register_00010388;
  puVar4[3] = in_vr56;
  param_5[3] = 0x3f800000;
  *param_5 = iStack_70;
  param_5[1] = iStack_6c;
  param_5[2] = iStack_68;
  return;
}

