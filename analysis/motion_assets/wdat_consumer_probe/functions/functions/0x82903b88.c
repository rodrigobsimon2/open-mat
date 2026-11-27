// rea decompile_all
// name: entry
// address: 0x82903b88
// body: available
// range: 0x82903b88-0x829041c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,ulonglong param_2,undefined8 param_3,int param_4,int param_5,
          int param_6,int param_7,undefined8 param_8)

{
  char cVar1;
  int iVar2;
  bool bVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 in_stack_00000054;
  int in_stack_0000005c;
  int *in_stack_00000064;
  undefined1 uStack_90;
  undefined1 uStack_8f;
  undefined1 uStack_8e;
  undefined1 uStack_8d;
  undefined1 uStack_8c;
  undefined1 uStack_8b;
  undefined1 auStack_80 [128];
  
  piVar4 = (int *)FUN_82efc8e8();
  if (*(char *)(param_7 + 3) ==
      (char)((*(int *)((int)((param_2 + 0x80 & 0xffffffff) << 2) + in_stack_0000005c) != 1) + '0'))
  {
    iVar10 = 0;
    bVar3 = false;
    iVar6 = 0;
    iVar2 = (int)param_3;
    if (*piVar4 == 2) {
      func_0x82ef9638(auStack_80,param_3,param_8,*(char *)(param_6 + 3) == '1');
      iVar5 = func_0x82a77658(auStack_80);
      if (iVar5 == 0) {
        iVar6 = func_0x82ef8fc8(auStack_80);
        if (iVar6 != 0) {
          return;
        }
        iVar5 = 0;
        iVar6 = *(int *)((int)((param_2 & 0xffffffff) << 2) + in_stack_0000005c);
        if (0 < *in_stack_00000064) {
          piVar4 = (int *)0x83445964;
          do {
            iVar7 = *piVar4;
            if ((((((*(char *)(iVar7 + 6) == *(char *)(iVar2 + 6)) &&
                   (*(char *)(iVar7 + 7) == *(char *)(iVar2 + 7))) &&
                  (*(char *)(iVar7 + 8) == *(char *)(iVar2 + 8))) &&
                 ((*(char *)(iVar7 + 10) == *(char *)(iVar2 + 10) &&
                  (*(char *)(iVar7 + 0xb) == *(char *)(iVar2 + 0xb))))) &&
                (((((cVar1 = *(char *)(iVar7 + 9), cVar1 == 'I' && (*(char *)(iVar2 + 9) == 'J')) ||
                   ((cVar1 == 'K' && (*(char *)(iVar2 + 9) == 'L')))) ||
                  ((cVar1 == 'J' && (*(char *)(iVar2 + 9) == 'I')))) ||
                 ((cVar1 == 'L' && (*(char *)(iVar2 + 9) == 'K')))))) && (piVar4[1] == iVar6)) {
              *(undefined4 *)(iVar5 * 0x24 + -0x7cbba694) = 1;
              return;
            }
            iVar5 = iVar5 + 1;
            piVar4 = piVar4 + 9;
          } while (iVar5 < *in_stack_00000064);
        }
        bVar3 = true;
      }
    }
    iVar5 = *(int *)(param_4 + 0x7248);
    if (bVar3) {
      func_0x82ef9638(auStack_80,param_3,param_8,*(char *)(param_6 + 3) == '1');
      uStack_90 = 0;
      uStack_8f = 0;
      uStack_8e = 0;
      uStack_8d = 0;
      uStack_8c = 0;
      uStack_8b = 0;
      func_0x82ef9098(auStack_80,&uStack_90);
      iVar7 = func_0x82ef8b68(uRam83577bb4,&uStack_90);
      if (0 < *in_stack_00000064) {
        piVar4 = (int *)0x83445964;
        do {
          if (*piVar4 == iVar7) {
            return;
          }
          iVar10 = iVar10 + 1;
          piVar4 = piVar4 + 9;
        } while (iVar10 < *in_stack_00000064);
      }
      iVar8 = FUN_82ef17a8(DAT_83577768,iVar7,iVar5);
      iVar10 = iVar8 * 0x20 + iVar5;
      if (((*(int *)(iVar10 + 0x1c) != 0) &&
          (iVar9 = *(int *)(*(int *)(iVar10 + 0x1c) + 0x14), iVar9 != 0)) ||
         (iVar9 = *(int *)(iVar10 + 0x20), iVar9 != 0)) {
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbba6b0) = iVar8;
        iVar5 = param_5 * 0x20 + iVar5;
        *(uint *)(*in_stack_00000064 * 0x24 + -0x7cbba6ac) = *(uint *)(iVar7 + 0xc) / 0x640;
        *(uint *)(*in_stack_00000064 * 0x24 + -0x7cbba6a8) = (*(uint *)(iVar7 + 0xc) >> 4) % 100;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbba6a4) = iVar10 + 4;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbba6a0) = iVar9;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbba69c) = iVar7;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbba698) = iVar6;
        *(undefined4 *)(*in_stack_00000064 * 0x24 + -0x7cbba690) = in_stack_00000054;
        if ((*(int *)(iVar5 + 0x1c) == 0) ||
           (iVar10 = *(int *)(*(int *)(iVar5 + 0x1c) + 0x14), iVar10 == 0)) {
          iVar10 = *(int *)(iVar5 + 0x20);
        }
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbb82b0) = param_5;
        *(uint *)(*in_stack_00000064 * 0x24 + -0x7cbb82ac) = *(uint *)(iVar2 + 0xc) / 0x640;
        *(uint *)(*in_stack_00000064 * 0x24 + -0x7cbb82a8) = (*(uint *)(iVar2 + 0xc) >> 4) % 100;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbb82a4) = iVar5 + 4;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbb82a0) = iVar10;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbb829c) = iVar2;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbb8298) = iVar6;
        *(undefined4 *)(*in_stack_00000064 * 0x24 + -0x7cbb8290) = in_stack_00000054;
        *in_stack_00000064 = *in_stack_00000064 + 1;
      }
    }
    else {
      iVar5 = param_5 * 0x20 + iVar5;
      if (((*(int *)(iVar5 + 0x1c) != 0) &&
          (iVar10 = *(int *)(*(int *)(iVar5 + 0x1c) + 0x14), iVar10 != 0)) ||
         (iVar10 = *(int *)(iVar5 + 0x20), iVar10 != 0)) {
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbba6b0) = param_5;
        *(uint *)(*in_stack_00000064 * 0x24 + -0x7cbba6ac) = *(uint *)(iVar2 + 0xc) / 0x640;
        *(uint *)(*in_stack_00000064 * 0x24 + -0x7cbba6a8) = (*(uint *)(iVar2 + 0xc) >> 4) % 100;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbba6a4) = iVar5 + 4;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbba6a0) = iVar10;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbba69c) = iVar2;
        *(int *)(*in_stack_00000064 * 0x24 + -0x7cbba698) = iVar6;
        *(undefined4 *)(*in_stack_00000064 * 0x24 + -0x7cbba690) = in_stack_00000054;
        iVar6 = *in_stack_00000064 * 0x24;
        *(undefined4 *)(iVar6 + -0x7cbb82a4) = 0;
        *(undefined4 *)(iVar6 + -0x7cbb82a0) = 0;
        *(undefined4 *)(iVar6 + -0x7cbb829c) = 0;
        *(undefined4 *)(iVar6 + -0x7cbb8298) = 0;
        *(undefined4 *)(iVar6 + -0x7cbb82b0) = 0xffffffff;
        *(undefined4 *)(iVar6 + -0x7cbb82ac) = 0xffffffff;
        *(undefined4 *)(iVar6 + -0x7cbb82a8) = 0xffffffff;
        *(undefined4 *)(iVar6 + -0x7cbb8294) = 0;
        *(undefined4 *)(iVar6 + -0x7cbb8290) = 0;
        *in_stack_00000064 = *in_stack_00000064 + 1;
      }
    }
  }
  return;
}

