// flags: vc6pp
extern unsigned char DAT_00b50957_00873520;
extern int *DAT_00b52d9c_00873520[];
int __cdecl FUN_0086c810_00873520(unsigned);
#pragma code_seg(".text$00873520")
int __cdecl SNDPKTPLAYI_voicetopackethandle_00873520(int voice)
{
    for (int i = 0; i < DAT_00b50957_00873520; i++) {
        int *packet = DAT_00b52d9c_00873520[i];
        if (packet && FUN_0086c810_00873520(*packet) == voice) return i;
    }
    return -1;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
