struct R94_004EA270 { virtual void v0_004EA270(); virtual void v1_004EA270(); virtual void v2_004EA270(); virtual void v3(); virtual void v4(); virtual void vfn_0x14();
    virtual void *q();
};
struct L94_004EA270 { virtual void v0_004EA270(); virtual void v1_004EA270(); virtual void v2_004EA270(); virtual void v3(); virtual void v4();
    virtual bool rm(R94_004EA270 *r); };
struct T94_004EA270 { char unknown_0x00[0x118]; L94_004EA270 *list; int cnt; void h8bf0(R94_004EA270 *, int); void ha080(R94_004EA270 *, int); void FUN_004ea270_004EA270(R94_004EA270 *r); };
char __cdecl FUN_005fd390_004EA270(void *p, unsigned id, char *out);
char __cdecl FUN_005fd480_004EA270(void *o, unsigned id, int *out);
#pragma code_seg(".text$004EA270")
void T94_004EA270::FUN_004ea270_004EA270(R94_004EA270 *r)
{
    char flag;
    if (!FUN_005fd390_004EA270(r->q(), 0x29244db, &flag) || flag == 0)
    {
        if (list->rm(r))
        {
            cnt--;
        }
        void *o = r->q();
        if (o)
        {
            int v = 0;
            if (FUN_005fd480_004EA270(o, 0xa4c13cb, &v))
            {
                h8bf0(r, v);
            }
            if (FUN_005fd480_004EA270(o, 0xca19d7ca, &v))
            {
                h8bf0(r, v);
            }
            if (FUN_005fd480_004EA270(o, 0x6a36afac, &v))
            {
                h8bf0(r, v);
            }
            if (FUN_005fd480_004EA270(o, 0xa36afa2, &v))
            {
                ha080(r, v);
            }
            if (FUN_005fd480_004EA270(o, 0x2a53be13, &v))
            {
                ha080(r, v);
            }
        }
    }
}
#pragma code_seg()
