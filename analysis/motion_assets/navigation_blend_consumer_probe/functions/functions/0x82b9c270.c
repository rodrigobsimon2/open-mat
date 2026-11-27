// rea decompile_all
// name: FUN_82b9c270
// address: 0x82b9c270
// body: available
// range: 0x82b9c270-0x82b9c3b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c6023ff5a46cd675a683fd352498707fb03b636b9ce5aad8a4477587d5b9f948
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_consumer_probe/seeds.tsv (sha256 7bd02bb7e0aaa661110bdd400dac6993111408b93c5b834a4c80f5be1644733a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 * FUN_82b9c270(void)

{
  undefined4 *puVar1;
  float fVar2;
  int in_r0;
  undefined1 *puVar3;
  int iVar4;
  char cVar5;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar6 [16];
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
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
  undefined1 auStack_70 [16];
  undefined1 auStack_60 [16];
  undefined1 auStack_50 [16];
  undefined1 local_40 [64];
  
  puVar3 = (undefined1 *)FUN_82efc908();
  if ((*(int *)(*(int *)(puVar3 + 0xbf4) + 0x16c) != -1) &&
     (*(int *)(*(int *)(puVar3 + 0xbf4) + 0x168) != -1)) {
    iVar4 = (**(code **)(**(int **)(puVar3 + 0xbf4) + 4))();
    if (DAT_83576fdc == 0) {
      fVar2 = 0.0;
    }
    else {
      cVar5 = func_0x82eddd68(DAT_83576fdc,(short)(*(int *)(puVar3 + 0x66c) / 100),3);
      fVar2 = (float)(longlong)cVar5;
    }
    func_0x827a47f8((double)(fVar2 * 0.017453292));
    auVar6 = altv207_13(in_vs32,in_vs62);
    altv207_13(in_vs32,auVar6);
    altv207_13(in_vs32,in_vs61);
    altv207_13(in_vs32,in_vs60);
    puVar1 = (undefined4 *)((uint)(auStack_70 + in_r0) & 0xfffffff0);
    *puVar1 = in_register_000103f0;
    puVar1[1] = in_register_000103f4;
    puVar1[2] = in_register_000103f8;
    puVar1[3] = in_vr63;
    puVar1 = (undefined4 *)((uint)(local_40 + in_r0) & 0xfffffff0);
    *puVar1 = in_register_000103e0;
    puVar1[1] = in_register_000103e4;
    puVar1[2] = in_register_000103e8;
    puVar1[3] = in_vr62;
    puVar1 = (undefined4 *)((uint)(auStack_60 + in_r0) & 0xfffffff0);
    *puVar1 = in_register_000103d0;
    puVar1[1] = in_register_000103d4;
    puVar1[2] = in_register_000103d8;
    puVar1[3] = in_vr61;
    puVar1 = (undefined4 *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
    *puVar1 = in_register_000103c0;
    puVar1[1] = in_register_000103c4;
    puVar1[2] = in_register_000103c8;
    puVar1[3] = in_vr60;
    func_0x8279e778(&stack0x00000000 + -0x70,&stack0x00000000 + -0x70);
    puVar3 = &stack0x00000000 + -0x70;
    altv207_13(in_vs32,in_vs37);
    altv207_13(in_vs32,in_vs36);
    altv207_13(in_vs32,in_vs38);
    altv207_13(in_vs32,in_vs35);
    puVar1 = (undefined4 *)(in_r0 + iVar4 & 0xfffffff0);
    *puVar1 = in_register_00010380;
    puVar1[1] = in_register_00010384;
    puVar1[2] = in_register_00010388;
    puVar1[3] = in_vr56;
    puVar1 = (undefined4 *)(in_r0 + iVar4 + 0x10 & 0xfffffff0);
    *puVar1 = in_register_000103b0;
    puVar1[1] = in_register_000103b4;
    puVar1[2] = in_register_000103b8;
    puVar1[3] = in_vr59;
    puVar1 = (undefined4 *)(in_r0 + iVar4 + 0x20 & 0xfffffff0);
    *puVar1 = in_register_000103a0;
    puVar1[1] = in_register_000103a4;
    puVar1[2] = in_register_000103a8;
    puVar1[3] = in_vr58;
    puVar1 = (undefined4 *)(in_r0 + iVar4 + 0x30 & 0xfffffff0);
    *puVar1 = in_register_00010390;
    puVar1[1] = in_register_00010394;
    puVar1[2] = in_register_00010398;
    puVar1[3] = in_vr57;
  }
  return puVar3;
}

