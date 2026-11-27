// rea decompile_all
// name: FUN_8296b398
// address: 0x8296b398
// body: available
// range: 0x8296b398-0x8296b54f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 348a6032771226ab2a14750f881bd65a2957158612cf2cb72544f52cc26b3b5e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x8296b54c to 0x82efc93c FUN_82efc93c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/alist_flow_probe/seeds.tsv (sha256 14a7f77e8be22b4f3d89b4314e8f36ef29364f87b4cccd11c545abf96329da17: 15 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 14 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8296b398(void)

{
  ulonglong uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  undefined1 *puVar8;
  
  uVar1 = FUN_82efc8ec();
  FUN_82efca20(0xffffffff8344a2e0,0,0x4e);
  lVar7 = 0;
  puVar8 = &DAT_8344a2e2;
  do {
    iVar6 = (int)uVar1;
    if ((iVar6 < 0) || (9 < iVar6)) {
      iVar5 = 0;
    }
    else {
      iVar5 = *(int *)((int)((uVar1 + 0x5f & 0xffffffff) << 2) + DAT_83574a08);
    }
    iVar5 = *(int *)(iVar5 + 0x7248);
    iVar2 = func_0x82ef17a8(DAT_83577768,lVar7 + -0x7ccd9950,iVar5);
    if (iVar2 != 0) {
      if (*(int *)((iVar2 + 1) * 0x20 + iVar5) != 0) {
        iVar5 = (int)(uVar1 ^ 1);
        if ((iVar5 < 0) || (9 < iVar5)) {
          iVar5 = 0;
        }
        else {
          iVar5 = *(int *)((int)(((uVar1 ^ 1) + 0x5f & 0xffffffff) << 2) + DAT_83574a08);
        }
        puVar3 = (undefined1 *)
                 func_0x8296afe8(0xffffffff82100b54,lVar7 + -0x7ccd98f0,
                                 *(undefined4 *)(iVar5 + 0x7248));
        if (puVar3 == (undefined1 *)0x0) {
          if ((iVar6 < 0) || (9 < iVar6)) {
            iVar6 = 0;
          }
          else {
            iVar6 = *(int *)((int)((uVar1 + 0x5f & 0xffffffff) << 2) + DAT_83574a08);
          }
          iVar5 = *(int *)(iVar6 + 0x7248);
          iVar2 = func_0x82ef17a8(DAT_83577768,lVar7 + -0x7ccd9950,iVar5);
          puVar4 = (undefined2 *)func_0x82b97330(iVar6,*(undefined4 *)((iVar2 + 1) * 0x20 + iVar5));
          func_0x8296b2e8(*puVar4,puVar4[2],puVar8 + -2);
        }
        else {
          puVar8[-2] = *puVar3;
          puVar8[-1] = puVar3[1];
          *puVar8 = puVar3[2];
          puVar8[1] = (puVar3[3] == '0') + '0';
          puVar8[2] = puVar3[4];
          puVar8[3] = puVar3[5];
        }
      }
    }
    puVar8 = puVar8 + 6;
    lVar7 = lVar7 + 7;
  } while ((int)puVar8 < -0x7cbb5cd0);
  FUN_82efc93c();
  return;
}

