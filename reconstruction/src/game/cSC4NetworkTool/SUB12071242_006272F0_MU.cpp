#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Pos_006272F0 { int x, z; };
struct LNode_006272F0 { LNode_006272F0* next; LNode_006272F0* prev; struct Occ_006272F0* occ; };
struct OList_006272F0 { LNode_006272F0* head; int FUN_00413fe0(); };
struct Ref_006272F0 {
	struct Loc_006272F0* p;
	void** FUN_004f20a0();
};
struct Loc_006272F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void s8(int*, int*); };
struct Occ_006272F0 { virtual char s0(unsigned, void**);
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual int s7();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual char s32(int); };
struct Unk_006272F0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void s2(); };
struct Filter_006272F0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char s3(Occ_006272F0*); };
struct OccMgr_006272F0 {
	V16 V4 V1 virtual void s21(Occ_006272F0*, int, int);
	V16 V1 V1 virtual char s40(OList_006272F0*, Pos_006272F0*, Pos_006272F0*, int, int);
	V4 V1 V1 V1 virtual void s48(OList_006272F0*);
};
struct Alloc { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual LNode_006272F0* s3(unsigned); };
struct Tmp_006272F0 { Alloc* p; void FUN_00411870(); };
struct Dir_006272F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void s5(unsigned, unsigned, Alloc**); };
struct Bulldoze_006272F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void s8(int, Occ_006272F0*, int, int, int, int, int); };
extern "C" Dir_006272F0* __cdecl FUN_008793ec_006272F0();
extern Alloc* DAT_00b207e4_006272F0;
extern Bulldoze_006272F0* DAT_00b43d00_006272F0;
struct NTool_006272F0 {
	char pad_u1[0x48];
	OccMgr_006272F0* mgr;
	char pad_0x4c[0x35c - 0x4c];
	int mode;
	void ClearNetworkOccsFromCell(int x, int z, Filter_006272F0* filter);
};
template <class T> inline T *W_addr_006272F0(T &r) { return &r; }
#pragma code_seg(".text$006272F0")
void NTool_006272F0::ClearNetworkOccsFromCell(int x, int z, Filter_006272F0* filter)
{
    LNode_006272F0 *h;
    Dir_006272F0 *d;
    {
        if (filter != 0)
        {
            OList_006272F0 list;
            LNode_006272F0* *ps_head = &list.head;
            *ps_head = 0;
            if (DAT_00b207e4_006272F0 == 0)
            {
                Tmp_006272F0 t;
                t.p = 0;
                {
                    d = FUN_008793ec_006272F0();
                    if (d != 0)
                    {
                        d->s5(0x3ae4bea3, 0x3ae4beab, &t.p);
                    }
                }
                DAT_00b207e4_006272F0 = t.p;

                t.FUN_00411870();
            }
            h = DAT_00b207e4_006272F0->s3(0xc);
            h->next = h;
            h->prev = h;
            Pos_006272F0 p;
            *W_addr_006272F0(p.x) = x;
            list.head = h;
            p.z = z;
            {
                {
                    int a_239;
                    a_239 = -1;
                    {
                        if (mgr->s40(&list, &p, &p, 0, a_239))
                        {
                            for (LNode_006272F0* n = list.head->next; n != list.head; n = n->next)
                            {
                                Occ_006272F0* o = n->occ;
                                if (filter->s3(o))
                                {
                                    mgr->s21(o, 1, 0);
                                }
                                else
                                {
                                    if (mode != 5 && mode != 7 && mode != 4
					&& o->s7() == 0x2890d4de && o->s32(1))
                                    {
                                        Ref_006272F0 r;
                                        r.p = 0;
                                        if (o->s0(0xa8c86142, r.FUN_004f20a0()))
                                        {
                                            int a, b;
                                            r.p->s8((&a), (&b));
                                            if (a == x)
                                            {
                                                if (b == z)
                                                {
                                                    DAT_00b43d00_006272F0->s8(1, o, 1, 0x2001, 0, 0, 0);
                                                }
                                            }
                                        }
                                        if (r.p != 0)
                                        {
                                            ((Unk_006272F0*)r.p)->s2();
                                        }
                                    }
                                }
                            }
                            mgr->s48(&list);
                        }
                    }
                }
            }
            list.FUN_00413fe0();
        }
    }
}
#pragma code_seg()
