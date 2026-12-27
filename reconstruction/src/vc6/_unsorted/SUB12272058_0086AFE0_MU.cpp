// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
// Sound library: keeps the write position ahead of playback (names inferred).
extern unsigned DAT_00b50ffc_0086AFE0;   // samples written
extern unsigned DAT_00b51000_0086AFE0;   // samples played
extern int DAT_00b51010_0086AFE0;        // write lead in samples, multiple of 16
extern int DAT_00b51014_0086AFE0;        // largest write lead
extern int DAT_00b51020_0086AFE0;        // smallest lead seen
extern int DAT_00b51024_0086AFE0;        // lead measurements since the last underrun
extern int DAT_00b51034_0086AFE0;        // wrap length
#pragma code_seg(".text$0086AFE0")

void G235_0086AFE0()
{
    unsigned now = DAT_00b50ffc_0086AFE0;
    if (now > 0x11000000)
    {
        now -= 0x10000000;
        DAT_00b50ffc_0086AFE0 = now;
        DAT_00b51000_0086AFE0 -= 0x10000000;
    }
    int lead = now - DAT_00b51000_0086AFE0;
    int wrap = DAT_00b51034_0086AFE0;
    if (lead >= wrap)
    {
        now -= wrap;
        lead -= wrap;
        DAT_00b50ffc_0086AFE0 = now;
    }
    if (lead >= 0)
    {
        ++DAT_00b51024_0086AFE0;
        if (lead < DAT_00b51020_0086AFE0)
            DAT_00b51020_0086AFE0 = lead;
        if (DAT_00b51024_0086AFE0 >= 3000 && DAT_00b51024_0086AFE0 % 10 == 0)
        {
            int smallest = DAT_00b51020_0086AFE0;
            DAT_00b51020_0086AFE0 = wrap;
            if (smallest > 16)
            {
                DAT_00b51010_0086AFE0 = (DAT_00b51010_0086AFE0 - 1) & 0xffff0;
                return;
            }
        }
    }
    else if (now != 0)
    {
        int newLead = (DAT_00b51010_0086AFE0 - lead + 15) & 0xffff0;
        int limit = DAT_00b51014_0086AFE0;
        DAT_00b51010_0086AFE0 = newLead;
        if (newLead > limit)
            DAT_00b51010_0086AFE0 = limit;
        DAT_00b51024_0086AFE0 = 0;
    }
}
// submitted: alfrothull; model claude-opus-5-6
