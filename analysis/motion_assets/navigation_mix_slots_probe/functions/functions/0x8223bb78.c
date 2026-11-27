// rea decompile_all
// name: FUN_8223bb78
// address: 0x8223bb78
// body: available
// range: 0x8223bb78-0x8223be57 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_8223bb78(undefined8 param_1,undefined8 param_2)

{
  float fVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  longlong lVar6;
  uint uVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  undefined8 uStack_50;
  
  FUN_82efc90c();
  iVar3 = FUN_82efd1b8();
  if (*(int *)(iVar3 + 0xd0) != 0) {
    pcVar5 = (char *)param_2;
    if (*pcVar5 == '\x12') {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if (*pcVar5 != -0x80) {
      func_0x822426e0();
      FUN_82efd204();
      return;
    }
    fVar1 = *(float *)(iVar3 + 0x22c);
    dVar12 = 0.0;
    if (*(int *)(iVar3 + 0x220) == 0) {
      if (0.0 < fVar1) {
        *(float *)(iVar3 + 0x210) = fVar1;
      }
      *(undefined4 *)(iVar3 + 0x228) = 0;
      *(undefined4 *)(iVar3 + 0x22c) = 0;
      *(undefined4 *)(iVar3 + 0x230) = 0;
      *(undefined4 *)(iVar3 + 0x234) = 0;
      iVar4 = func_0x82235bc8(iVar3 + 0x24,0x80,param_2);
      if (iVar4 != 0) {
        uStack_50._4_4_ = -*(int *)(iVar4 + 4);
        uStack_50._0_4_ = (float)(longlong)uStack_50._4_4_ * 0.017453292;
        func_0x8223a4c8(&uStack_50);
        *(undefined4 *)(iVar3 + 0x228) = *(undefined4 *)(iVar3 + 0x210);
        *(float *)(iVar3 + 0x234) = (float)dVar12;
        *(float *)(iVar3 + 0x22c) = uStack_50._0_4_;
        *(undefined4 *)(iVar3 + 0x230) = 0x3f800000;
        uVar7 = (uint)*(ushort *)(pcVar5 + 2) - (uint)*(ushort *)(iVar4 + 2);
        uVar2 = (int)uVar7 >> 0x1f;
        lVar6 = (longlong)(int)((float)(longlong)(int)((uVar7 ^ uVar2) - uVar2) / DAT_833c80f0);
        dVar9 = (double)lVar6;
        if (dVar12 < dVar9) {
          *(float *)(iVar3 + 0x230) = (float)dVar12;
          *(float *)(iVar3 + 0x234) = (float)(1.0 / dVar9);
        }
        if (1.0 <= *(float *)(iVar3 + 0x230)) {
          *(float *)(iVar3 + 0x210) = uStack_50._0_4_;
          uStack_50 = lVar6;
          FUN_82efd204();
          return;
        }
      }
    }
    else {
      if (0.0 < fVar1) {
        *(float *)(iVar3 + 0x210) = fVar1;
      }
      *(undefined4 *)(iVar3 + 0x230) = 0;
      *(undefined4 *)(iVar3 + 0x228) = 0;
      *(undefined4 *)(iVar3 + 0x22c) = 0;
      *(undefined4 *)(iVar3 + 0x234) = 0;
      uStack_50._4_4_ = -*(int *)(pcVar5 + 4);
      uStack_50._0_4_ = (float)(longlong)uStack_50._4_4_ * 0.017453292;
      func_0x8223a4c8(&uStack_50);
      *(undefined4 *)(iVar3 + 0x228) = *(undefined4 *)(iVar3 + 0x210);
      *(float *)(iVar3 + 0x234) = (float)dVar12;
      dVar11 = 1.0;
      *(undefined4 *)(iVar3 + 0x230) = 0x3f800000;
      dVar9 = (double)uStack_50._0_4_;
      *(float *)(iVar3 + 0x22c) = uStack_50._0_4_;
      iVar4 = func_0x82235bc8(iVar3 + 0x24,0x80,param_2);
      if (iVar4 == 0) {
        uStack_50 = (longlong)(int)(uint)*(ushort *)(pcVar5 + 2);
        dVar10 = (double)uStack_50;
        dVar8 = (double)func_0x822427c0(iVar3);
        fVar1 = ABS((float)(dVar10 - dVar8)) / DAT_833c80f0;
      }
      else {
        uVar7 = (uint)*(ushort *)(iVar4 + 2) - (uint)*(ushort *)(pcVar5 + 2);
        uVar2 = (int)uVar7 >> 0x1f;
        fVar1 = (float)(longlong)(int)((uVar7 ^ uVar2) - uVar2) / DAT_833c80f0;
      }
      if (dVar12 < (double)(longlong)(int)fVar1) {
        *(float *)(iVar3 + 0x234) = (float)(dVar11 / (double)(longlong)(int)fVar1);
        *(float *)(iVar3 + 0x230) = (float)dVar12;
      }
      if (dVar11 <= (double)*(float *)(iVar3 + 0x230)) {
        *(float *)(iVar3 + 0x210) = (float)dVar9;
                    /* WARNING: Bad instruction - Truncating control flow here */
        halt_baddata();
      }
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

