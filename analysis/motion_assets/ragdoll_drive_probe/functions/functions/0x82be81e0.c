// rea decompile_all
// name: FUN_82be81e0
// address: 0x82be81e0
// body: available
// range: 0x82be81e0-0x82be84e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be81e0(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  longlong lVar5;
  undefined4 *puVar6;
  int *piVar7;
  
  iVar3 = FUN_82efc904();
  lVar5 = 6;
  puVar6 = (undefined4 *)(iVar3 + 0xd3ec);
  do {
    piVar7 = (int *)puVar6[1];
    if (piVar7 != (int *)0x0) {
      (**(code **)(*piVar7 + 4))(piVar7,1);
    }
    lVar5 = lVar5 + -1;
    puVar6 = puVar6 + 1;
    *puVar6 = 0;
  } while (lVar5 != 0);
  iVar1 = *(int *)(iVar3 + 0xbb7c);
  if (iVar1 != 0) {
    func_0x8279dfd0(iVar1,2);
  }
  *(int *)(iVar3 + 0xbb7c) = 0;
  iVar1 = *(int *)(iVar3 + 0xd408);
  if (iVar1 != 0) {
    func_0x8279dfd0(iVar1,1);
  }
  *(int *)(iVar3 + 0xd408) = 0;
  iVar1 = *(int *)(iVar3 + 0xbb78);
  if (iVar1 != 0) {
    func_0x8279dfd0(iVar1,1);
  }
  *(int *)(iVar3 + 0xbb78) = 0;
  *(undefined4 *)(iVar3 + 0xbb70) = 0;
  if ((*(uint *)(iVar3 + 0xbb74) & 0x80000000) == 0) {
    (**(code **)(PTR_DAT_8327bccc + 0x10))
              (0xffffffff8327bccc,*(undefined4 *)(iVar3 + 0xbb6c),*(uint *)(iVar3 + 0xbb74) << 2);
  }
  *(undefined4 *)(iVar3 + 0xbb6c) = 0;
  *(undefined4 *)(iVar3 + 0xbb74) = 0x80000000;
  puVar6 = *(undefined4 **)(iVar3 + 0xbb68);
  if (puVar6 != (undefined4 *)0x0) {
    (**(code **)*puVar6)(puVar6,1);
  }
  *(int *)(iVar3 + 0xbb68) = 0;
  lVar5 = 4;
  puVar6 = (undefined4 *)(iVar3 + 0xbb54);
  do {
    puVar2 = (undefined4 *)puVar6[1];
    if (puVar2 != (undefined4 *)0x0) {
      (**(code **)*puVar2)(puVar2,1);
    }
    lVar5 = lVar5 + -1;
    puVar6 = puVar6 + 1;
    *puVar6 = 0;
  } while (lVar5 != 0);
  piVar7 = (int *)(iVar3 + 0x114);
  lVar5 = 0x1b;
  do {
    if (*piVar7 != -1) {
      iVar1 = *(int *)(*(int *)(*(int *)(iVar3 + 0xc) + 0x20) + *piVar7 * 4);
      if (iVar1 < 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = *(undefined4 *)(iVar1 * 4 + *(int *)(*(int *)(iVar3 + 0xc) + 8));
      }
      func_0x825a0428(uVar4,iVar3 + 0xbb3c);
    }
    lVar5 = lVar5 + -1;
    piVar7 = piVar7 + 1;
  } while (lVar5 != 0);
  if (*(int *)(iVar3 + 0xec) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0xec),2);
  }
  *(undefined4 *)(iVar3 + 0xec) = 0;
  if (*(int *)(iVar3 + 0xf0) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0xf0),2);
  }
  *(undefined4 *)(iVar3 + 0xf0) = 0;
  if (*(int *)(iVar3 + 0xf4) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0xf4),2);
  }
  *(undefined4 *)(iVar3 + 0xf4) = 0;
  if (*(int *)(iVar3 + 0xf8) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0xf8),2);
  }
  *(undefined4 *)(iVar3 + 0xf8) = 0;
  if (*(int *)(iVar3 + 0x108) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0x108),2);
  }
  *(undefined4 *)(iVar3 + 0x108) = 0;
  if (*(int *)(iVar3 + 0x10c) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0x10c),2);
  }
  puVar6 = (undefined4 *)(iVar3 + 0xf8);
  *(undefined4 *)(iVar3 + 0x10c) = 0;
  lVar5 = 2;
  do {
    if (puVar6[1] != 0) {
      func_0x8279dfd0(puVar6[1],2);
    }
    lVar5 = lVar5 + -1;
    puVar6 = puVar6 + 1;
    *puVar6 = 0;
  } while (lVar5 != 0);
  puVar6 = *(undefined4 **)(iVar3 + 0xbf60);
  if (puVar6 != (undefined4 *)0x0) {
    (**(code **)*puVar6)(puVar6,1);
  }
  *(int *)(iVar3 + 0xbf60) = 0;
  lVar5 = 0x1b;
  puVar6 = (undefined4 *)(iVar3 + 0xd7b0);
  *(undefined4 *)(iVar3 + 0xd7a0) = 0;
  *(undefined4 *)(iVar3 + 0xd7a4) = 0;
  *(undefined4 *)(iVar3 + 0xd7a8) = 0;
  *(undefined4 *)(iVar3 + 0xd7b0) = 0x3f800000;
  do {
    puVar6[4] = 0;
    puVar6[5] = 0;
    puVar6[6] = 0;
    puVar6[7] = 0;
    puVar6[8] = 0x3f800000;
    puVar6[9] = 0x3f800000;
    puVar6[10] = 0x3f800000;
    puVar6[0xb] = 0x3f800000;
    puVar6 = puVar6 + 0xc;
    *puVar6 = 0;
    lVar5 = lVar5 + -1;
  } while (lVar5 != 0);
  *(undefined4 *)(iVar3 + 0xdcd0) = 0;
  *(undefined4 *)(iVar3 + 0xdcd4) = 1;
  return;
}

