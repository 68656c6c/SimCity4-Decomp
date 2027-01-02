#include <hash_set>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

struct Pt81_00626000 { int a, b; };
struct Cell81_00626000 {
    Pt81_00626000 pos;
    char pad_0x8[0x56 - 8];
    bool b56;
    char pad1;
    float h[4];
    char unknown_0x68[0x40];
    int ids[4];
    int m_b8;
};
struct Preview81_00626000 { void AdjustCellHeights(const Pt81_00626000&, float*, bool); };
struct Tool81_00626000 {
    V64 V4 V4 V1
    virtual float GetHeight(int);
    char pad_0x4[0xa4 - 4];
    std::hash_set<int> mSet;
    char pad1[0x1f0 - 0xa4 - sizeof(std::hash_set<int>)];
    Preview81_00626000* mPreview;
    Cell81_00626000* GetCellInfo_00626000(int);
    void UpdatePositionChangedPreviewsForPreviousSegments();
};

#pragma code_seg(".text$00626000")
void Tool81_00626000::UpdatePositionChangedPreviewsForPreviousSegments()
{
    for (std::hash_set<int>::iterator it = mSet.begin(); it != mSet.end(); ++it)
    {
        int a_3 = *it;
        Cell81_00626000* c = GetCellInfo_00626000(a_3);
        bool changed = false;
        int off = c->b56 ? 100000 : 0;
        for (int i = 0; i < 4; ++i)
        {
            float v = GetHeight(c->ids[i] + off);
            if (v != c->h[i])
            {
                changed = true;
            }
            c->h[i] = v;
        }
        if (changed && c->m_b8 < 0)
        {
            Pt81_00626000 p = c->pos;
            mPreview->AdjustCellHeights(p, c->h, c->b56);
        }
    }
}
#pragma code_seg()



