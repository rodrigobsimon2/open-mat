// rea decompile_all
// name: FUN_82d89648
// address: 0x82d89648
// body: available
// range: 0x82d89648-0x82d8983f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b22f5b7901afb08f9fd5763ad0ebb14d5a7aeb2015094d4ab79f684aab17c108
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_probe/seeds.tsv (sha256 65a5e2bafb7b731416bf1a1b77e82f05ae1ed14f36b9bfa30a9696cda2f113c2: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d89648(undefined8 param_1,undefined8 param_2,ulonglong param_3,int param_4)

{
  bool bVar1;
  int *piVar2;
  longlong lVar3;
  int iVar4;
  undefined8 uVar5;
  longlong lVar6;
  ulonglong uVar7;
  double dVar8;
  
  lVar3 = FUN_82efc908();
  piVar2 = (int *)lVar3;
  dVar8 = (double)func_0x82edf780(lVar3,piVar2[0x1d0d]);
  piVar2[0x1d0e] = (int)(float)dVar8;
  dVar8 = (double)func_0x82edf848(lVar3,param_2,param_3);
  piVar2[0x1d0f] = (int)(float)dVar8;
  lVar6 = (ulonglong)(uint)piVar2[0xc21] + 1;
  dVar8 = (double)func_0x82edf7e8(lVar3,lVar6 - ((ulonglong)(uint)piVar2[0xc21] +
                                                (ulonglong)(lVar6 == 0)));
  piVar2[0x1d10] = (int)(float)dVar8;
  if ((param_3 & 0xffffffff) < 7) {
    bVar1 = (int)param_3 != 0;
    if ((param_3 == 1 && bVar1) || (param_3 == 2 && bVar1)) {
LAB_82d896d0:
      uVar5 = 1;
    }
    else if ((param_3 == 3 && bVar1) || (param_3 == 4 && bVar1)) {
      if (piVar2[0xc1c] != 0) goto LAB_82d896d0;
      uVar5 = 0;
    }
    else if ((param_3 == 5 && bVar1) || (bVar1)) {
      uVar5 = 2;
    }
    else {
      uVar5 = 0;
    }
  }
  else {
    uVar5 = 3;
  }
  dVar8 = (double)func_0x82ee7e08(lVar3,param_2,param_3,uVar5);
  piVar2[0x1d11] = (int)(float)dVar8;
  if (param_4 == 0) goto LAB_82d89788;
  if ((param_3 & 0xffffffff) < 7) {
    bVar1 = (int)param_3 != 0;
    if ((param_3 == 1 && bVar1) || (param_3 == 2 && bVar1)) {
LAB_82d89744:
      uVar5 = 1;
    }
    else if ((param_3 == 3 && bVar1) || (param_3 == 4 && bVar1)) {
      if (piVar2[0xc1c] != 0) goto LAB_82d89744;
      uVar5 = 0;
    }
    else if ((param_3 == 5 && bVar1) || (bVar1)) {
      uVar5 = 2;
    }
    else {
      uVar5 = 0;
    }
  }
  else {
    uVar5 = 3;
  }
  dVar8 = (double)func_0x82ee80b0(lVar3,param_2,param_3,uVar5);
  piVar2[0x1d11] = (int)(float)(dVar8 * (double)(float)piVar2[0x1d11]);
LAB_82d89788:
  uVar7 = 0xffffffffffffffff;
  if (lVar3 != -0x563e) {
    if (*(short *)(piVar2 + 0x1590) == 2) {
      uVar7 = (ulonglong)(uint)piVar2[0xb21];
    }
    else if (((*(short *)(piVar2 + 0x1590) == 3) || (*(short *)((int)piVar2 + 0x5642) == 0x11)) ||
            (*(short *)((int)piVar2 + 0x5642) == 8)) {
      uVar7 = (ulonglong)*(uint *)(piVar2[0x1bb9] + 0x298);
      iVar4 = (**(code **)(*piVar2 + 0x180))(lVar3);
      if (iVar4 != 0) {
        uVar7 = 8 - uVar7;
        uVar7 = uVar7 + ((longlong)((int)uVar7 >> 3) +
                         (ulonglong)((int)uVar7 < 0 && (uVar7 & 7) != 0) & 0x1fffffff) * -8;
      }
    }
  }
  dVar8 = (double)func_0x82edf938(lVar3,param_2,uVar7);
  piVar2[0x1d12] = (int)(float)dVar8;
  piVar2[0x1d13] =
       (int)((float)piVar2[0x1d0e] * (float)piVar2[0x1d10] * (float)piVar2[0x1d11] *
            (float)piVar2[0x1d0f]);
  return;
}

