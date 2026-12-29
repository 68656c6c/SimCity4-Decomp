//@@block 00752870
struct G232Tgt_00752870 {
    void M1_007D2970(int a, int b, void *p);
    void M2_007D2980(int a, int b);
    void M3_007D29C0(int a, int b, int c);
};
struct G232Hd_00752870 { char pad_0xad[0x6c]; unsigned char *tbl; };
extern unsigned *DAT_00b4c6d8;
extern unsigned *DAT_00b4c6d4;
extern char *DAT_00b4c6d0;
extern int DAT_00b4c74c;
extern char *DAT_00b4c758;
extern int DAT_00b4c6f8;
extern int DAT_00b4c6fc;
extern int DAT_00b4c700;
struct G232_00752870 {
    char pad_0xad0[0x14];
    G232Hd_00752870 *hd;
    char pad_0x18[0x8c - 0x18];
    unsigned lo, hi;
    void DrawTerrainQuad(G232Tgt_00752870 *t, unsigned x, unsigned y);
};
#pragma code_seg(".text$00752870")
void G232_00752870::DrawTerrainQuad(G232Tgt_00752870 *t, unsigned x, unsigned y)
{
    if (y < lo)
    {
        return;
    }
    if (y >= hi)
    {
        return;
    }
    if (x < DAT_00b4c6d8[y])
    {
        return;
    }
    unsigned * c_46 = DAT_00b4c6d4;
    if (x >= c_46[y])
    {
        return;
    }
    if (DAT_00b4c6d0[y] == 0 && DAT_00b4c6d0[y + 1] == 0)
    {
        return;
    }
    int idx = DAT_00b4c74c * y;
    t->M1_007D2970(0xb, DAT_00b4c74c, DAT_00b4c758 + idx * 32);
    if (hd->tbl[(idx + x) * 36 + 0x23] & 0x30)
    {
        t->M2_007D2980(DAT_00b4c700, DAT_00b4c6f8);
    }
    else
    {
        t->M2_007D2980(DAT_00b4c700, DAT_00b4c6fc);
    }
    t->M3_007D29C0(0, x * 6, 6);
}
#pragma code_seg()



