// rea decompile_all
// name: FUN_82d81568
// address: 0x82d81568
// body: available
// range: 0x82d81568-0x82d817c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 489f24eeed766608970dcfb5e49da8c25df4c9c0821b4a6033792560a9448545
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_ik_probe/seeds.tsv (sha256 9739eee7625f677b7c45a8622a01356f7892cb8a383a0514a38b5a0fd7c28ad8: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d81568(undefined8 param_1,longlong param_2,int param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  longlong lVar6;
  longlong lVar7;
  int *piVar8;
  uint *puVar9;
  
  iVar3 = FUN_82efc8f0();
  iVar4 = (int)param_2;
  if ((-1 < iVar4) && (iVar4 < 5)) {
    uVar1 = *(uint *)(iVar3 + 0x6ee4);
    if (((ulonglong)uVar1 != 0) &&
       ((param_4 == -1 || (param_4 == *(int *)(iVar4 * 0xb0 + uVar1 + 0xd34))))) {
      lVar6 = param_2 * 0xb0 + (ulonglong)uVar1;
      iVar2 = (int)lVar6;
      *(undefined4 *)(iVar2 + 0xd30) = 0;
      *(undefined4 *)(iVar2 + 0xd34) = 0xffffffff;
      *(undefined4 *)(iVar2 + 0xdd0) = DAT_8333ab78;
      *(undefined4 *)(iVar2 + 0xdd4) = DAT_8333ab7c;
      *(undefined4 *)(iVar2 + 0xdd8) = DAT_8333ab80;
      func_0x82c1e778(lVar6 + 0xd40);
    }
    puVar9 = (uint *)(iVar3 + 0x6eec);
    lVar6 = 0x10;
    do {
      if ((param_4 == -1) || (param_4 == *(int *)(*puVar9 + (int)(param_2 * 0xb0) + 0xd34))) {
        lVar7 = (ulonglong)*puVar9 + param_2 * 0xb0;
        iVar2 = (int)lVar7;
        *(undefined4 *)(iVar2 + 0xd30) = 0;
        *(undefined4 *)(iVar2 + 0xd34) = 0xffffffff;
        *(undefined4 *)(iVar2 + 0xdd0) = DAT_8333ab78;
        *(undefined4 *)(iVar2 + 0xdd4) = DAT_8333ab7c;
        *(undefined4 *)(iVar2 + 0xdd8) = DAT_8333ab80;
        func_0x82c1e778(lVar7 + 0xd40);
      }
      lVar6 = lVar6 + -1;
      puVar9 = puVar9 + 1;
    } while (lVar6 != 0);
    FUN_82d7dea8(iVar3,param_2);
    if ((param_3 != 0) && ((iVar4 == 0 || (iVar4 == 1)))) {
      if (*(int *)(iVar3 + 0x6ee4) != 0) {
        puVar5 = (undefined4 *)((-(uint)(param_2 == 0) + 0x1d5) * 0xc + *(int *)(iVar3 + 0x6ee4));
        puVar5[1] = 0xffffffff;
        puVar5[2] = 0;
        *puVar5 = 2;
      }
      piVar8 = (int *)(iVar3 + 0x6ee8);
      iVar4 = (-(uint)(param_2 == 0) + 0x1d5) * 0xc;
      lVar6 = 4;
      do {
        iVar2 = piVar8[1] + iVar4;
        *(undefined4 *)(piVar8[1] + iVar4) = 2;
        *(undefined4 *)(iVar2 + 4) = 0xffffffff;
        *(undefined4 *)(iVar2 + 8) = 0;
        puVar5 = (undefined4 *)(piVar8[2] + iVar4);
        puVar5[1] = 0xffffffff;
        puVar5[2] = 0;
        *puVar5 = 2;
        puVar5 = (undefined4 *)(piVar8[3] + iVar4);
        puVar5[1] = 0xffffffff;
        puVar5[2] = 0;
        *puVar5 = 2;
        piVar8 = piVar8 + 4;
        puVar5 = (undefined4 *)(*piVar8 + iVar4);
        puVar5[1] = 0xffffffff;
        puVar5[2] = 0;
        *puVar5 = 2;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
      func_0x82d7e448(iVar3);
      iVar2 = *(int *)(iVar3 + 0x6ee4);
      if (iVar2 != 0) {
        *(undefined4 *)(iVar4 + iVar2) = 0;
        *(undefined4 *)(iVar4 + iVar2 + 4) = 0xffffffff;
        *(undefined4 *)(iVar4 + iVar2 + 8) = 0;
      }
      piVar8 = (int *)(iVar3 + 0x6ee8);
      lVar6 = 4;
      do {
        iVar3 = piVar8[1] + iVar4;
        *(undefined4 *)(piVar8[1] + iVar4) = 0;
        *(undefined4 *)(iVar3 + 4) = 0xffffffff;
        *(undefined4 *)(iVar3 + 8) = 0;
        puVar5 = (undefined4 *)(piVar8[2] + iVar4);
        *puVar5 = 0;
        puVar5[1] = 0xffffffff;
        puVar5[2] = 0;
        puVar5 = (undefined4 *)(piVar8[3] + iVar4);
        *puVar5 = 0;
        puVar5[1] = 0xffffffff;
        puVar5[2] = 0;
        piVar8 = piVar8 + 4;
        puVar5 = (undefined4 *)(*piVar8 + iVar4);
        *puVar5 = 0;
        puVar5[1] = 0xffffffff;
        puVar5[2] = 0;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
    }
  }
  return;
}

