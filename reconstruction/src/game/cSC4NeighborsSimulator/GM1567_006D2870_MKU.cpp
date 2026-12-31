#undef param_1
#ifndef KV1
#define KVP_(a,b) a##b
#define KVP(a,b) KVP_(a,b)
#define KV1 virtual void KVP(kvs,__COUNTER__)();
#define KV4 KV1 KV1 KV1 KV1
#define KV16 KV4 KV4 KV4 KV4
#endif
struct K6D2_Svc_006D2870 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Get(int, int, void*); };
struct K6D2_Al_006D2870 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void* A(int); virtual void F(void*); };
struct K6D2_O_006D2870 { KV1 virtual void AddRef(); virtual void Release(); KV16 KV16 KV1 KV1 virtual void Lock(int, int); KV16 KV4 KV4 KV4 KV1 KV1 KV1 virtual void Add(void*); KV1 virtual void Upd(); };
struct K6D2_M_006D2870 { KV16 KV16 KV4 virtual K6D2_O_006D2870* Get(); };
struct K6D2_Me_006D2870 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void Fill(void*, int); };
void* __cdecl k6d2_sys_006D2870();
extern void* k6d2_alloc_006D2870; extern void* k6d2_g3c94_006D2870;
struct K6D2_SP_006D2870 { void* p; ~K6D2_SP_006D2870(); };
struct K6D2_N_006D2870 { K6D2_N_006D2870* next; K6D2_N_006D2870* prev; void* v; };
__forceinline K6D2_Al_006D2870* k6d2_getalloc_006D2870() { if (!k6d2_alloc_006D2870) { K6D2_SP_006D2870 sp; sp.p = 0; void* f = k6d2_sys_006D2870(); if (f) ((K6D2_Svc_006D2870*)f)->Get(0x3ae4bea3,0x3ae4beab,&sp.p); k6d2_alloc_006D2870 = sp.p; } return (K6D2_Al_006D2870*)k6d2_alloc_006D2870; }
struct K6D2_L_006D2870 { K6D2_N_006D2870* h; __forceinline K6D2_L_006D2870() { h = 0; K6D2_N_006D2870* n = (K6D2_N_006D2870*)k6d2_getalloc_006D2870()->A(0xc); n->next = n; n->prev = n; h = n; } ~K6D2_L_006D2870(); K6D2_N_006D2870* Alloc(int, int); };
struct K6D2_Ref_006D2870 { void* p; __forceinline K6D2_Ref_006D2870(void* o) { p = o; ((K6D2_O_006D2870*)o)->AddRef(); } __forceinline ~K6D2_Ref_006D2870() { ((K6D2_O_006D2870*)p)->Release(); } };
struct K6D2_T_006D2870 { char unknown_0x00[0x20]; K6D2_L_006D2870 l20; char pad_0x24[0x3c - 0x24]; char f3c, f3d; bool AddDeal(void* obj); };
#pragma code_seg(".text$006D2870")
bool K6D2_T_006D2870::AddDeal(void* obj)
{
    K6D2_N_006D2870 *c_485;
    K6D2_N_006D2870 *c_340;
    void *c;
    K6D2_N_006D2870 *c_295;
    void *c_354;
    ((K6D2_O_006D2870*)obj)->Lock(0x80,0);
    {
        K6D2_N_006D2870 *c_75;
        K6D2_N_006D2870 *c_14;
        K6D2_Ref_006D2870 r(obj);
        {
            {
                K6D2_N_006D2870* pos = (*(K6D2_N_006D2870* *)&l20.h);
                {
                    K6D2_N_006D2870* n = l20.Alloc(1, 0);
                    void* c_339 = n->v;
                    void** pv = &n->v;
                    if (pv != 0)
                    {
                        *pv = r.p;
                        ((K6D2_O_006D2870*)r.p)->AddRef();
                    }
                    c_14 = *(K6D2_N_006D2870* *)&pos->prev;
                    c_75 = n->prev;
                    n->next = pos;
                    K6D2_N_006D2870* *ps_prev = &n->prev;
                    *ps_prev = c_14;
                    K6D2_N_006D2870* *ps_next = &c_14->next;
                    *ps_next = n;
                    c_340 = n;
                    c_295 = c_340;
                    c_485 = pos->prev;
                    K6D2_N_006D2870* c_812 = pos->prev;
                    pos->prev = c_295;
                }
            }
        }
    }
    K6D2_L_006D2870 l;
    ((K6D2_Me_006D2870*)this)->Fill(((&l)),0);
    K6D2_O_006D2870* w = ((K6D2_M_006D2870*)k6d2_g3c94_006D2870)->Get();
    if (l.h->next == l.h == 0)
    {
        do
        {
            {
                c = l.h->prev->v;
                if (c)
                {
                    c_354 = obj;
                    obj = (void*)(&l20);
                    ((K6D2_O_006D2870*)c)->Add(obj);
                    ((K6D2_O_006D2870*)c)->Upd();
                }
            }
            {
                K6D2_N_006D2870* n = l.h->prev;
                K6D2_N_006D2870* nx = n->next;
                K6D2_N_006D2870* pv = n->prev;
                pv->next = nx;
                nx->prev = pv;
                {
                    {
                        obj = (void*)(n->v);
                        if (0 != obj)
                        {
                            ((K6D2_O_006D2870*)obj)->Release();
                        }
                    }
                }
                k6d2_getalloc_006D2870()->F(n);
            }
        }
        while (l.h->next == l.h == 0);
    }
    {
        w->Add(&l20);
        w->Upd();
    }
    f3c = 0;
    f3d = 0;
    return 1;
}
#pragma code_seg()
