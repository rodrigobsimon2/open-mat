// rea decompile_all
// name: FUN_829838f8
// address: 0x829838f8
// body: available
// range: 0x829838f8-0x82983c87 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829838f8(undefined8 param_1,undefined8 param_2)

{
  uint uVar1;
  int iVar2;
  int *piVar5;
  ulonglong uVar3;
  ulonglong uVar4;
  int iVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  undefined4 local_60;
  undefined1 local_5c;
  
  piVar5 = (int *)FUN_82efc8f0();
  lVar8 = 0;
  piVar5[0x1b791] = 0;
  piVar5[0x1b794] = 0;
  piVar5[0x1b793] = 0;
  piVar5[0x1b797] = 0;
  piVar5[0x1b796] = 0;
  piVar5[0x1b795] = 0;
  if ((int)param_2 == 0) {
    (**(code **)(*piVar5 + 0xec))();
    (**(code **)(*piVar5 + 0xe8))(piVar5);
    (**(code **)(*piVar5 + 0xf0))(piVar5,1);
    (**(code **)(*piVar5 + 0x100))(piVar5,0);
    piVar5[0x1b792] = 0;
    func_0x828d5820(piVar5,param_2);
    return;
  }
  iVar6 = piVar5[0x1b792];
  if (iVar6 != 4) {
    if (iVar6 == 5) {
      piVar5[0x1b797] = 1;
      func_0x828d5820(piVar5,param_2);
      return;
    }
    if (iVar6 == 6) {
      piVar5[0x1b795] = 1;
      func_0x828d5820(piVar5,param_2);
      return;
    }
    if (iVar6 == 7) {
      piVar5[0x1b796] = 1;
      func_0x828d5820(piVar5,param_2);
      return;
    }
    uVar3 = func_0x82921780(piVar5,3);
    if ((uVar3 & 0xffffffff) == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = func_0x82921030(uVar3,0);
    }
    uVar4 = func_0x82982f68(piVar5);
    iVar6 = piVar5[0x65];
    local_60 = 0;
    local_5c = 0;
    if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) || (iVar6 < 0)) ||
       (*(int *)(DAT_8357498c + 4) <= iVar6)) {
      iVar6 = 0;
    }
    else {
      iVar6 = iVar6 * 8 + *(int *)(DAT_8357498c + 8);
    }
    func_0x8279ff18(&local_60,5,iVar6,4);
    if ((*(byte *)(iVar6 + 6) & 4) == 0) {
      func_0x82980960(&local_60);
    }
    FUN_82906bb0(&local_60,&local_60,piVar5[0x66] != 0);
    lVar7 = lVar8;
    if ((uVar4 & 0xffffffff) != 0) {
      lVar9 = 0;
      iVar6 = func_0x829f6818(uVar4);
      if (0 < iVar6) {
        do {
          iVar6 = func_0x82969588(uVar4,lVar9);
          if ((iVar6 != 0) && (iVar6 != 4)) {
            uVar1 = *(uint *)(iVar6 + 0x14c);
            if (((*(int *)(DAT_8357498c + 8) == 0) ||
                ((*(int *)(DAT_8357498c + 4) == 0 || ((int)uVar1 < 0)))) ||
               (*(int *)(DAT_8357498c + 4) <= (int)uVar1)) {
              lVar7 = 0;
            }
            else {
              lVar7 = ((ulonglong)uVar1 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
            }
            iVar6 = func_0x827a0308(&local_60,lVar7,4);
            lVar7 = lVar9;
            if (iVar6 == 0) break;
          }
          lVar9 = lVar9 + 1;
          iVar6 = func_0x829f6818(uVar4);
          lVar7 = lVar8;
        } while ((int)lVar9 < iVar6);
      }
    }
    if ((uVar3 & 0xffffffff) != 0) {
      func_0x82926d10(uVar3,lVar7,1);
      (**(code **)(*piVar5 + 0xf4))(piVar5);
    }
    if ((((uVar4 & 0xffffffff) != 0) && (iVar6 = func_0x82969588(uVar4,lVar7), iVar6 != 0)) &&
       (iVar6 != 4)) {
      iVar2 = piVar5[0x1b792];
      if (iVar2 == 2) {
        if (*(int *)(iVar6 + 0x150) != 0) {
          piVar5[0x1b793] = 1;
          func_0x828d5820(piVar5,param_2);
          return;
        }
      }
      else if ((iVar2 == 3) && (*(int *)(iVar6 + 0x15c) != 0)) {
        piVar5[0x1b794] = 1;
      }
    }
  }
  func_0x828d5820(piVar5,param_2);
  return;
}

