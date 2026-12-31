extern const float DAT_00aa51b4_005F3390;
struct R5F_005F3390 { int a, b, c, d; };
struct El5F_005F3390 { virtual void Del(int); short ref; short p6; R5F_005F3390 q; };
struct Qg5F_005F3390 { char pad_u1[0xc]; float sc; char Remove(El5F_005F3390 *); char Add(El5F_005F3390 *, int); char FUN_005f3390_005F3390(El5F_005F3390 *e, float *r, int arg); };
__forceinline int Rd5F_005F3390(float f) { float t = (f - 0.5f) + DAT_00aa51b4_005F3390; return *(int *)&t - 0x4b400000; }
#pragma code_seg(".text$005F3390")
char Qg5F_005F3390::FUN_005f3390_005F3390(El5F_005F3390 *e, float *r, int arg)
{
    char res = 0;
    {
        R5F_005F3390 q;
        q.a = Rd5F_005F3390(r[0] * sc);
        q.b = Rd5F_005F3390(r[1] * sc);
        q.c = Rd5F_005F3390(r[2] * sc);
        q.d = Rd5F_005F3390(r[3] * sc);
        if (q.a == e->q.a && q.b == e->q.b && q.c == e->q.c && q.d == e->q.d)
        {
            return 1;
        }
        e->ref++;
        if (Remove(e))
        {
            e->q.a = q.a; e->q.b = q.b; e->q.c = q.c; e->q.d = q.d;
            res = Add(e, arg);
        }
    }
    e->ref--;
    if (e->ref == 0)
    {
        e->Del(1);
    }
    return res;
}
#pragma code_seg()









