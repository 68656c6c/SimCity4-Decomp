//@@block 004E4F60
struct G230S_T_004E4F60 {
    virtual void vfn_0x0(); virtual void AddRef(); virtual void Release();
    G230S_T_004E4F60* Ctor_004F12E0(int a);
    void Fn_00648F00();
};
void *__cdecl G230S_Alloc_005E55E0_004E4F60(int n);
struct G230S_R_004E4F60 {
    G230S_T_004E4F60* p;
    void Set(G230S_T_004E4F60* n) {
        G230S_T_004E4F60* o = p;
        if (n != o) {
            if (n) n->AddRef();
            p = n;
            if (o) o->Release();
        }
    }
};
struct G230S_X_004E4F60 {
    char pad_0xad[0x20];
    int f20, f24;
    G230S_R_004E4F60 r28, r2c, r30;
    int f34;
    void Fn_004E4F60();
};
#pragma code_seg(".text$004E4F60")
void G230S_X_004E4F60::Fn_004E4F60()
{
    {
        void* m = G230S_Alloc_005E55E0_004E4F60(0x28);
        G230S_T_004E4F60* t = m ? ((G230S_T_004E4F60*)m)->Ctor_004F12E0(f20) : 0;
        (&r28)->Set(t);
        (&r28)->p->Fn_00648F00();
    }
    if (f34 != 1)
    {
        {
            void* m = G230S_Alloc_005E55E0_004E4F60(0x28);
            G230S_T_004E4F60* t = m ? ((G230S_T_004E4F60*)m)->Ctor_004F12E0(f24) : 0;
            {
                G230S_T_004E4F60* o = r2c.p;
                if (t != o)
                {
                    if (t != 0)
                    {
                        t->AddRef();
                    }
                    r2c.p = t;
                    G230S_T_004E4F60* c_38 = o;
                    if (c_38)
                    {
                        c_38->Release();
                    }
                }
            }
            r2c.p->Fn_00648F00();
        }
        volatile long a;
        if (f34 == 2) a = f24; else a = f20;
        void* m = G230S_Alloc_005E55E0_004E4F60(0x28);
        G230S_T_004E4F60* t = m ? ((G230S_T_004E4F60*)m)->Ctor_004F12E0(a) : 0;
        {
            G230S_T_004E4F60* o = r30.p;
            if (t != o)
            {
                if (t)
                {
                    t->AddRef();
                }
                r30.p = t;
                if (o != 0)
                {
                    o->Release();
                }
            }
        }
        r30.p->Fn_00648F00();
    }
    else
    {
        G230S_R_004E4F60* d = &r2c;
        if ((&r28) != d)
        {
            d->Set((&r28)->p);
        }
    }
}
#pragma code_seg()


