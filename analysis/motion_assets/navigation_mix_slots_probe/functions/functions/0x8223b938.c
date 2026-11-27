// rea decompile_all
// name: FUN_8223b938
// address: 0x8223b938
// body: available
// range: 0x8223b938-0x8223bb77 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8223b938(int *param_1)

{
  int iVar1;
  undefined8 *puVar2;
  int *piVar3;
  longlong lVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  if (((param_1[0x42] == 0) || (param_1[0x45] != 1)) && (param_1[0x87] == 0)) {
    (**(code **)(*param_1 + 0x3c))(param_1);
  }
  if (param_1[0x85] == 0) {
    dVar9 = (double)(float)param_1[0x72];
    dVar8 = 0.0;
    dVar7 = 1.0;
    dVar6 = dVar8;
    if (param_1[0x86] != 0) {
      dVar5 = (double)(float)param_1[0x73];
      dVar10 = (double)((float)param_1[0x75] + (float)param_1[0x74]);
      if ((double)((float)param_1[0x75] + (float)param_1[0x74]) < 0.0) {
        dVar10 = dVar8;
      }
      dVar6 = dVar7;
      if (dVar10 < dVar5) {
        dVar6 = (double)(float)(dVar10 / dVar5);
      }
      if (dVar9 < dVar5) {
        dVar9 = dVar5;
      }
    }
    param_1[0x44] = 0;
    param_1[0x75] = 0;
    param_1[0x72] = param_1[0x71];
    param_1[0x78] = param_1[0x78] >> 1;
    param_1[0x74] = 0;
    param_1[0x46] = -1;
    param_1[0x73] = (int)(float)dVar9;
    if (param_1[0x48] != -1) {
      param_1[0x46] = param_1[0x48];
      param_1[0x48] = -1;
    }
    if (param_1[0x47] != -1) {
      param_1[0x46] = param_1[0x47];
      param_1[0x47] = -1;
    }
    iVar1 = param_1[0x46];
    uStack_20 = 0x3f000000;
    uStack_1c = 0x3f000000;
    if (iVar1 == -1) {
      iVar1 = param_1[0x45];
    }
    iVar1 = entry(param_1 + 0x4c,iVar1,&uStack_20);
    if (param_1[100] != 0) {
      piVar3 = param_1 + 0x62;
      puVar2 = (undefined8 *)(iVar1 + -8);
      lVar4 = 6;
      do {
        piVar3 = piVar3 + 2;
        puVar2 = puVar2 + 1;
        *puVar2 = *(undefined8 *)piVar3;
        lVar4 = lVar4 + -1;
      } while (lVar4 != 0);
      param_1[100] = 0;
      param_1[0x6a] = (int)(float)dVar8;
      param_1[0x69] = (int)(float)dVar8;
      param_1[0x68] = (int)(float)dVar8;
      param_1[0x6b] = (int)(float)dVar7;
      param_1[0x6e] = (int)(float)dVar8;
      param_1[0x6d] = (int)(float)dVar8;
      param_1[0x6c] = (int)(float)dVar8;
      param_1[0x6f] = (int)(float)dVar7;
    }
    if (param_1[0x58] != 0) {
      piVar3 = param_1 + 0x56;
      puVar2 = (undefined8 *)(iVar1 + -8);
      lVar4 = 6;
      do {
        piVar3 = piVar3 + 2;
        puVar2 = puVar2 + 1;
        *puVar2 = *(undefined8 *)piVar3;
        lVar4 = lVar4 + -1;
      } while (lVar4 != 0);
      param_1[0x58] = 0;
      param_1[0x5e] = (int)(float)dVar8;
      param_1[0x5d] = (int)(float)dVar8;
      param_1[0x5c] = (int)(float)dVar8;
      param_1[0x5f] = (int)(float)dVar7;
      param_1[0x62] = (int)(float)dVar8;
      param_1[0x61] = (int)(float)dVar8;
      param_1[0x60] = (int)(float)dVar8;
      param_1[99] = (int)(float)dVar7;
    }
    if (param_1[0x86] != 0) {
      dVar9 = (double)(float)param_1[0x73];
      if (dVar8 < dVar9) {
        dVar9 = (double)(float)(dVar9 * dVar6);
      }
      param_1[0x74] = (int)(float)dVar9;
    }
    dVar6 = (double)func_0x8223a920(param_1);
    param_1[0x70] = (int)(float)dVar6;
  }
  param_1[0x85] = 0;
  param_1[0x86] = 0;
  param_1[0x87] = 0;
  param_1[0x7b] = param_1[0x7c];
  param_1[0x7c] = param_1[0x7d];
  func_0x8223f578(param_1);
  return;
}

