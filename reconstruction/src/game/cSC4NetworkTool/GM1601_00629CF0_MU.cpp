#include <hash_set>
#include <vector>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef std::hash_set<unsigned long> HSet_00629CF0;
struct NOcc_00629CF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual int V23();
    virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual char V26();
};
struct Cell_00629CF0 {
    int f0, f4; char pad_u1[0x49]; char f51; char pad_0x52[4]; char f56; char p57;
    float f58[4]; char pad_0x68[0x40]; int fa8[4]; int fb8;
};
struct Entry3_00629CF0 { int a; char b; int c; };
struct NT_00629CF0 {
    V64 V4 V4 V1
    virtual float V73_00629CF0(int);
    char pad_u2[0x94];
    std::vector<Entry3_00629CF0> v98;
    HSet_00629CF0 a4;
    char pad_0xa8[0x364 - 0xa4 - sizeof(HSet_00629CF0)];
    int f364;
    Cell_00629CF0* GetCellInfo_00629CF0(unsigned);
    char GetNetworkOccupant_00629CF0(int, int, int, NOcc_00629CF0**);
    void MarkPositionChangedExistingOccupantsAsNewlySolved();
};
#pragma code_seg(".text$00629CF0")
void NT_00629CF0::MarkPositionChangedExistingOccupantsAsNewlySolved()
{
    for (HSet_00629CF0::iterator it = a4.begin(); it != a4.end(); ++it)
    {
        {
            unsigned key = *it;
            Cell_00629CF0* c = GetCellInfo_00629CF0(key);
            bool changed = false;
            {
                float* p = c->f58;
                int k = 4;
                int off;
                off = c->f56 ? 100000 : 0;
                do
                {
                    float v = V73_00629CF0(*(int*)(p + 0x14) + off);
                    if (v != *p)
                    {
                        changed = true;
                    }
                    *p = v;
                    ++p;
                }
                while (--k);
            }
            if (changed && c->fb8 < 0)
            {
                if (c->f51)
                {
                    NOcc_00629CF0* occ = 0;
                    GetNetworkOccupant_00629CF0(c->f0, c->f4, f364, &occ);
                    Entry3_00629CF0 en;
                    en.a = occ->V23();
                    en.b = occ->V26();
                    en.c = key;
                    c->fb8 = v98.size();
                                        v98.push_back(en);
                    if (occ)
                    {
                        occ->Release();
                    }
                }
            }
        }
    }
}
#pragma code_seg()

