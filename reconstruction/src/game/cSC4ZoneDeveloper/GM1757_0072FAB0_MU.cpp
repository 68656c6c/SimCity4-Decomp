#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Occ_0072FAB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual int type(); };
struct Node_0072FAB0 { Node_0072FAB0* next; Node_0072FAB0* prev; Occ_0072FAB0* v; };
struct Alloc { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Node_0072FAB0* alloc(int); };
struct Sec_0072FAB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual int f(int, int, int); };
struct Cell_0072FAB0 { int x, z; };
struct Grid_0072FAB0 { V16 V16 V4 V4 V1 virtual void get(Node_0072FAB0**, Cell_0072FAB0*, Cell_0072FAB0*, int, int); V4 V1 V1 virtual void rel(Node_0072FAB0**); };
struct Fw_0072FAB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void qi(int, int, void*); };
struct TC_00411870_0072FAB0 { void FUN_00411870(); };
struct TC_00413fe0_0072FAB0 { void FUN_00413fe0(); };
Fw_0072FAB0* FUN_008793ec_0072FAB0();
extern Alloc* DAT_00b207e4_0072FAB0;
struct TS_0072FAB0_0072FAB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual char has(int, int, int); virtual char g(int, int);
    Sec_0072FAB0 s; char pad_u1[0x28]; Grid_0072FAB0* grid;
    void FUN_0072fab0(int x, int z, int* lvl, int* cnt);
};
#pragma code_seg(".text$0072FAB0")
void TS_0072FAB0_0072FAB0::FUN_0072fab0(int x, int z, int* lvl, int* cnt)
{
    if (has(x, z, 0x1f4f))
    {
        if (has(x, z, 0x104))
        {
            *lvl = 2;
            *cnt += 5;
        }
        else if (has(x, z, 0x808))
        {
            if (*lvl < 1)
                *lvl = 1;
            *cnt += 0x1e;
        }
        else if (has(x, z, 0x401))
        {
            if (*lvl < 1)
                *lvl = 1;
            *cnt += 0x64;
        }
        else if (has(x, z, 0x40))
        {
            if (*lvl < 1)
                *lvl = 1;
            *cnt += 0x190;
        }
        else if (has(x, z, 2))
        {
            *lvl = 2;
            *cnt += 5;
        }
    }
    else if (s.f(x, z, 0) != 0 || g(x, z))
    {
        *lvl = 2;
        *cnt += 5;
    }
    else
    {
        Cell_0072FAB0 c;
        c.z = z;
        c.x = x;
        Node_0072FAB0* list = 0;
        if (!DAT_00b207e4_0072FAB0)
        {
            void* p = 0;
            Fw_0072FAB0* f = FUN_008793ec_0072FAB0();
            if (f)
            {
                f->qi(0x3ae4bea3, 0x3ae4beab, &p);
            }
            DAT_00b207e4_0072FAB0 = (Alloc*)p;
            ((TC_00411870_0072FAB0*)&p)->FUN_00411870();
        }
        Node_0072FAB0* h = DAT_00b207e4_0072FAB0->alloc(0xc);
        h->next = h;
        h->prev = h;
        list = h;
        grid->get(&list, &c, &c, 0, -1);
        for (Node_0072FAB0* n = list->next; n != list; n = n->next)
        {
            int t = n->v->type();
            if (t == 0x278128a0 || t == 0x2890d4de)
            {
                *lvl = 2;
                *cnt += 5;
            }
        }
        grid->rel(&list);
        ((TC_00413fe0_0072FAB0*)&list)->FUN_00413fe0();
    }
    if (*lvl == 0)
        ++*cnt;
}
#pragma code_seg()
