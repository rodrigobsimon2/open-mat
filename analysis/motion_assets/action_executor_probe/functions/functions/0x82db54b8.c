// rea decompile_all
// name: FUN_82db54b8
// address: 0x82db54b8
// body: available
// range: 0x82db54b8-0x82db57fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af3a26b0031e67cbfffdd72a0498c6ef40c9fe47257d062346913ec4935d6fab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_executor_probe/seeds.tsv (sha256 b6a16685feb7c429ddca7a8535072c46a9d63aef5a0af432f7e3b3f81987e43d: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82db54b8(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  int iVar4;
  int iVar5;
  int iVar6;
  longlong lVar2;
  undefined8 uVar3;
  int iVar7;
  undefined8 uVar8;
  
  iVar4 = FUN_82efc908();
  iVar6 = *(int *)(*(int *)(iVar4 + 4) + 0x6ee4);
  iVar5 = func_0x822c2840();
  if ((((iVar5 != 0) && (*(short *)(iVar5 + 10) == 600)) ||
      (*(int *)(*(int *)(*(int *)(iVar4 + 4) + 0x6ee4) + 0xbc0) != 0)) ||
     ((*(int *)(iVar6 + 0x580) != 0 || (uVar8 = 0, *(int *)(iVar6 + 0x57c) != 0)))) {
    uVar8 = 1;
  }
  if ((int)param_2 == 0) {
    bVar1 = *(int *)(*(int *)(iVar4 + 4) + 0xefc) != 0;
    if ((iVar5 != 0) && ((*(short *)(iVar5 + 10) == 0x259 || (*(short *)(iVar5 + 10) == 0x26a)))) {
      bVar1 = true;
    }
    iVar6 = func_0x82b9ed88(*(int *)(iVar4 + 4),10,1,1);
    if (((iVar6 != 0) && (iVar6 = func_0x82b8f880(*(undefined4 *)(iVar4 + 4),10), iVar6 != 0)) &&
       (*(short *)(iVar6 + 10) == 0x26d)) {
      bVar1 = true;
      param_2 = 1;
    }
    iVar6 = func_0x82ba4c68(*(undefined4 *)(iVar4 + 4));
    if ((((iVar6 != 0) && (*(int *)(iVar6 + 0xbc0) == 0)) && (*(int *)(iVar6 + 0x580) == 0)) &&
       (((*(int *)(iVar6 + 0x57c) == 0 && (*(int *)(iVar6 + 0x88) == 0)) &&
        ((*(int *)(iVar6 + 0x588) == 0 &&
         ((iVar6 = func_0x822c1278(*(undefined4 *)(iVar4 + 4),iVar6 + 0x330), iVar6 != 0 &&
          (*(short *)(iVar6 + 10) == 0x262)))))))) {
      bVar1 = true;
    }
    iVar6 = func_0x82ba4bd8(*(undefined4 *)(iVar4 + 4));
    if (((((iVar6 != 0) && (*(int *)(iVar6 + 0xbc0) == 0)) && (*(int *)(iVar6 + 0x580) == 0)) &&
        ((*(int *)(iVar6 + 0x57c) == 0 && (*(int *)(iVar6 + 0x88) == 0)))) || (bVar1)) {
      func_0x82baa568(*(undefined4 *)(iVar4 + 4),0xb,param_2);
      return 0;
    }
  }
  else if ((((int)param_2 == 1) && (iVar6 = func_0x82ba4bd8(*(undefined4 *)(iVar4 + 4)), iVar6 != 0)
           ) && ((*(int *)(iVar6 + 0xbc0) == 0 &&
                 (((*(int *)(iVar6 + 0x580) == 0 && (*(int *)(iVar6 + 0x57c) == 0)) &&
                  (*(int *)(iVar6 + 0x88) == 0)))))) {
    return 0;
  }
  iVar6 = func_0x82ec55c0(iVar4);
  if ((*(float *)(iVar6 + 0x3c78) <= 0.0) &&
     (((iVar6 = func_0x82b9ed88(*(undefined4 *)(iVar4 + 4),10,0,1), iVar6 == 0 ||
       (iVar6 = func_0x82b8f880(*(undefined4 *)(iVar4 + 4),10), iVar6 == 0)) ||
      (*(short *)(iVar6 + 10) != 0x26d)))) {
    iVar6 = func_0x822c1278((ulonglong)*(uint *)(iVar4 + 4),(ulonglong)*(uint *)(iVar4 + 4) + 0x5654
                           );
    lVar2 = func_0x82ec55c0(iVar4);
    uVar3 = func_0x82ec55c0(iVar4);
    iVar5 = func_0x822c1278(uVar3,lVar2 + 0x5654);
    iVar7 = func_0x82db1668(*(undefined4 *)(iVar4 + 4));
    if ((((iVar7 == 0) &&
         ((iVar6 == 0 || ((*(short *)(iVar6 + 10) != 0x25f && (*(short *)(iVar6 + 10) != 0x26b))))))
        && ((iVar5 == 0 || ((*(short *)(iVar5 + 10) != 0x25f && (*(short *)(iVar5 + 10) != 0x26b))))
           )) && ((iVar4 = func_0x82db4608(*(undefined4 *)(iVar4 + 4)), iVar4 == 0 &&
                  ((iVar6 == 0 ||
                   ((*(short *)(iVar6 + 10) != 0x25e && (*(short *)(iVar6 + 10) != 0x26e)))))))) {
      if (iVar5 == 0) {
        return uVar8;
      }
      if ((*(short *)(iVar5 + 10) != 0x25e) && (*(short *)(iVar5 + 10) != 0x26e)) {
        return uVar8;
      }
    }
  }
  return 0;
}

