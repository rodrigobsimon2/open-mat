// rea decompile_all
// name: FUN_8223dde0
// address: 0x8223dde0
// body: available
// range: 0x8223dde0-0x8223df23 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b22f5b7901afb08f9fd5763ad0ebb14d5a7aeb2015094d4ab79f684aab17c108
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_probe/seeds.tsv (sha256 65a5e2bafb7b731416bf1a1b77e82f05ae1ed14f36b9bfa30a9696cda2f113c2: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_8223dde0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
            undefined8 param_5,int param_6)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  double extraout_f1;
  double dVar5;
  
  piVar2 = (int *)FUN_82efc8fc();
  if ((DAT_8335645c & 1) == 0) {
    DAT_8335645c = DAT_8335645c | 1;
    DAT_83356458 = -1;
  }
  iVar4 = (int)param_2;
  if ((iVar4 != DAT_83356458) && (piVar1 = (int *)piVar2[0x9e], piVar1 != (int *)0x0)) {
    dVar5 = extraout_f1;
    iVar3 = (**(code **)(*piVar1 + 8))(piVar1,param_2,param_3,param_4);
    *(undefined1 *)(piVar2 + 0xb1) = 0;
    if (iVar3 != -1) {
      func_0x8223a2b0(piVar2);
      (**(code **)(*piVar2 + 0x5c))(piVar2);
      piVar2[0xac] = 0;
      if ((piVar2[0xa5] == iVar4) && (piVar2[0xa6] == (int)param_3)) {
        piVar2[0xad] = piVar2[0xad] + 1;
      }
      else {
        piVar2[0xad] = 0;
      }
      piVar2[0xa1] = (int)(float)dVar5;
      piVar2[0x9f] = iVar3;
      piVar2[0xa8] = iVar4;
      piVar2[0xa9] = (int)param_3;
      piVar2[0xaa] = (int)param_4;
      piVar2[0xa4] = 0;
      piVar2[0xa2] = 0;
      piVar2[0xa3] = 0;
      piVar2[0x1f] = piVar2[0x1f] | 8;
      piVar2[0xab] = 0;
      piVar2[0xae] = param_6;
      return 1;
    }
    *(undefined1 *)(piVar2 + 0xb1) = 1;
  }
  return 0;
}

