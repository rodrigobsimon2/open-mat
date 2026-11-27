// rea decompile_all
// name: FUN_82cbcef8
// address: 0x82cbcef8
// body: available
// range: 0x82cbcef8-0x82cbd14f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cbcef8(void)

{
  bool bVar1;
  int *piVar4;
  int iVar5;
  longlong lVar2;
  undefined8 uVar3;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  
  piVar4 = (int *)FUN_82efc908();
  if ((DAT_83574a08 != 0) && (*(int *)(DAT_83574a08 + 0x3a84) != 2)) {
    if ((longlong)
        ((ulonglong)(uint)(int)*(float *)(DAT_83574a08 + 0x3dd8) - (ulonglong)DAT_833c80c0) < 1) {
      piVar4[0x1da1] = 0;
      FUN_82cbb6c8(piVar4);
    }
    else {
      bVar1 = false;
      local_78 = 0;
      local_70 = 0;
      local_64 = 0;
      local_6c = 0;
      local_68 = 0;
      local_58 = 0;
      local_50 = 0;
      local_4c = 0;
      local_48 = 0;
      local_38 = 0;
      local_34 = 0;
      local_80 = 500000;
      local_7c = 2;
      local_74 = 0xffffffff;
      local_60 = 8;
      local_5c = 1;
      local_54 = 0xffffffff;
      local_44 = 0xffffffff;
      local_40 = 0xffffffff;
      local_3c = 0xffffffff;
      local_68 = (**(code **)(*piVar4 + 0x180))();
      (**(code **)(*piVar4 + 0x1fc))(piVar4,&local_80);
      if (((DAT_8344ad8c != (int *)0x0) && (*DAT_8344ad8c != 0)) &&
         (*(int *)(*DAT_8344ad8c + 0x2840) == 0)) {
        bVar1 = true;
      }
      iVar5 = func_0x8234ba28();
      if ((iVar5 == 0) && (!bVar1)) {
        iVar5 = func_0x82b48070(DAT_83574a08);
        if (iVar5 != 0) {
          lVar2 = func_0x82b33760();
          iVar5 = func_0x82cce0f8(lVar2 + 0x80,0x18);
          if (iVar5 == 0) {
            func_0x82c4fd70(piVar4[0x1df4],0xc);
            if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
              uVar3 = func_0x82b31bd8();
              func_0x82b31be8(uVar3,0x16);
              uVar3 = func_0x82b33760();
              func_0x82c3b848(uVar3,0);
              func_0x827d7700(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffcd3408be,0,3);
            }
          }
          else {
            func_0x82c4fd70(piVar4[0x1df4],0xb);
            lVar2 = func_0x82b33760();
            func_0x82cce190(lVar2 + 0x80,0x18,0);
            uVar3 = func_0x82babc18();
            func_0x82babd08(uVar3,5);
            func_0x82b33760();
            func_0x82b395b0();
          }
        }
        lVar2 = func_0x82b33760();
        func_0x82c36270(lVar2 + 0x214);
        if (DAT_8344ac98 != 0) {
          func_0x82b8c638();
        }
      }
      piVar4[0x1d38] = 1;
      func_0x82cbcbd8(piVar4,0);
    }
    piVar4[0x1d49] = piVar4[0x1d48];
    piVar4[0x1d48] = -0x3d380000;
  }
  return 0;
}

