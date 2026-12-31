#include <vector>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct cRZVariant_51cd90_0051CD90 {
    V4 virtual int GetType();
    V16 V16 V16 V16 V16 V16 V1
    virtual void RefUint32(unsigned long *p, unsigned long n);
};
struct cSC4OccupantGroupTemplate_51cd90_0051CD90 {
    char unknown_0x00[0xc];
    cSC4OccupantGroupTemplate_51cd90_0051CD90 *mpParent;
    unsigned long mGroupID;
    char unknown_0x14[4];
    cRZVariant_51cd90_0051CD90 mVariant;
    cRZVariant_51cd90_0051CD90 *GetGroupIDVariant();
};
#pragma code_seg(".text$0051CD90")
cRZVariant_51cd90_0051CD90 *cSC4OccupantGroupTemplate_51cd90_0051CD90::GetGroupIDVariant()
{
    cRZVariant_51cd90_0051CD90 *v = &mVariant;
    if (v->GetType() == 0) {
        std::vector<unsigned long> ids;
        unsigned long n = 0;
        cSC4OccupantGroupTemplate_51cd90_0051CD90 *t = this;
        do {
            unsigned long id = t->mGroupID;
            if (id != 0) {
                ids.push_back(id);
                ++n;
            }
            t = t->mpParent;
        } while (t != 0);
        if (n > 0) {
            unsigned long *p = (unsigned long *)operator new(n * 4);
            for (unsigned long i = 0; i < n; ++i)
                p[i] = ids[i];
            v->RefUint32(p, n);
            operator delete(p);
        }
    }
    return v;
}
#pragma code_seg()






