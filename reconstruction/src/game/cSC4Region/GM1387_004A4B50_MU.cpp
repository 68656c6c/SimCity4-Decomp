struct Pt_4A_004A4B50 { long x, y; };
struct City_4A_004A4B50 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void Done(); virtual void GetPos(long*, long*);
    virtual void vfn_0x18();
    virtual void GetSize(long*, long*); };
struct Holder_4A_004A4B50 { City_4A_004A4B50* c; ~Holder_4A_004A4B50() { if (c) c->Release(); } };
struct Hash_4A_004A4B50 { int FUN_004a4760(const Pt_4A_004A4B50*); };
struct Region_4A_004A4B50 { char unknown_0x00[0x50]; Hash_4A_004A4B50 h; void RemoveCity(Holder_4A_004A4B50** pp); };
#pragma code_seg(".text$004A4B50")
void Region_4A_004A4B50::RemoveCity(Holder_4A_004A4B50** pp)
{
    City_4A_004A4B50* c = (*pp)->c;
    if (c)
        c->AddRef();
    long x, y, w, d;
    c->GetPos(&x, &y);
    c->GetSize(&w, &d);
    for (long i = 0; i < w; i++) {
        for (long j = 0; j < d; j++) {
            Pt_4A_004A4B50 pt;
            pt.x = x + i;
            pt.y = y + j;
            h.FUN_004a4760(&pt);
        }
    }
    c->Done();
    delete *pp;
    c->Release();
}
#pragma code_seg()


