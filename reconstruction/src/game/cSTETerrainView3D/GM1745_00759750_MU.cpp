//@@block 00759750
struct Obj818_00759750 { char d[0x80]; Obj818_00759750& FUN_00755dd0(); };
struct E818_00759750 { int a; float h; };
struct VO818_00759750 { Obj818_00759750* s; Obj818_00759750* f; Obj818_00759750* e; void FUN_00759680(Obj818_00759750*, Obj818_00759750&); };
struct VE818_00759750 { E818_00759750* s; E818_00759750* f; E818_00759750* e; void FUN_00665db0(E818_00759750*, E818_00759750*); };
extern unsigned DAT_00b4c74c_00759750;
extern unsigned DAT_00b4c750_00759750;
extern int DAT_00b4c744_00759750;
extern unsigned short* DAT_00b4c6b8_00759750;
extern VO818_00759750* DAT_00b4c6b0_00759750;
extern VE818_00759750* DAT_00b4c6ac_00759750;
struct TB818_00759750 { void FUN_00756350(int, int, int); void FUN_007564f0(int, int, int); void FUN_00752af0(int, int); };
struct Cell818_00759750 { char pad_0xad[0x22]; unsigned short lo : 5, fl : 2, hi : 9; };
struct Sub818_00759750 { char pad_0xad[0x6c]; Cell818_00759750* cells; };
struct View818_00759750 {
    char pad_0xad[0x14];
    Sub818_00759750* sub;
    void LevelCell(int x, int y, float h);
};
#pragma code_seg(".text$00759750")
void View818_00759750::LevelCell(int x, int y, float h)
{
    if (x < 0)
    {
        return;
    }
    if ((unsigned)x >= DAT_00b4c74c_00759750)
    {
        return;
    }
    if (y < 0)
    {
        return;
    }
    if ((unsigned)y >= DAT_00b4c750_00759750)
    {
        return;
    }
    unsigned short* row = DAT_00b4c6b8_00759750 + (DAT_00b4c744_00759750 + 1) * y;
    unsigned h1 = row[x + 1];
    unsigned h0 = row[x];
    if (h0 == h1)
    {
        unsigned i = x + 1;
        if (i <= DAT_00b4c744_00759750)
        {
            do
            {
                ++row[i];
                ++i;
            }
            while (i <= DAT_00b4c744_00759750);
        }
        Obj818_00759750* s = DAT_00b4c6b0_00759750[y].s;
        {
            E818_00759750 e;
            e.a = x;
            {
                Obj818_00759750 o;
                Obj818_00759750* c_935 = s;
                DAT_00b4c6b0_00759750[y].FUN_00759680(c_935 + h0, o.FUN_00755dd0());
            }
            {
                E818_00759750* a_800 = DAT_00b4c6ac_00759750[y].s + h0;
                VE818_00759750* c_836 = DAT_00b4c6ac_00759750;
                c_836[y].FUN_00665db0(a_800, &e);
            }
        }
    }
    float *ps_h = &DAT_00b4c6ac_00759750[y].s[h0].h;
    *ps_h = h;
    {
        TB818_00759750* tb = (TB818_00759750*)((char*)this - 0xc);
        tb->FUN_00756350(y, h0, h0 + 1);
        tb->FUN_007564f0(y, h0, h0 + 1);
        sub->cells[DAT_00b4c74c_00759750 * y + x].fl = 3;
        tb->FUN_00752af0(y, x);
    }
}
#pragma code_seg()
