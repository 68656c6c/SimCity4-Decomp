struct G107A_007FCF00_007FCF00 {
    unsigned short idx;
    unsigned short pad;
    unsigned short n;
    unsigned short pad2;
    unsigned short *tbl;
    unsigned short cur;
};
struct G107_007FCF00_007FCF00 {
    char pad[0x34];
    G107A_007FCF00_007FCF00 *a;
    char pad2[0x9c - 0x38];
    unsigned char dirty;
    char unknown_0x9d[2];
    unsigned char frame;
    int SetFrame(int f);
};
#pragma code_seg(".text$007FCF00")
int G107_007FCF00_007FCF00::SetFrame(int f)
{
    G107A_007FCF00_007FCF00 *p = a;
    int r;
    if (!p)
    {
        if (f == frame)
        {
            return 2;
        }
        else
        {
            dirty = 1;
            frame = f;
            return 2;
        }
    }
    int n = p->n;
    r = f;
    if (f > n)
    {
        r = f % n;
    }
    p->cur = p->tbl[p->idx] + r;
    f = a->cur;
    if (f == frame)
    {
        return 2;
    }
    else
    {
        dirty = 1;
        frame = f;
        return 2;
    }
}
#pragma code_seg()
