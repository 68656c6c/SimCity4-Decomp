// d26 draft batch: 0x424D00-0x429760
struct d26Rf_00425890 { virtual void f0(); virtual void AddRef(); virtual void Release(); };
struct d26Rec_00425890 { d26Rf_00425890 *p; int f1, f2, f3, f4, f5, f6; char c7; char c7b; char unknown_0x1e[2]; int f8, f9; d26Rec_00425890 *Copy_425890(d26Rec_00425890 *o); };

#pragma code_seg()

#pragma code_seg(".text$00425890")
d26Rec_00425890 *d26Rec_00425890::Copy_425890(d26Rec_00425890 *o)
{
    d26Rf_00425890 *r = o->p;
    p = r;
    if (r != 0)
        r->AddRef();
    f1 = o->f1;
    f2 = o->f2;
    f3 = o->f3;
    f4 = o->f4;
    f5 = o->f5;
    f6 = o->f6;
    c7 = o->c7;
    c7b = o->c7b;
    f8 = o->f8;
    f9 = o->f9;
    return this;
}
#pragma code_seg()

#pragma code_seg()
