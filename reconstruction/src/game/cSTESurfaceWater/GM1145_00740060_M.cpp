//@@block 00740060
struct St{
virtual void d0(){}
virtual void d1(){}
virtual void d2(){}
virtual void d3(){}
virtual void d4(){}
virtual void d5(){}
virtual void d6(){}
virtual void d7(){}
virtual void d8(){}
virtual void s9(unsigned *);
virtual void d10(){}
virtual void d11(){}
virtual void s12(void *);
};
struct Rdr { int a, b; St *st; unsigned short ver; Rdr(void *, unsigned, unsigned, int); bool Ok(); ~Rdr(); };
struct Arr { char *data; void Resize(unsigned); };
struct O { char pad_u1[0x18]; Arr arr; int F(void *); };
void FUN_005da550(St *, void *);
#pragma code_seg(".text$00740060")
bool __fastcall FUN_00740060(O *self, int _edx, void *strm)
{
    Rdr r(strm, 0x8a91e7ef, 0xe98f9525, 4);
    if (r.Ok() && r.ver <= 1)
    {
        unsigned n;
        r.st->s9(&n);
        self->arr.Resize(n);
        for (unsigned i = 0; i < n; i++)
        {
            unsigned o = i * 0x24;
            r.st->s12(self->arr.data + o);
            r.st->s12(self->arr.data + o + 4);
            r.st->s12(self->arr.data + o + 8);
            r.st->s12(self->arr.data + o + 0xc);
            FUN_005da550(r.st, self->arr.data + o + 0x10);
            r.st->s12(self->arr.data + o + 0x1c);
        }
        return 1;
    }
    return 0;
}
#pragma code_seg()




