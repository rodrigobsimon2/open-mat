// rea decompile_all
// name: FUN_82d7b468
// address: 0x82d7b468
// body: available
// range: 0x82d7b468-0x82d7b58b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d7b468(void)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  longlong lVar5;
  int *piVar6;
  double dVar7;
  double dVar8;
  
  iVar2 = FUN_82efc8fc();
  if (*(int *)(iVar2 + 0x6bc8) == 0) {
    dVar7 = (double)(DAT_833c80f0 * DAT_8333a044);
  }
  else {
    dVar7 = (double)func_0x82b989e0(iVar2,1);
  }
  lVar5 = 0;
  puVar4 = (undefined4 *)(iVar2 + 0x6eec);
  piVar6 = (int *)(iVar2 + 0x56b4);
  uVar3 = DAT_8335645c;
  do {
    if (piVar6[1] == 1) {
      if ((uVar3 & 1) == 0) {
        DAT_8335645c = uVar3 | 1;
        DAT_83356458 = -1;
        uVar3 = DAT_8335645c;
      }
      if (*piVar6 == DAT_83356458) goto LAB_82d7b500;
LAB_82d7b52c:
      bVar1 = true;
    }
    else {
LAB_82d7b500:
      if (((piVar6[1] == 2) && (*piVar6 != -1)) || ((piVar6[1] == 3 && (*piVar6 != 0))))
      goto LAB_82d7b52c;
      bVar1 = false;
    }
    if ((bVar1) && (puVar4[-0x47e] != 5)) {
      dVar8 = (double)func_0x82b98b18(iVar2,lVar5);
      func_0x82241188((double)(float)(dVar8 * dVar7),*puVar4);
      uVar3 = DAT_8335645c;
    }
    lVar5 = lVar5 + 1;
    puVar4 = puVar4 + 1;
    piVar6 = piVar6 + 0x14;
    if (0xf < (int)lVar5) {
      return;
    }
  } while( true );
}

