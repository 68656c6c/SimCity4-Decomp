inline void* __cdecl operator new(unsigned int, void* p) throw() { return p; }
struct G994_Tag_007C9220 {};
struct G994_Model_007C9220 { int m0; short m4; unsigned char f6; char unknown_0x07[0x15]; int bb; };
struct G994_Occ_007C9220 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual G994_Model_007C9220* GetModel(); };
struct G994_Q16_007C9220 { int a[4]; };
struct G994_Item_007C9220 { char d[0x30]; G994_Item_007C9220(G994_Occ_007C9220*, int, int, G994_Q16_007C9220*, void*); G994_Item_007C9220(const G994_Item_007C9220&); };
struct G994_Queue_007C9220 {
    G994_Item_007C9220* f; G994_Item_007C9220* l; G994_Item_007C9220* e;
    void insert_overflow_007C9220(G994_Item_007C9220*, const G994_Item_007C9220&, const G994_Tag_007C9220&, unsigned, bool);
    __forceinline void push_back(const G994_Item_007C9220& x) {
        if (l != e) { new (l) G994_Item_007C9220(x); ++l; }
        else { G994_Tag_007C9220 t; insert_overflow_007C9220(l, x, t, 1, 1); }
    }
    __forceinline int size() const { return l - f; }
};
struct G994_R3D_007C9220 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void Remove28_007C9220(G994_Occ_007C9220*);
    char unknown_0x04[0x1c0]; G994_Queue_007C9220 q;
    void DoFullViewUpdate_007C9220(int); bool MoveGridElement_007C9220(G994_Model_007C9220*, G994_Occ_007C9220*);
    bool MoveModel(G994_Occ_007C9220*);
};
struct G994_Ref_007C9220 { G994_Occ_007C9220* p; G994_Ref_007C9220(G994_Occ_007C9220* o) : p(o) { p->AddRef(); } ~G994_Ref_007C9220() { p->Release(); } };
#pragma code_seg(".text$007C9220")
bool G994_R3D_007C9220::MoveModel(G994_Occ_007C9220* occ)
{
    G994_Ref_007C9220 r(occ);
    if (G994_Model_007C9220* m = occ->GetModel())
    {
        if (m->f6 & 8)
        {
            G994_Q16_007C9220 bb;
            G994_Item_007C9220 it(occ, 2, 0, &bb, &m->bb);
            occ->AddRef();
            m->f6 |= 0x10;
            q.push_back(it);
            if (q.size() == 200)
                DoFullViewUpdate_007C9220(4);
        }
        else
            MoveGridElement_007C9220(m, occ);
    }
    else
        Remove28_007C9220(occ);
    return true;
}
#pragma code_seg()
