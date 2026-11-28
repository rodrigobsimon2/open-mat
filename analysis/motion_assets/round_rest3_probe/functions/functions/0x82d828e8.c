// rea decompile_all
// name: FUN_82d828e8
// address: 0x82d828e8
// body: available
// range: 0x82d828e8-0x82d82943 inclusive
// range: 0x82d829a8-0x82d82b57 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d828e8(undefined8 param_1,ulonglong param_2,int param_3)

{
  undefined4 *puVar1;
  int in_r0;
  int iVar3;
  longlong lVar2;
  int iVar4;
  uint uVar5;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  undefined1 auStack_a0 [16];
  undefined1 auStack_90 [16];
  uint uStack_80;
  uint uStack_70;
  uint uStack_6c;
  uint uStack_68;
  uint uStack_64;
  undefined4 uStack_60;
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [16];
  uint uStack_30;
  uint uStack_2c;
  
  iVar3 = FUN_82efc90c();
  if (DAT_83574a64 == 0) {
    return;
  }
  uStack_70 = 0;
  uStack_6c = 0;
  iVar4 = (int)param_2;
  if ((param_2 & 0xffffffff) < 0xb) {
    in_r0 = *(int *)((int)&PTR_LAB_82d82944 + (int)((param_2 & 0xffffffff) << 2));
    uVar5 = 0;
    switch(iVar4) {
    case 0:
    case 1:
    case 4:
      uVar5 = 1;
    case 5:
      uStack_6c = uVar5;
      uStack_70 = 1;
      break;
    default:
      goto LAB_82d829a8;
    case 6:
      break;
    case 10:
      uStack_70 = (uint)(iRam8333a78c == 1);
      uStack_6c = (uint)(uRam8333a790 == 1);
      if ((iRam8333a78c != 1) && (uRam8333a790 != 1)) {
        return;
      }
    }
  }
  else {
LAB_82d829a8:
    if (iVar4 < 100) {
      return;
    }
    if (0x68 < iVar4) {
      return;
    }
  }
  if ((DAT_83574900 == 0xd) || (DAT_83574900 == 0x15)) {
    uStack_70 = -(uint)(*(int *)(iVar3 + 0x39d4) == 0) & uStack_70;
  }
  uStack_60 = *(undefined4 *)(param_3 + 4);
  uStack_64 = 0;
  uStack_70 = -(uint)(iRam8333a78c != 2) & uStack_70;
  uStack_6c = -(uint)((ulonglong)uRam8333a790 - 2 != 0) & uStack_6c;
  uStack_30 = *(uint *)(*(int *)(param_3 + 8) + 0x60);
  uStack_68 = uStack_6c;
  uStack_2c = func_0x82c0c130(*(undefined4 *)(*(int *)(param_3 + 8) + 0x70),
                              -((ulonglong)uRam8333a790 - 2));
  altv207_13(in_vs42,in_vs39);
  puVar1 = (undefined4 *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
  *puVar1 = in_register_000103f0;
  puVar1[1] = in_register_000103f4;
  puVar1[2] = in_register_000103f8;
  puVar1[3] = in_vr63;
  altv207_13(in_vs41,in_vs36);
  puVar1 = (undefined4 *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
  *puVar1 = in_register_000103e0;
  puVar1[1] = in_register_000103e4;
  puVar1[2] = in_register_000103e8;
  puVar1[3] = in_vr62;
  lVar2 = func_0x82b444a8(iVar3,0x30,auStack_40,auStack_50,0x20);
  func_0x82c0e740(DAT_83574a64,(lVar2 + -5) - (lVar2 + -6 + (ulonglong)(lVar2 + -5 == 0)));
  func_0x82c14928(DAT_83574a64,&uStack_70,1,1);
  if ((*(int *)(param_3 + 4) != 0) &&
     (iVar4 = func_0x82b3fa48(*(undefined4 *)(*(int *)(param_3 + 4) + 0x664)), iVar4 != 0)) {
    altv207_13(in_vs32,in_vs42);
    puVar1 = (undefined4 *)((uint)(auStack_a0 + in_r0) & 0xfffffff0);
    *puVar1 = in_register_000103d0;
    puVar1[1] = in_register_000103d4;
    puVar1[2] = in_register_000103d8;
    puVar1[3] = in_vr61;
    altv207_13(in_vs32,in_vs40);
    uStack_80 = ((uStack_30 & 0xfff) << 4 | uStack_2c & 0xf) << 0xc |
                (((uStack_6c & 1) << 1 | uStack_68 & 1) << 1 | uStack_64 & 1) << 0x1c |
                uStack_80 & 0xfff | uStack_70 << 0x1f;
    puVar1 = (undefined4 *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
    *puVar1 = in_register_000103c0;
    puVar1[1] = in_register_000103c4;
    puVar1[2] = in_register_000103c8;
    puVar1[3] = in_vr60;
    uVar5 = func_0x82b444a8(iVar3);
    uStack_80 = (uVar5 & 0xf) << 8 | uStack_80 & 0xfffff0ff;
    func_0x82b40fc0(DAT_8344ac48,*(undefined4 *)(param_3 + 4),auStack_a0,1);
  }
  return;
}

