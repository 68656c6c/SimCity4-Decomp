struct Occ86 {
    virtual bool QueryInterface(unsigned, void**);
    virtual void AddRef();
    virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void S17(bool);
};
struct Unk86 { virtual bool QueryInterface(unsigned, void**); };

struct DIt86 {
    Occ86** cur;
    Occ86** first;
    Occ86** last;
    Occ86*** node;
    DIt86 operator+(int n) const;
};
__forceinline int DDiff86(const DIt86& a, const DIt86& b)
{
    return 32 * (a.node - b.node - 1) + (a.cur - a.first) + (b.last - b.cur);
}
struct ODeque86 {
    DIt86 start;
    DIt86 finish;
    Occ86*** map;
    int mapSize;
    void push_back_aux(Occ86* const& x);
    __forceinline DIt86 begin() const { return start; }
    __forceinline void push_back(Occ86* const& x)
    {
        if (finish.cur != finish.last - 1) {
            if (finish.cur) *finish.cur = x;
            ++finish.cur;
        } else {
            push_back_aux(x);
        }
    }
};
struct LotDev86 {
    char unknown_0x00[0x64];
    ODeque86 mDeque;
    DIt86 mIter;
    char pad_0x9c[0xa8 - 0x9c];
    bool mFlag;
    void DoOccupantInserted(Unk86* msg);
};

#pragma code_seg(".text$006C8F80")
void LotDev86::DoOccupantInserted(Unk86* msg)
{
    Occ86* occ = 0;
    if (msg->QueryInterface(0x87dda3a9, (void**)&occ)) {
        occ->AddRef();
        int idx = DDiff86(mIter, mDeque.begin());
        Occ86* tmp = occ;
        mDeque.push_back(tmp);
        occ->S17(mFlag);
        mIter = mDeque.begin() + idx;
    }
    if (occ) occ->Release();
}
#pragma code_seg()




