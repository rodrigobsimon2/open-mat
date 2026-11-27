// rea decompile_all
// name: FUN_82ef3920
// address: 0x82ef3920
// body: available
// range: 0x82ef3920-0x82ef3c9b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 88bac315c0c38eb59aeae53298db4899eb8af8608a74abe198d839d75e48fd82
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ef3c98 to 0x82efc928 FUN_82efc928 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/convert_probe/seeds.tsv (sha256 1bead33fccdaa1c87ff52cd8a38690beb886ccd0800cb2cafe7a0556fdcb3a13: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef3920(undefined8 param_1,uint *param_2,int param_3)

{
  char cVar1;
  uint uVar2;
  int *piVar3;
  int *piVar4;
  undefined8 uVar5;
  int iVar9;
  longlong lVar6;
  ulonglong uVar7;
  int iVar10;
  undefined4 uVar11;
  int iVar12;
  ulonglong uVar8;
  undefined1 *puVar13;
  char cVar18;
  longlong lVar14;
  undefined4 *puVar16;
  char *pcVar17;
  longlong lVar15;
  ulonglong uVar19;
  longlong lVar20;
  char local_b0;
  char local_af [3];
  undefined4 local_ac;
  undefined4 local_a8 [2];
  undefined4 local_a0;
  char local_9c;
  int *local_98;
  uint local_94;
  
  uVar5 = FUN_82efc8d8();
  param_2 = (uint *)*param_2;
  uVar19 = ZEXT48(param_2);
  func_0x82ef3800(&local_98,local_af);
  iVar12 = 0;
  do {
    cVar18 = *(char *)(iVar12 + param_3);
    if ('\0' < cVar18) {
      cVar18 = cVar18 + -1;
    }
    local_b0 = cVar18;
    if ((((-1 < cVar18) && (iVar9 = func_0x82ef45b8(DAT_83577bac,iVar12), iVar9 != 0)) &&
        ((DAT_83574902 != '\0' || (*(char *)(iVar9 + 0x28) != '\x01')))) &&
       (lVar6 = func_0x82ef43f8(DAT_83577ba8,*(undefined4 *)(iVar9 + 4)), (int)lVar6 != -1)) {
      while ((uVar7 = func_0x82ef4398(DAT_83577ba8,lVar6), (uVar7 & 0xffffffff) != 0 &&
             (*(int *)uVar7 == *(int *)(iVar9 + 4)))) {
        local_a8[0] = 0;
        lVar14 = (ulonglong)(uint)((int *)uVar7)[1] - 1;
        local_ac = (undefined4)lVar14;
        puVar16 = &local_ac;
        if (lVar14 < 1) {
          puVar16 = local_a8;
        }
        local_af[0] = (char)*puVar16;
        pcVar17 = local_af;
        if (cVar18 <= local_af[0]) {
          pcVar17 = &local_b0;
        }
        lVar14 = uVar7 + 0x10;
        cVar1 = *pcVar17;
        iVar10 = func_0x82ef1738(uVar5,lVar14,uVar19);
        if (iVar10 == 0) {
          local_a0 = (undefined4)lVar6;
          local_9c = cVar1;
          func_0x82ef3878(&local_98,local_98,&local_a0);
          lVar6 = lVar6 + 1;
        }
        else {
          lVar15 = uVar7 + 7;
          puVar13 = (undefined1 *)(iVar10 + 7);
          lVar20 = 6;
          do {
            lVar15 = lVar15 + 1;
            puVar13 = puVar13 + 1;
            *puVar13 = *(undefined1 *)lVar15;
            lVar20 = lVar20 + -1;
          } while (lVar20 != 0);
          *(undefined1 *)(iVar10 + 0xe) = 0x30;
          lVar14 = lVar14 + -1;
          *(char *)(iVar10 + 0xf) = cVar1 + '0';
          puVar13 = (undefined1 *)(iVar10 + -1);
          lVar15 = 6;
          do {
            lVar14 = lVar14 + 1;
            puVar13 = puVar13 + 1;
            *puVar13 = *(undefined1 *)lVar14;
            lVar15 = lVar15 + -1;
          } while (lVar15 != 0);
          uVar11 = FUN_82ef2aa8(DAT_8357776c,iVar10 + 8,1);
          *(undefined4 *)(iVar10 + 0x1c) = uVar11;
          lVar6 = lVar6 + 1;
        }
      }
    }
    iVar12 = iVar12 + 1;
  } while (iVar12 < 0x200);
  if ((ulonglong)local_94 != 0) {
    uVar2 = *param_2;
    lVar6 = ((ulonglong)uVar2 & 0x7ffffff) * 0x20;
    uVar7 = (ulonglong)local_94 + (ulonglong)uVar2;
    lVar14 = lVar6 + 4;
    iVar12 = func_0x8279d3b0();
    if (iVar12 == 0) {
      uVar8 = func_0x8279dd90(lVar6 + 0x13U >> 4,2);
    }
    else {
      uVar8 = func_0x8279cf88(lVar14);
    }
    FUN_82efca20(uVar8,0,lVar14);
    FUN_82efcac0(uVar8,uVar19,lVar14);
    func_0x8279dfd0(uVar19,2);
    lVar15 = (uVar7 & 0x7ffffff) * 0x20;
    lVar20 = lVar15 + 4;
    iVar12 = func_0x8279d3b0();
    if (iVar12 == 0) {
      uVar19 = func_0x8279dd90(lVar15 + 0x13U >> 4,2);
    }
    else {
      uVar19 = func_0x8279cf88(lVar20);
    }
    FUN_82efca20(uVar19,0,lVar14);
    FUN_82efcac0(uVar19,uVar8,lVar20);
    if ((uVar8 & 0xffffffff) != 0) {
      func_0x8279dfd0(uVar8,2);
    }
    piVar4 = local_98;
    *(undefined4 *)uVar19 = (int)uVar7;
    piVar3 = (int *)*local_98;
    if (piVar3 != local_98) {
      lVar6 = lVar6 + uVar19 + 0xc;
      do {
        cVar18 = *(char *)(piVar3 + 3);
        iVar12 = func_0x82ef4398(DAT_83577ba8,piVar3[2]);
        if (iVar12 == 0) break;
        puVar13 = (undefined1 *)(iVar12 + 7);
        lVar14 = lVar6 + -1;
        lVar15 = 6;
        do {
          puVar13 = puVar13 + 1;
          lVar14 = lVar14 + 1;
          *(undefined1 *)lVar14 = *puVar13;
          lVar15 = lVar15 + -1;
        } while (lVar15 != 0);
        iVar9 = (int)lVar6;
        *(undefined1 *)(iVar9 + 6) = 0x30;
        puVar13 = (undefined1 *)(iVar12 + 0xf);
        *(char *)(iVar9 + 7) = cVar18 + '0';
        lVar14 = lVar6 + -9;
        lVar15 = 6;
        do {
          puVar13 = puVar13 + 1;
          lVar14 = lVar14 + 1;
          *(undefined1 *)lVar14 = *puVar13;
          lVar15 = lVar15 + -1;
        } while (lVar15 != 0);
        uVar11 = FUN_82ef2aa8(DAT_8357776c,lVar6,1);
        *(undefined4 *)(iVar9 + 0x14) = uVar11;
        piVar3 = (int *)*piVar3;
        lVar6 = lVar6 + 0x20;
      } while (piVar3 != piVar4);
    }
  }
  func_0x82ef3788(&local_98);
  func_0x82ef3788(&local_98);
  func_0x8279dfd0(local_98,1);
  FUN_82efc928(uVar19);
  return;
}

