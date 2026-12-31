struct O {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual unsigned GetType();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual bool Get(O **out); };
struct N { N *a; N *b; };
struct P { N *a; N *b; };
struct M {
    P *Eq_006f1530(P *out, O **key);
    void G_0045d460(O **k);
};
#pragma code_seg(".text$0045D5E0")
bool __cdecl F_0045d5e0_0045D5E0(O *o, M *s)
{
    O *obj = *(O * volatile*)&o;
    unsigned t = obj->GetType();
    if (t == 0x74758926 || t == 0xa823821e)
    {
        if (obj->Get(&o))
        {
            P tmp;
            P r = *s->Eq_006f1530(&tmp, &o);
            if (r.a)
            {
                s->G_0045d460(&o);
            }
        }
    }
    return true;
}
#pragma code_seg()
