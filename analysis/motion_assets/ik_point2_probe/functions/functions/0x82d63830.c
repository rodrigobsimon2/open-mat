// rea decompile_all
// name: FUN_82d63830
// address: 0x82d63830
// body: available
// range: 0x82d63830-0x82d638e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ee2722f7270572a97a7a9d3ea8d2a63d2fa3a03296b9497cec0faf7c9b4049be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ik_point2_probe/seeds.tsv (sha256 5acc66f1e74851eb84a8a23c824384cf9ffc65a01c4ce784cd97e8ca9e753cf5: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d63830(undefined8 param_1,undefined8 param_2,ulonglong param_3)

{
  int iVar1;
  undefined4 *puVar2;
  int in_r0;
  int *piVar3;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  undefined1 auStack_80 [16];
  undefined1 auStack_70 [16];
  undefined1 auStack_60 [16];
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [64];
  
  piVar3 = (int *)FUN_82efc904();
  if ((param_3 & 0xffffffff) != 0) {
    altv207_13(in_vs32,in_vs38);
    altv207_13(in_vs38,in_vs42);
    altv207_13(in_vs37,in_vs43);
    altv207_13(in_vs38,in_vs43);
    altv207_13(in_vs38,in_vs41);
    puVar2 = (undefined4 *)((uint)(auStack_70 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103f0;
    puVar2[1] = in_register_000103f4;
    puVar2[2] = in_register_000103f8;
    puVar2[3] = in_vr63;
    puVar2 = (undefined4 *)((uint)(auStack_60 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103d0;
    puVar2[1] = in_register_000103d4;
    puVar2[2] = in_register_000103d8;
    puVar2[3] = in_vr61;
    puVar2 = (undefined4 *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103e0;
    puVar2[1] = in_register_000103e4;
    puVar2[2] = in_register_000103e8;
    puVar2[3] = in_vr62;
    puVar2 = (undefined4 *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103c0;
    puVar2[1] = in_register_000103c4;
    puVar2[2] = in_register_000103c8;
    puVar2[3] = in_vr60;
    puVar2 = (undefined4 *)((uint)(auStack_80 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103b0;
    puVar2[1] = in_register_000103b4;
    puVar2[2] = in_register_000103b8;
    puVar2[3] = in_vr59;
    func_0x824bcc10(auStack_80,auStack_70,auStack_80);
    iVar1 = *(int *)((int)param_3 + 0x18);
    altv207_13(in_vs32,in_vs41);
    puVar2 = (undefined4 *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103a0;
    puVar2[1] = in_register_000103a4;
    puVar2[2] = in_register_000103a8;
    puVar2[3] = in_vr58;
    if (iVar1 != 0) {
      (**(code **)(*piVar3 + 0x10))(piVar3,param_2,iVar1,auStack_70);
    }
  }
  return;
}

