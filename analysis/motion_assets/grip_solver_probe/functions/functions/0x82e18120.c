// rea decompile_all
// name: FUN_82e18120
// address: 0x82e18120
// body: available
// range: 0x82e18120-0x82e1829f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82e18120(undefined8 param_1,longlong param_2,int param_3,ulonglong param_4)

{
  float *pfVar1;
  undefined4 *puVar2;
  int in_r0;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar7 [16];
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 local_50 [16];
  undefined8 local_40;
  undefined8 local_38;
  
  iVar3 = FUN_82efc908();
  iVar4 = (int)param_4;
  if ((((param_4 & 0xffffffff) != 0) ||
      (((-1 < (int)param_2 && ((int)param_2 < 2)) &&
       (iVar4 = *(int *)((int)((param_2 + 0xdU & 0xffffffff) << 2) + iVar3), iVar4 != 0)))) &&
     (iVar4 = *(int *)(iVar4 + 0xbc4), iVar4 != 0)) {
    iVar3 = *(int *)(iVar4 + 0x28);
    iVar4 = *(int *)(iVar4 + 0x30);
    if ((iVar3 != 0) && (iVar6 = 0, 0 < iVar4)) {
      piVar5 = (int *)(iVar3 + 4);
      while (*piVar5 <= param_3) {
        if (param_3 == *piVar5) {
          if (iVar6 < 0) {
            return 0;
          }
          if (iVar4 <= iVar6) {
            return 0;
          }
          auVar7 = altv207_13(in_vs32,in_vs40);
          iVar3 = iVar6 * 0x40 + iVar3;
          altv207_13(in_vs43,in_vs40);
          altv207_13(in_vs32,auVar7);
          pfVar1 = (float *)((uint)(local_50 + in_r0) & 0xfffffff0);
          *pfVar1 = in_register_000103f0 * in_register_000103d0;
          pfVar1[1] = in_register_000103f4 * in_register_000103d4;
          pfVar1[2] = in_register_000103f8 * in_register_000103d8;
          pfVar1[3] = in_vr63 * in_vr61;
          altv207_13(in_vs32,in_vs39);
          pfVar1 = (float *)((uint)(local_50 + in_r0) & 0xfffffff0);
          *pfVar1 = in_register_000103b0 + in_register_000103e0;
          pfVar1[1] = in_register_000103b4 + in_register_000103e4;
          pfVar1[2] = in_register_000103b8 + in_register_000103e8;
          pfVar1[3] = in_vr59 + in_vr62;
          altv207_13(in_vs32,in_vs37);
          puVar2 = (undefined4 *)((int)&local_40 + in_r0 & 0xfffffff0);
          *puVar2 = in_register_00010390;
          puVar2[1] = in_register_00010394;
          puVar2[2] = in_register_00010398;
          puVar2[3] = in_vr57;
          *(undefined8 *)(iVar3 + 0x10) = local_40;
          *(undefined8 *)(iVar3 + 0x18) = local_38;
          return iVar3;
        }
        iVar6 = iVar6 + 1;
        piVar5 = piVar5 + 0x10;
        if (iVar4 <= iVar6) {
          return 0;
        }
      }
    }
  }
  return 0;
}

